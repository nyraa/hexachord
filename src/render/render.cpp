#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h>
#include <cmath>

#include "render/render.hpp"

namespace Render
{
    static GLfloat windowWidth  = 100.0f;  // world-coord half-width or height (depends on aspect)
    static GLfloat windowHeight = 100.0f;
    void RenderScene()
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glMatrixMode(GL_MODELVIEW);
        // draw a circle
        glLoadIdentity();
        glTranslatef(0.0f, 0.0f, -5.0f);
        glColor3f(0.0f, 1.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 100; ++i)
        {
            float angle = i * 2.0f * 3.1415926f / 100.0f;
            glVertex3f(cos(angle), sin(angle), 0.0f);
        }
        glEnd();
        glutSwapBuffers();
    }
    void Init()
    {
        glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_NORMALIZE);
        glFrontFace(GL_CCW);
        glEnable(GL_CULL_FACE);
    }
    void ChangeSize(int w, int h)
    {
        if (h == 0) h = 1;

        glViewport(0, 0, w, h);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();

        GLfloat aspect = (GLfloat)w / (GLfloat)h;

        if (w <= h)
        {
            windowWidth  = 100.0f;
            windowHeight = 100.0f / aspect;
            glOrtho(-100.0, 100.0, -windowHeight, windowHeight, -1000.0, 1000.0);
        }
        else
        {
            windowWidth  = 100.0f * aspect;
            windowHeight = 100.0f;
            glOrtho(-windowWidth, windowWidth, -100.0, 100.0, -1000.0, 1000.0);
        }
        glMatrixMode(GL_MODELVIEW);
    }
} // namespace Render