#pragma once
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include "audio/audiomanager.hpp"

namespace ChartManager
{
    enum class NoteStatus { Pending, Hit, Missed, Inactive };
    enum class NoteType { Tap = 0, Hold = 1 };

    struct Note
    {
        int keyId;
        NoteType type;
        double timeStamp; // start time
        double endTime;   // only for Hold notes
        double hitTime = 0.0; // time when the note was hit for rendering
        NoteStatus state = NoteStatus::Pending;

        Note(int kid, NoteType t, double ts, double et = 0.0)
            : keyId(kid), type(t), timeStamp(ts), endTime(et) {}
    };

    class Chart
    {
    public:
        Chart(const std::string& title, const std::string& musicPath, const std::string& chartPath);
        ~Chart();

        // methods
        bool loadChart();
        void play();

        // getters
        const std::vector<Note*>& getActiveNotes(double currentTime, double lookAheadWindow);
        AudioManager::MusicTrack* getMusicTrack() { return musicTrack.get(); }
        std::string getTitle() const { return title; }
        bool isLoaded() const { return loaded; }
        

    private:
        std::string title;
        std::string musicPath;
        std::string chartPath;
        
        std::vector<Note> allNotes;
        std::vector<Note*> activeWindow;

        void parseChartFile();
        
        bool loaded = false;
        size_t nextNoteSearchIndex = 0;
        std::unique_ptr<AudioManager::MusicTrack> musicTrack;
    };

    class Manager
    {
    public:
        static Manager& getInstance() {
            static Manager instance;
            return instance;
        }

        void init();
        void selectChart(const std::string& title);
        Chart* getCurrentChart() { return currentChart; }

    private:
        std::vector<std::unique_ptr<Chart>> charts;
        Chart* currentChart = nullptr;
    };
    void Init();
}