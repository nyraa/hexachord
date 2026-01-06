// chart parser
#include "core/chart.hpp"
#include "core/settings.hpp"
#include <vector>
#include <string>
namespace ChartManager
{
    void Init()
    {
        // load a default chart for testing
        Manager::getInstance().init();
        Manager::getInstance().selectChart("Test");
    }
    std::vector<Chart*> charts;
    Chart* currentChart = nullptr;
    
    void Manager::init()
    {
        charts.push_back(std::make_unique<Chart>("Test", "okusurinondeneyou.wav", "test.chart"));
    }

    void Manager::selectChart(const std::string& title)
    {
        auto it = std::find_if(charts.begin(), charts.end(), [&](const auto& c){
            return c->getTitle() == title;
        });

        if (it != charts.end()) {
            if (!(*it)->isLoaded()) (*it)->loadChart();
            currentChart = it->get();
        }
    }
    Chart::Chart(const std::string& title, const std::string& musicPath, const std::string& chartPath)
        : title(title), musicPath(musicPath), chartPath(chartPath)
    {
        
    }
    Chart::~Chart()
    {
        
    }
    bool Chart::loadChart()
    {
        if (loaded)
            return true;
        musicTrack = std::make_unique<AudioManager::MusicTrack>(musicPath);
        musicTrack->load();
        loaded = true;
        // debug notes
        for (int i = 0; i < 7; ++i)
        {
            allNotes.emplace_back(i % 6, NoteType::Tap, i * 0.2);
        }
        return loaded;
    }
    const std::vector<Note*>& Chart::getActiveNotes(double currentTime, double window)
    {
        activeWindow.clear();
        
        for (auto& note : allNotes) {
            // if the note is consumed or missed, skip
            if (note.state == NoteStatus::Inactive || note.state == NoteStatus::Missed) continue;

            // Check the note in visible window (currentTime - JUDGE_BAD ~ currentTime + window)
            // Or holding Hold Note
            bool isVisible = (note.timeStamp >= currentTime - JUDGE_BAD && note.timeStamp <= currentTime + window) ||
                            (note.type == NoteType::Hold && currentTime >= note.timeStamp - JUDGE_BAD && currentTime <= note.endTime + JUDGE_BAD);

            if (isVisible) {
                activeWindow.push_back(&note);
            }

            // break early for efficiency
            if (note.timeStamp > currentTime + window) break;
        }
        return activeWindow;
    }
}