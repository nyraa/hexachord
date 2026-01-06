#include "core/settings.hpp"

namespace Settings
{
    // singleton settings
    void SettingsManager::setNoteSpeed(float speed) { noteSpeed = speed; }
    void SettingsManager::setZScaleFactor(float factor) { zScaleFactor = factor; }
    void SettingsManager::setOffsetA(float offset) { OffsetA = offset; }
    void SettingsManager::setOffsetB(float offset) { OffsetB = offset; }
}