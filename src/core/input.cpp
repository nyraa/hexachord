#include "core/input.hpp"
#include "render/render.hpp"
#include "core/chart.hpp"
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
                ChartManager::Manager::getInstance().getCurrentChart()->play();
                break;
            case 'a':
            case 'A':
                Render::noteX -= 5.0f;
                std::cout << "Note X: " << Render::noteX << std::endl;
                break;
            case 'd':
            case 'D':
                Render::noteX += 5.0f;
                std::cout << "Note X: " << Render::noteX << std::endl;
                break;
            case 'w':
            case 'W':
                Render::noteY += 5.0f;
                std::cout << "Note Y: " << Render::noteY << std::endl;
                break;
            case 's':
            case 'S':
                Render::noteY -= 5.0f;
                std::cout << "Note Y: " << Render::noteY << std::endl;
                break;
            case 'q':
            case 'Q':
                Render::noteZ += 5.0f;
                std::cout << "Note Z: " << Render::noteZ << std::endl;
                break;
            case 'e':
            case 'E':
                Render::noteZ -= 5.0f;
                std::cout << "Note Z: " << Render::noteZ << std::endl;
                break;
        }
        glutPostRedisplay();
    }
    void SpecialHandle(int key, int x, int y)
    {
        glutPostRedisplay();
    }
}