// audio management functions with BASS audio
#include <bass.h>
#include <iostream>
#include "audio/audiomanager.hpp"

namespace AudioManager
{
    void Init()
    {
        // Initialize BASS audio
        if (BASS_Init(-1, 44100, 0, 0, NULL))
        {
            std::cout << "BASS initialized successfully." << std::endl;
        }
        else
        {
            std::cerr << "Failed to initialize BASS." << std::endl;
        }
    }

    void Cleanup()
    {
        // Free BASS resources
        BASS_Free();
    }

    void TestPlay()
    {
        // Simple test to play a sound (assuming a valid sound file "test.wav" exists)
        HSTREAM stream = BASS_StreamCreateFile(FALSE, "assets/okusurinondeneyou.wav", 0, 0, 0);
        if (stream)
        {
            BASS_ChannelPlay(stream, FALSE);
            std::cout << "Playing test sound." << std::endl;
        }
        else
        {
            std::cerr << "Failed to create stream for test sound." << std::endl;
        }
    }
} // namespace AudioManager
