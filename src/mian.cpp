#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h>
#include <iostream>
#include "render/render.hpp"
#include "audio/audiomanager.hpp"

int main(int argc, char* argv[]) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutCreateWindow("Hexachord");
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(Render::RenderScene);
    glutReshapeFunc(Render::ChangeSize);
    Render::Init();

    AudioManager::Init();
    AudioManager::TestPlay();
    glutMainLoop();
    return 0;
}