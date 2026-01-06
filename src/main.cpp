#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h>
#include <iostream>
#include "render/render.hpp"
#include "audio/audiomanager.hpp"
#include "core/input.hpp"
#include "core/chart.hpp"

int main(int argc, char* argv[]) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Hexachord");

    ChartManager::Init();

    Input::Init();

    Render::Init();

    AudioManager::Init();
    AudioManager::TestPlay();
    glutMainLoop();
    return 0;
}