#pragma once
#define JUDGE_PERFECT 50.0f
#define JUDGE_GREAT   100.0f
#define JUDGE_BAD     200.0f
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
        int getCurrentCombo();
        uint32_t getScore();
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
    };
}