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
        HSTREAM stream = BASS_StreamCreateFile(FALSE, "assets/trim.wav", 0, 0, 0);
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
    MusicTrack::MusicTrack(const std::string& filepath)
        : filepath(filepath)
    {
    }
    MusicTrack::~MusicTrack()
    {
        if (loaded)
        {
            BASS_StreamFree(stream);
        }
    }
    bool MusicTrack::load()
    {
        std::cout << "Loading music track: " << filepath << std::endl;
        if (loaded)
            return true;

        // Load longer in buffer
        BASS_SetConfig(BASS_CONFIG_BUFFER, 5000);
        HSTREAM stream = BASS_StreamCreateFile(FALSE, filepath.c_str(), 0, 0, 0);
        if (stream)
        {
            loaded = true;
            std::cout << "Music track loaded successfully: " << filepath << std::endl;
            this->stream = stream;
            return true;
        }
        else
        {
            std::cerr << "Failed to load music track: " << filepath << std::endl;
            return false;
        }
    }
    void MusicTrack::play()
    {
        if (loaded)
        {
            BASS_ChannelPlay(stream, FALSE);
        }
    }
    void MusicTrack::reset()
    {
        if (loaded)
        {
            BASS_ChannelSetPosition(stream, 0, BASS_POS_BYTE);
        }
    }
    /* Get current playback time in milliseconds */
    double MusicTrack::getCurrentTimeMS()
    {
        if (loaded)
        {
            QWORD pos = BASS_ChannelGetPosition(stream, BASS_POS_BYTE);
            return BASS_ChannelBytes2Seconds(stream, pos) * 1000.0;
        }
        return 0.0;
    }
    double MusicTrack::getDuration()
    {
        if (loaded)
        {
            QWORD len = BASS_ChannelGetLength(stream, BASS_POS_BYTE);
            return BASS_ChannelBytes2Seconds(stream, len);
        }
        return 0.0;
    }
} // namespace AudioManager
