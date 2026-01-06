#pragma once
namespace Input
{
    void Init();
    void KeyboardHandle(unsigned char key, int x, int y);
    void SpecialHandle(int key, int x, int y);
}