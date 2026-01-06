// runtime judgment handler
#include "core/judgement.hpp"
namespace Judge
{
    void Init()
    {

    }
    void JudgeManager::update(double currentTime)
    {
        checkPastNotes(currentTime);
        processStrokeQueue(currentTime);
    }
    ChartManager::Note* JudgeManager::findClosestNote(int keyId, double hitTime, double& outDeltaTime)
    {
        ChartManager::Chart* currentChart = ChartManager::Manager::getInstance().getCurrentChart();
        const std::vector<ChartManager::Note*>& notes = currentChart->getActiveNotes(hitTime, JUDGE_BAD);   // only look for notes within BAD window
        ChartManager::Note* closestNote = nullptr;

        for (const auto& notePtr : notes)
        {
            if (notePtr && notePtr->keyId == keyId && notePtr->state == ChartManager::NoteStatus::Pending)
            {
                double deltaTime = hitTime - notePtr->timeStamp;
                closestNote = notePtr;
                outDeltaTime = deltaTime;
                break; // Found the closest note, exit loop
            }
        }

        return closestNote;
    }
    JudgementResult JudgeManager::judgeTiming(double deltaTime)
    {
        double absDelta = std::abs(deltaTime);
        if (absDelta <= JUDGE_PERFECT)
        {
            return PERFECT;
        }
        else if (absDelta <= JUDGE_GREAT)
        {
            return GREAT;
        }
        else if (absDelta <= JUDGE_BAD)
        {
            return BAD;
        }
        else
        {
            return MISS;
        }
    }
    void JudgeManager::checkPastNotes(double currentTime)
    {
        ChartManager::Chart* currentChart = ChartManager::Manager::getInstance().getCurrentChart();
        const std::vector<ChartManager::Note*>& notes = currentChart->getActiveNotes(currentTime, 0.0);

        for (const auto& notePtr : notes)
        {
            if (notePtr && notePtr->state == ChartManager::NoteStatus::Pending)
            {
                if (currentTime - notePtr->timeStamp > JUDGE_BAD)
                {
                    notePtr->state = ChartManager::NoteStatus::Missed;
                    combo = 0; // reset combo on miss
                }
            }
            else if (notePtr && notePtr->state == ChartManager::NoteStatus::Hit)
            {
                if (currentTime - notePtr->hitTime > HIT_DURATION)
                {
                    notePtr->state = ChartManager::NoteStatus::Inactive;
                }
            }
        }
    }
    void JudgeManager::processStrokeQueue(double currentTime)
    {
        while (!strokeQueue.empty())
        {
            StrokeEvent event = strokeQueue.front();
            strokeQueue.pop();

            double deltaTime = 0.0;
            ChartManager::Note* note = findClosestNote(event.keyId, event.timeStamp, deltaTime);
            if (note)
            {
                JudgementResult result = judgeTiming(deltaTime);
                if (result != MISS)
                {
                    note->state = ChartManager::NoteStatus::Hit;
                    note->hitTime = event.timeStamp;
                    // TODO: Update score and combo based on result
                    if (result != BAD)
                    {
                        combo++;
                        if (combo > maxCombo) maxCombo = combo;
                    }
                    // TODO: Update score based on result
                }
            }
        }
    }

}