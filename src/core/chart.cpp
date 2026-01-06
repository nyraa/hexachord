// chart parser
#include "core/chart.hpp"
#include "core/settings.hpp"
#include "core/judgement.hpp"
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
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
        charts.push_back(std::make_unique<Chart>("Test", "assets/trim.wav", "assets/trim.chart"));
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
        Judge::JudgeManager::getInstance().setTotalScores(currentChart->getTotalScores());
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
        parseChartFile();
        totalScores = static_cast<uint32_t>(allNotes.size()) * SCORE_PER_NOTE;
        return loaded;
    }
    void Chart::parseChartFile()
    {
        std::ifstream file(chartPath);
        if (!file.is_open()) {
            std::cerr << "Failed to open chart file: " << chartPath << std::endl;
            return;
        }

        std::string line;
        double currentBPM = 120.0;
        int currentTIS = 1;
        
        // 當前的累計時間 (ms)
        double currentTimeMS = 0.0;
        // 當前每個 Slot 的持續時間 (ms)
        double slotDuration = (60.0 / currentBPM / (double)currentTIS) * 1000.0;

        allNotes.clear();

        while (std::getline(file, line)) {
            // 清理字串
            line.erase(std::remove(line.begin(), line.end(), '\r'), line.end());
            line.erase(std::remove(line.begin(), line.end(), '\n'), line.end());
            if (line.empty()) continue;

            // --- 1. 處理動態指令 ---
            if (line.find("!bpm=") == 0) {
                currentBPM = std::stod(line.substr(5));
                // 重新計算 Slot 持續時間，影響後續的 Slot
                slotDuration = (60.0 / currentBPM / (double)currentTIS) * 1000.0;
                std::cout << "BPM Change: " << currentBPM << " (Slot Dur: " << slotDuration << "ms)" << std::endl;
            }
            else if (line.find("!tis=") == 0) {
                currentTIS = std::stoi(line.substr(5));
                slotDuration = (60.0 / currentBPM / (double)currentTIS) * 1000.0;
                std::cout << "TIS Change: " << currentTIS << " (Slot Dur: " << slotDuration << "ms)" << std::endl;
            }
            // --- 2. 處理音符資料 ---
            else {
                std::stringstream ss(line);
                std::string slot;
                
                // 使用逗號切分當前行的所有 Slot
                // 注意：如果行末有逗號，getline 會多抓出一個空的 slot 字串，這正符合時間推進邏輯
                while (std::getline(ss, slot, ',')) {
                    // 解析 Slot 內的按鍵 (例如 "24" 同時按下)
                    for (char c : slot) {
                        if (isdigit(c)) {
                            int keyId = c - '0';
                            // 使用當前的累計時間戳
                            allNotes.emplace_back(keyId, NoteType::Tap, currentTimeMS);
                            std::cout << "Note Added: Key " << keyId << " at " << currentTimeMS << " ms" << std::endl;
                        }
                    }
                    
                    // 每處理完一個 Slot（遇到逗號），累計時間向前推進
                    currentTimeMS += slotDuration;
                }
            }
        }

        file.close();
        std::cout << "Chart Loaded. Total Duration: " << currentTimeMS << " ms" << std::endl;
    }

    void Chart::play()
    {
        if (musicTrack && musicTrack->isLoaded()) {
            musicTrack->play();
        }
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