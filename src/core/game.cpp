#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h>
#include <iostream>
#include <chrono>
#include "core/game.hpp"
#include "render/render.hpp"
#include "core/chart.hpp"

namespace Game
{
    // pre-declare the functions not in the header
    void updateTimer(int value);

    void Init()
    {
        glutDisplayFunc(RenderCallback);
        ChartManager::Manager& cm = ChartManager::Manager::getInstance();
        cm.init();
        cm.addChart("Test", "assets/trim.wav", "assets/trim.chart");
        glutTimerFunc(16, updateTimer, 0);
    }
    void updateTimer(int value)
    {
        auto& gm = GameManager::getInstance();
        gm.updateTimerCallback();
        glutPostRedisplay();
        glutTimerFunc(16, updateTimer, 0);
    }
    void Game::GameManager::updateTimerCallback()
    {
        if (currentState == GameState::PREPARE)
        {
            auto now = std::chrono::steady_clock::now();
            double deltaTime = std::chrono::duration<double, std::milli>(now - lastFrameTime).count();
            lastFrameTime = now;
            prepareTimeMS += deltaTime;
            if (prepareTimeMS >= 0.0)
            {
                StartGame();
            }
        }
    }
    void RenderCallback()
    {
        // Game state update logic can be added here
        auto& gm = GameManager::getInstance();
        switch (gm.getCurrentState())
        {
            case GameState::MENU:
                // Render menu
                Render::RenderMenu();
                break;
            case GameState::PREPARE:
                // Render prepare countdown
                // break;
            case GameState::PLAYING:
                // Render gameplay
                Render::RenderGaming();
                break;
            case GameState::PAUSED:
                // Render paused screen
                break;
            case GameState::GAMEOVER:
                // Render game over screen
                break;
            default:
                break;
        }
        glutSwapBuffers();

    }
    void GameManager::PrepareGame()
    {
        ChartManager::Manager::getInstance().selectChart("Test");
        prepareDurationMS = 4 * ChartManager::Manager::getInstance().getCurrentChart()->getSlotDuration();
        prepareTimeMS = -prepareDurationMS;
        lastFrameTime = std::chrono::steady_clock::now();
        currentState = GameState::PREPARE;
        // prepareCount = 0;
        // prepareBeat();
    }
    void GameManager::prepareBeat()
    {
        prepareCount++;
        std::cout << "Prepare beat " << prepareCount << std::endl;
        if (prepareCount >= 4)
        {
            StartGame();
        }
        else
        {
            glutTimerFunc(ChartManager::Manager::getInstance().getCurrentChart()->getSlotDuration(), [](int){ GameManager::getInstance().prepareBeat(); }, 0);
        }
    }
    void GameManager::StartGame()
    {
        currentState = GameState::PLAYING;
        ChartManager::Chart* chart = ChartManager::Manager::getInstance().getCurrentChart();
        if (chart)
        {
            chart->play();
        }
        std::cout << "Game Started!" << std::endl;
    }
    double GameManager::getCurrentTimeMS()
    {
        if (currentState == GameState::PREPARE)
        {
            return prepareTimeMS;
        }
        if (currentState == GameState::PLAYING)
        {
            ChartManager::Chart* chart = ChartManager::Manager::getInstance().getCurrentChart();
            if (chart && chart->isLoaded())
            {
                return chart->getMusicTrack()->getCurrentTimeMS();
            }
        }
        return 0.0;
    }
}