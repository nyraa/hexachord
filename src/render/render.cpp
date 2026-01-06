#include <GL/glew.h>
// #include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <iostream>

#include "render/render.hpp"
#include "core/chart.hpp"
#include "core/settings.hpp"
#include "core/judgement.hpp"
#include "core/game.hpp"
#define DEPTH_LENGTH 1000.0f

namespace Render
{
    static GLfloat windowWidth  = 100.0f;  // world-coord half-width or height (depends on aspect)
    static GLfloat windowHeight = 100.0f;
    GLuint gVboNoteID;
    GLsizei gNumNoteVertices;
    float noteX = 0.0f;
    float noteY = 0.0f;
    float noteZ = 0.0f;
    const int numKeys = 6;
    const float ringRadius = 50.0f;
    float keyX[6];
    float keyY[6];

    typedef struct VertexPN
    {
        float px, py, pz;
        float nx, ny, nz;
    } VertexPN;

    static void renderNote(ChartManager::Note note, double currentTimeMS);

    void Init()
    {
        glewInit();
        glutReshapeFunc(Render::ChangeSize);
        glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_NORMALIZE);
        glFrontFace(GL_CCW);
        glEnable(GL_CULL_FACE);
        InitVBO();

        // Precompute key positions
        for (int i = 0; i < numKeys; ++i)
        {
            keyX[i] = cosf(i * (2.0f * M_PI / numKeys)) * ringRadius;
            keyY[i] = sinf(i * (2.0f * M_PI / numKeys)) * ringRadius;
        }
    }

    void ChangeSize(int w, int h)
    {
        if (h == 0) h = 1;

        glViewport(0, 0, w, h);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();

        GLfloat aspect = (GLfloat)w / (GLfloat)h;

        // Use a perspective projection
        windowWidth  = 100.0f * aspect;
        windowHeight = 100.0f;
        const float fovY = 90.0f;
        const float zNear = 0.1f;
        const float zFar  = 1000.0f;
        gluPerspective(fovY, aspect, zNear, zFar);
        glMatrixMode(GL_MODELVIEW);
    }

    void RenderMenu()
    {
        // Render the menu screen
        // Render a place holder
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glTranslatef(0.0f, 0.0f, -200.0f);
        glColor3f(1.0f, 1.0f, 1.0f);
        glRasterPos2f(-20.0f, 0.0f);
        const char* message = "Menu Screen - Press Enter to Start";
        for (const char* c = message; *c != '\0'; c++) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
        }
    }

    void RenderGaming()
    {
        Game::GameManager& gm = Game::GameManager::getInstance();
        ChartManager::Chart* currentChart = ChartManager::Manager::getInstance().getCurrentChart();
        double currentTimeMS = gm.getCurrentTimeMS();
        Judge::JudgeManager::getInstance().update(currentTimeMS);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glMatrixMode(GL_MODELVIEW);
        // draw a hexagon
        glLoadIdentity();
        glTranslatef(0.0f, 0.0f, -50.0f);
        glPushMatrix();
        // draw a green wireframe hexagon centered at origin
        const int verts = 6;
        const float lineDepth = DEPTH_LENGTH; // how far along -Z each vertex line goes

        glColor3f(0.0f, 1.0f, 0.0f);
        glLineWidth(2.0f);

        // Hexagon outline
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < verts; ++i)
        {
            float angle = i * 2.0f * M_PI / verts;
            float x = cosf(angle) * ringRadius;
            float y = sinf(angle) * ringRadius;
            glVertex3f(x, y, 0.0f);
        }
        glEnd();

        // Lines from each vertex pointing toward -Z
        glBegin(GL_LINES);
        for (int i = 0; i < verts; ++i)
        {
            float angle = i * 2.0f * M_PI / verts;
            float x = cosf(angle) * ringRadius;
            float y = sinf(angle) * ringRadius;
            glVertex3f(x, y, 0.0f);
            glVertex3f(x, y, -lineDepth);
        }
        glEnd();
        glPopMatrix();

        // draw a note
        Settings::SettingsManager& settings = Settings::SettingsManager::getInstance();
        double requestWindowMS = DEPTH_LENGTH / settings.getNoteSpeed() / settings.getZScaleFactor();
        std::vector<ChartManager::Note> activeNotes;
        const std::vector<ChartManager::Note*>& notes = ChartManager::Manager::getInstance().getCurrentChart()->getActiveNotes(currentTimeMS, requestWindowMS);
        for (const auto& notePtr : notes) {
            if (notePtr) {
                renderNote(*notePtr, currentTimeMS);
                // std::cout << "Rendering Note: Key " << notePtr->keyId << " at " << notePtr->timeStamp << " ms" << std::endl;
            }
        }
    }

    static void renderNote(ChartManager::Note note, double currentTimeMS)
    {
        if (note.state != ChartManager::NoteStatus::Pending && note.state != ChartManager::NoteStatus::Hit)
            return;
        Settings::SettingsManager& settings = Settings::SettingsManager::getInstance();
        float notePosZ;
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        if (note.state == ChartManager::NoteStatus::Hit)
        {
            glColor4f(1.0f, 0.0f, 1.0f, 1 - (currentTimeMS - note.hitTime) / HIT_REL_DURATION);
            notePosZ = settings.getNoteSpeed() * settings.getZScaleFactor() * (note.timeStamp - note.hitTime) * -1.0f;
        }
        else
        {
            glColor3f(1.0f, 0.0f, 1.0f);
            notePosZ = settings.getNoteSpeed() * settings.getZScaleFactor() * (note.timeStamp - currentTimeMS) * -1.0f;
        }
        glPushMatrix();
        glTranslatef(keyX[note.keyId] + noteX, keyY[note.keyId] + noteY, notePosZ + noteZ);
        glScalef(5.0f, 5.0f, 5.0f);
        glBindBuffer(GL_ARRAY_BUFFER, gVboNoteID);
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_NORMAL_ARRAY);
        glVertexPointer(3, GL_FLOAT, sizeof(VertexPN), (GLvoid *)0);
        glNormalPointer(GL_FLOAT, sizeof(VertexPN), (GLvoid *)(3 * sizeof(float)));
        glDrawArrays(GL_TRIANGLES, 0, gNumNoteVertices);
        glDisable(GL_BLEND);
        // wireframe overlay
        glColor3f(1.0f, 1.0f, 1.0f);
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        glDrawArrays(GL_TRIANGLES, 0, gNumNoteVertices);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        glPopMatrix();
    }

    static void normalize2(float *x, float *y)
    {
        float len = sqrtf((*x) * (*x) + (*y) * (*y));
        if (len > 0.0f)
        {
            *x /= len;
            *y /= len;
        }
    }

    static void push(VertexPN *out, size_t *i,
                    float px, float py, float pz,
                    float nx, float ny, float nz)
    {
        out[*i].px = px;
        out[*i].py = py;
        out[*i].pz = pz;
        out[*i].nx = nx;
        out[*i].ny = ny;
        out[*i].nz = nz;
        (*i)++;
    }
    
    void InitVBO()
    {
        const int N = 6;
        const float r = 1.0f;        // 正六角形：邊長 = 外接圓半徑
        const float z0 = -1.0f;
        const float z1 =  0.0f;

        // 頂點數：
        // sides: 6 faces * 2 tris * 3 = 36
        // top cap: 6 tris * 3 = 18
        // bottom cap: 6 tris * 3 = 18
        // total = 72
        const size_t total = 72;

        VertexPN *v = (VertexPN *)malloc(sizeof(VertexPN) * total);
        if (!v)
        {
            fprintf(stderr, "Failed to allocate memory for hex prism vertices.\n");
            return;
        }

        // 預先算好六角形頂點（XY）
        float x[N];
        float y[N];
        for (int k = 0; k < N; k++)
        {
            float a = (float)k * (float)(M_PI / 3.0); // 0, 60, 120...
            x[k] = r * cosf(a);
            y[k] = r * sinf(a);
        }

        size_t idx = 0;

        // ======================
        // Side faces
        // ======================
        // 每個側面是 (i -> j) 的矩形，拆成兩個三角形
        // 側面法線：取該面中線方向 (x_i + x_j, y_i + y_j)，再 normalize
        for (int i = 0; i < N; i++)
        {
            int j = (i + 1) % N;

            float nx = x[i] + x[j];
            float ny = y[i] + y[j];
            normalize2(&nx, &ny);
            float nz = 0.0f;

            // tri 1: (i,bottom) (j,bottom) (j,top)
            push(v, &idx, x[i], y[i], z0, nx, ny, nz);
            push(v, &idx, x[j], y[j], z0, nx, ny, nz);
            push(v, &idx, x[j], y[j], z1, nx, ny, nz);

            // tri 2: (i,bottom) (j,top) (i,top)
            push(v, &idx, x[i], y[i], z0, nx, ny, nz);
            push(v, &idx, x[j], y[j], z1, nx, ny, nz);
            push(v, &idx, x[i], y[i], z1, nx, ny, nz);
        }

        // ======================
        // Top cap (CCW when viewed from +Z)
        // ======================
        // 法線固定 (0,0,1)
        for (int i = 0; i < N; i++)
        {
            int j = (i + 1) % N;

            // center, i, j
            push(v, &idx, 0.0f, 0.0f, z1, 0.0f, 0.0f, 1.0f);
            push(v, &idx, x[i], y[i], z1, 0.0f, 0.0f, 1.0f);
            push(v, &idx, x[j], y[j], z1, 0.0f, 0.0f, 1.0f);
        }

        // ======================
        // Bottom cap
        // ======================
        // 為了讓底面「外側」仍是 CCW（從外側看是 -Z 方向），
        // 這裡用 center, j, i（反過來）來維持外側面向外
        // 法線固定 (0,0,-1)
        for (int i = 0; i < N; i++)
        {
            int j = (i + 1) % N;

            // center, j, i
            push(v, &idx, 0.0f, 0.0f, z0, 0.0f, 0.0f, -1.0f);
            push(v, &idx, x[j], y[j], z0, 0.0f, 0.0f, -1.0f);
            push(v, &idx, x[i], y[i], z0, 0.0f, 0.0f, -1.0f);
        }

        glGenBuffers(1, &gVboNoteID);
        glBindBuffer(GL_ARRAY_BUFFER, gVboNoteID);
        glBufferData(GL_ARRAY_BUFFER, sizeof(VertexPN) * total, v, GL_STATIC_DRAW);
        gNumNoteVertices = (GLsizei)total;
    }
} // namespace Render