#pragma once
#include "bass.h"

namespace AudioManager
{
    void Init();
    void TestPlay();
    class MusicTrack
    {
        public:
            MusicTrack(const std::string& filepath);
            ~MusicTrack();
            bool load();
            void play();
            void reset();
            void onStop();
            double getCurrentTimeMS();
            double getDuration();
            bool isLoaded() const { return loaded; }
        private:
            std::string filepath;
            bool loaded = false;
            HSTREAM stream = 0;
    };
} // namespace AudioManager
