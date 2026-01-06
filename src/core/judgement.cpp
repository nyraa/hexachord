// runtime judgment handler
#include "core/judgement.hpp"
#include <iostream>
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
    void JudgeManager::enqueueStrokeEvent(int keyId, int type, double timeStamp)
    {
        StrokeEvent event{ keyId, type, timeStamp };
        strokeQueue.push(event);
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
        // Get all active notes within currentTime - 2*BAD to currentTime - BAD, one BAD offset is in getActiveNotes
        const std::vector<ChartManager::Note*>& notes = currentChart->getActiveNotes(currentTime - JUDGE_BAD, 0.0);
        // std::cout << "Number of active notes to check: " << notes.size() << std::endl;
        for (const auto& notePtr : notes)
        {
            if (notePtr && notePtr->state == ChartManager::NoteStatus::Pending)
            {
                if (currentTime - notePtr->timeStamp > JUDGE_BAD)
                {
                    notePtr->state = ChartManager::NoteStatus::Missed;
                    combo = 0; // reset combo on miss
                    std::cout << "Note Missed: Key " << notePtr->keyId << " at " << notePtr->timeStamp << " ms" << std::endl;
                }
            }
            else if (notePtr && notePtr->state == ChartManager::NoteStatus::Hit)
            {
                if (currentTime - notePtr->hitTime > HIT_REL_DURATION)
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
                    if (result != BAD)
                    {
                        combo++;
                        if (combo > maxCombo) maxCombo = combo;
                    }
                    // TODO: Update score based on result
                    switch (result)
                    {
                    case PERFECT:
                        currentScore += static_cast<uint32_t>(SCORE_PER_NOTE * JUDGE_PERFECT_FACTOR);
                        std::cout << "Judged PERFECT! Key " << event.keyId << " DeltaTime: " << deltaTime << " ms" << std::endl;
                        break;
                    case GREAT:
                        currentScore += static_cast<uint32_t>(SCORE_PER_NOTE * JUDGE_GREAT_FACTOR);
                        std::cout << "Judged GREAT! Key " << event.keyId << " DeltaTime: " << deltaTime << " ms" << std::endl;
                        break;
                    case BAD:
                        currentScore += static_cast<uint32_t>(SCORE_PER_NOTE * JUDGE_BAD_FACTOR);
                        std::cout << "Judged BAD! Key " << event.keyId << " DeltaTime: " << deltaTime << " ms" << std::endl;
                        break;
                    default:
                        break;
                    }
                    std::cout << "Current Combo: " << combo << " Current Score: " << currentScore << " Current Achievement: " << getAchievement() << "%" << std::endl;
                }
            }
        }
    }
}