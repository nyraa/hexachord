#pragma once
#define JUDGE_PERFECT 50.0f
#define JUDGE_GREAT   100.0f
#define JUDGE_BAD     200.0f
#define JUDGE_PERFECT_FACTOR 1.0f
#define JUDGE_GREAT_FACTOR   0.7f
#define JUDGE_BAD_FACTOR     0.3f
#define HIT_REL_DURATION  100.0f // the note before removes after being hit (ms)
#include <queue>
#include <cstdint>
#include "core/chart.hpp"
namespace Judge
{
    enum JudgementResult
    {
        PERFECT,
        GREAT,
        BAD,
        MISS
    };
    struct StrokeEvent
    {
        int keyId;  // 0~5 for 6 keys
        int type; // 0: press, 1: release
        double timeStamp;
    };
    class JudgeManager
    {
    public:
        static JudgeManager& getInstance() {
            static JudgeManager instance;
            return instance;
        }

        /* Check miss in every frame */
        void update(double currentTime);
        /* Enqueue a stroke event */
        void enqueueStrokeEvent(int keyId, int type, double timeStamp);

        // getters
        int getCurrentCombo();
        uint32_t getTotalScores() const { return totalScores; }
        uint32_t getCurrentScore() const { return currentScore; }
        double getAchievement() const {
            if (totalScores == 0) return 0.0;
            return (static_cast<double>(currentScore) / static_cast<double>(totalScores)) * 100.0;
        }

        // setters
        void reset();
        void clearStrokeQueue();
        void setTotalScores(uint32_t total) { totalScores = total; }
    private:
        JudgeManager() = default;
        ~JudgeManager() = default;
        /* Check past notes which is missed or hit and to be mark as inactive */
        void checkPastNotes(double currentTime);
        /* Active check stroke */
        void processStrokeQueue(double currentTime);
        /* Find the closest note to currentTime */
        ChartManager::Note* findClosestNote(int keyId, double currentTime, double& outDeltaTime);
        JudgementResult judgeTiming(double deltaTime);
        int combo = 0;
        int maxCombo = 0;
        uint32_t score = 0;
        std::queue<StrokeEvent> strokeQueue;
        uint32_t totalScores = 0;
        uint32_t currentScore = 0;

        // setters
    };
}