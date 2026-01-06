#pragma once
#define JUDGE_PERFECT 0.05f
#define JUDGE_GREAT   0.1f
#define JUDGE_BAD     0.2f
namespace JudgeManager
{
    enum JudgementResult
    {
        PERFECT,
        GREAT,
        GOOD,
        MISS
    };
    class Stroke
    {
        public:
            Stroke(int keyId, double timeStamp);
            int keyId;
            double timeStamp;
            
    };
}