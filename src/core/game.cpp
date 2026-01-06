#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h>
#include <iostream>
#include "core/game.hpp"
#include "render/render.hpp"
#include "core/chart.hpp"

namespace Game
{
    // pre-declare the functions not in the header
    static void updateTimer(int value);

    void Init()
    {
        glutDisplayFunc(RenderCallback);
        ChartManager::Manager& cm = ChartManager::Manager::getInstance();
        cm.init();
        cm.addChart("Test", "assets/trim.wav", "assets/trim.chart");
        glutTimerFunc(16, updateTimer, 0);
    }
    static void updateTimer(int value)
    {
        glutTimerFunc(16, updateTimer, 0);
        glutPostRedisplay();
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
                break;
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
        currentState = GameState::PREPARE;
        prepareCount = 0;
        ChartManager::Manager::getInstance().selectChart("Test");
        prepareBeat();
    }
    void GameManager::prepareBeat()
    {
        prepareCount++;
        std::cout << "Prepare beat " << prepareCount << std::endl;
        if (prepareCount >= 6)
        {
            StartGame();
        }
        else
        {
            glutTimerFunc(1000, [](int){ GameManager::getInstance().prepareBeat(); }, 0);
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
}