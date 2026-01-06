#include "core/input.hpp"
#include <GL/freeglut.h>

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

    }
    void SpecialHandle(int key, int x, int y)
    {

    }
}