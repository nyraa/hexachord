#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h>
#include <iostream>
#include "render/render.hpp"
#include "audio/audiomanager.hpp"
#include "core/input.hpp"
#include "core/chart.hpp"
#include "core/game.hpp"

int main(int argc, char* argv[]) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Hexachord");

    // audio engine must be initialized before chart manager
    Game::Init();             // setup game states and timer
    AudioManager::Init();       // setup BASS audio
    ChartManager::Init();       // empty now
    Input::Init();              // bind keys
    Render::Init();             // setup rc

    // AudioManager::TestPlay();
    glutMainLoop();
    return 0;
}