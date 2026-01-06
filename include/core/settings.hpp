#pragma once
#define JUDGE_PERFECT 0.05f
#define JUDGE_GREAT   0.1f
#define JUDGE_BAD     0.2f
namespace Settings
{
    // singleton settings
    class SettingsManager
    {
    public:
        static SettingsManager& getInstance() {
            static SettingsManager instance;
            return instance;
        }
        // getter
        float getNoteSpeed() { return noteSpeed; }
        float getZScaleFactor() { return zScaleFactor; }
        float getOffsetA() { return OffsetA; }
        float getOffsetB() { return OffsetB; }

        // setter
        void setNoteSpeed(float speed);
        void setZScaleFactor(float factor);
        void setOffsetA(float offset);
        void setOffsetB(float offset);

    private:
        SettingsManager() {}
        ~SettingsManager() {}
        SettingsManager(const SettingsManager&) = delete;
        SettingsManager& operator=(const SettingsManager&) = delete;
        float noteSpeed = 7.0f;
        float zScaleFactor = 0.001f;
        float OffsetA = 0.0f;   // note<->audio offset
        float OffsetB = 0.0f;   // input<->audio offset
    };
}