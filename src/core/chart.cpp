// chart parser
#include "core/chart.hpp"
#include <vector>
#include <string>
namespace ChartManager
{
    void Init()
    {
        // load a default chart for testing
        Chart* chart = LoadChart("Test Chart", "assets/okusurinondeneyou.wav", "assets/test_chart.chart");
        SelectChart(chart);
    }
    std::vector<Chart*> charts;
    Chart* currentChart = nullptr;
    Chart* LoadChart(const std::string& title, const std::string& musicPath, const std::string& chartPath)
    {
        Chart* chart = new Chart(title, musicPath, chartPath);
        charts.push_back(chart);
        return chart;
    }
    bool SelectChart(Chart* chart)
    {
        if (chart->isLoaded() == false)
        {
            chart->loadChart();
        }
        currentChart = chart;
        return true;
    }
    Chart::Chart(const std::string& title, const std::string& musicPath, const std::string& chartPath)
        : title(title), musicPath(musicPath), chartPath(chartPath)
    {
        
    }
    Chart::~Chart()
    {
        if (musicTrack)
        {
            delete musicTrack;
            musicTrack = nullptr;
        }
    }
    Note::Note(int keyId, int type, double timeStamp)
        : keyId(keyId), type(type), timeStamp(timeStamp)
    {
    }
    HoldNote::HoldNote(int keyId, double timeStamp, double endTime)
        : Note(keyId, 1, timeStamp), endTime(endTime)
    {
    }
    bool Chart::loadChart()
    {
        if (loaded)
            return true;
        musicTrack = new AudioManager::MusicTrack(musicPath);
        musicTrack->load();
        loaded = true;
        return loaded;
    }
    std::vector<Note> Chart::getActiveNotes(double currentTime, double window)
    {
        // placeholder implementation
        return { Note(0, 0, 0.0), Note(1, 0, 0.5), Note(2, 0, 1.0), Note(3, 0, 1.5)
        , Note(4, 0, 2.0), Note(5, 0, 2.5) };
    }
}