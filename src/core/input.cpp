#include "core/input.hpp"
#include "render/render.hpp"
#include "core/chart.hpp"
#include "core/judgement.hpp"
#include "core/game.hpp"
#include <GL/freeglut.h>
#include <iostream>

// input handling functions
namespace Input
{
    void Init()
    {
        glutKeyboardFunc(KeyboardHandle);
        glutSpecialFunc(SpecialHandle);
    }
    void KeyboardHandle(unsigned char key, int x, int y)
    {
        switch (key)
        {
            // enter key
            case 13:
                std::cout << "Enter key pressed." << std::endl;
                Game::GameManager::getInstance().PrepareGame();
                break;
            case 'j':
            case 'J':
                {
                    double currentTime = ChartManager::Manager::getInstance().getCurrentChart()->getMusicTrack()->getCurrentTimeMS();
                    Judge::JudgeManager::getInstance().enqueueStrokeEvent(5, 0, currentTime);
                    // std::cout << "Key J pressed at " << currentTime << " ms" << std::endl;
                }
                break;
            case 'k':
            case 'K':
                {
                    double currentTime = ChartManager::Manager::getInstance().getCurrentChart()->getMusicTrack()->getCurrentTimeMS();
                    Judge::JudgeManager::getInstance().enqueueStrokeEvent(0, 0, currentTime);
                    // std::cout << "Key K pressed at " << currentTime << " ms" << std::endl;
                }
                break;
            case 'l':
            case 'L':
                {
                    double currentTime = ChartManager::Manager::getInstance().getCurrentChart()->getMusicTrack()->getCurrentTimeMS();
                    Judge::JudgeManager::getInstance().enqueueStrokeEvent(1, 0, currentTime);
                    // std::cout << "Key L pressed at " << currentTime << " ms" << std::endl;
                }
                break;
            case 's':
            case 'S':
                {
                    double currentTime = ChartManager::Manager::getInstance().getCurrentChart()->getMusicTrack()->getCurrentTimeMS();
                    Judge::JudgeManager::getInstance().enqueueStrokeEvent(2, 0, currentTime);
                    // std::cout << "Key S pressed at " << currentTime << " ms" << std::endl;
                }
                break;
            case 'd':
            case 'D':
                {
                    double currentTime = ChartManager::Manager::getInstance().getCurrentChart()->getMusicTrack()->getCurrentTimeMS();
                    Judge::JudgeManager::getInstance().enqueueStrokeEvent(3, 0, currentTime);
                    // std::cout << "Key D pressed at " << currentTime << " ms" << std::endl;
                }
                break;
            case 'f':
            case 'F':
                {
                    double currentTime = ChartManager::Manager::getInstance().getCurrentChart()->getMusicTrack()->getCurrentTimeMS();
                    Judge::JudgeManager::getInstance().enqueueStrokeEvent(4, 0, currentTime);
                    // std::cout << "Key F pressed at " << currentTime << " ms" << std::endl;
                }
                break;
            // // debug: move note position
            // case 'a':
            // case 'A':
            //     Render::noteX -= 5.0f;
            //     std::cout << "Note X: " << Render::noteX << std::endl;
            //     break;
            // case 'd':
            // case 'D':
            //     Render::noteX += 5.0f;
            //     std::cout << "Note X: " << Render::noteX << std::endl;
            //     break;
            // case 'w':
            // case 'W':
            //     Render::noteY += 5.0f;
            //     std::cout << "Note Y: " << Render::noteY << std::endl;
            //     break;
            // case 's':
            // case 'S':
            //     Render::noteY -= 5.0f;
            //     std::cout << "Note Y: " << Render::noteY << std::endl;
            //     break;
            // case 'q':
            // case 'Q':
            //     Render::noteZ += 5.0f;
            //     std::cout << "Note Z: " << Render::noteZ << std::endl;
            //     break;
            // case 'e':
            // case 'E':
            //     Render::noteZ -= 5.0f;
            //     std::cout << "Note Z: " << Render::noteZ << std::endl;
            //     break;
        }
        glutPostRedisplay();
    }
    void SpecialHandle(int key, int x, int y)
    {
        glutPostRedisplay();
    }
}