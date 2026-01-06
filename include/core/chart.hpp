#pragma once
#include <iostream>
#include <vector>
#include <string>

#include "audio/audiomanager.hpp"

namespace ChartManager
{
    enum class NoteStatus
    {
        Pending,
        Hit,
        Missed,
        Inactive
    };
    class Note
    {
        public:
            Note(int keyId, int type, double timeStamp);
            int keyId;
            int type;
            double timeStamp;
            double hitTime = -1.0;
            NoteStatus state = NoteStatus::Pending;
    };
    class HoldNote : public Note
    {
        public:
            HoldNote(int keyId, double timeStamp, double endTime);
            double endTime;
    };
    class Chart
    {
        public:
            Chart(const std::string& title, const std::string& musicPath, const std::string& chartPath);
            ~Chart();
            std::vector<Note> getNotes() const { return notes; }
            std::string getTitle() const { return title; }
            std::string getMusicPath() const { return musicPath; }
            std::string getChartPath() const { return chartPath; }
            bool isLoaded() const { return loaded; }
            bool loadChart();
        private:
            std::vector<Note> getActiveNotes(double currentTime, double window);
            std::string title;
            std::string musicPath;
            std::string chartPath;
            std::vector<Note> notes;
            bool loaded = false;
            u_int64_t nextNoteIndex = 0;
            AudioManager::MusicTrack* musicTrack = nullptr;
    };
    void Init();
    bool SelectChart(Chart* chart);
    Chart* LoadChart(const std::string& title, const std::string& musicPath, const std::string& chartPath);
}