#pragma once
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