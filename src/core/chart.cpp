// chart parser
#include "core/chart.hpp"
#include <vector>
#include <string>
namespace ChartManager
{
    void Init()
    {
        
    }
    Chart::Chart(const std::string& title, const std::string& musicPath, const std::string& chartPath)
        : title(title), musicPath(musicPath), chartPath(chartPath)
    {
    }
    Note::Note(int keyId, int type, double timeStamp)
        : keyId(keyId), type(type), timeStamp(timeStamp)
    {
    }
    bool Chart::loadChart()
    {
        if (loaded)
            return true;
        loaded = true;
        return loaded;
    }
    std::vector<Note> Chart::getActiveNotes(double currentTime, double window)
    {
        // placeholder implementation
        return { Note(0, 0, 0.0), Note(1, 0, 500.0), Note(2, 0, 1000.0), Note(3, 0, 1500.0)
        , Note(4, 0, 2000.0), Note(5, 0, 2500.0) };
    }
}