// interaction_windows.cpp
// FreeGLUT program implementing:
// - double buffering, main window + subwindow + window2
// - menus and keyboard interaction
// - animations: rotating squares, rotating triangle, breathing circle
// - extra: left click spawns breathing circles (random color)
// Compile: link with freeglut and opengl32 (Windows: freeglut.lib, opengl32.lib)

#include <GL/freeglut.h>
#include <cmath>
#include <vector>
#include <cstdlib>
#include <ctime>

// -------------------- GLOBALS --------------------
int mainWin = 0;
int subWin = 0;
int win2 = 0;

const int MAIN_W = 500, MAIN_H = 500;
bool animate = true;

// square rotation angle
float squareAngle = 0.0f;
// triangle angle (window2)
float triAngle = 0.0f;
// circle scale phase for breathing (window2)
float circlePhase = 0.0f;

// Square color (for all layers)
int squareColorMode = 0; // 0 = black/white, 1 = red, 2 = green

// Subwindow background color
float subBgR = 0.1f, subBgG = 0.2f, subBgB = 0.3f;

// Window2 shapes color
float w2_color[3] = { 0.9f, 0.2f, 0.2f }; // default red-ish

// Extra breathing circles (main window)
struct BreathingCircle {
    float x, y;   // position (NDC coords)
    float phase;  // animation phase
    float r, g, b; // color
};
std::vector<BreathingCircle> spawnedCircles;

// -------------------- UTIL --------------------
float rand01() { return (float)rand() / (float)RAND_MAX; }

// Convert pixel coords to normalized coords [-1,1]
void pixelToNDC_main(int px, int py, int w, int h, float& nx, float& ny) {
    nx = (2.0f * px) / (float)w - 1.0f;
    ny = 1.0f - (2.0f * py) / (float)h;
}

// -------------------- DRAW HELPERS --------------------
void drawFilledSquare(float halfSize) {
    glBegin(GL_TRIANGLES);
    glVertex2f(-halfSize, halfSize);
    glVertex2f(-halfSize, -halfSize);
    glVertex2f(halfSize, -halfSize);

    glVertex2f(halfSize, -halfSize);
    glVertex2f(halfSize, halfSize);
    glVertex2f(-halfSize, halfSize);
    glEnd();
}

void drawCircle(float cx, float cy, float radius, int segments = 64) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; i++) {
        float a = 2.0f * 3.14159265f * i / segments;
        glVertex2f(cx + cosf(a) * radius, cy + sinf(a) * radius);
    }
    glEnd();
}

void drawEllipse(float cx, float cy, float rx, float ry, int segments = 64) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; i++) {
        float a = 2.0f * 3.14159265f * i / segments;
        glVertex2f(cx + cosf(a) * rx, cy + sinf(a) * ry);
    }
    glEnd();
}

void drawTriangleCentered(float r) {
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < 3; i++) {
        float a = i * (2.0f * 3.14159265f / 3.0f);
        glVertex2f(cosf(a) * r, sinf(a) * r);
    }
    glEnd();
}

// -------------------- RENDER FUNCTIONS --------------------
void displayMain() {
    glutSetWindow(mainWin);
    glClearColor(0.12f, 0.12f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();
    glPushMatrix();
    glRotatef(squareAngle, 0.0f, 0.0f, 1.0f);

    int layers = 8;
    float maxHalf = 0.4f;
    for (int i = 0; i < layers; i++) {
        float frac = 1.0f - (float)i / (float)(layers - 1);
        float half = maxHalf * frac;
        if (squareColorMode == 0) {
            if (i % 2 == 0) glColor3f(1, 1, 1);
            else glColor3f(0, 0, 0);
        }
        else if (squareColorMode == 1) {
            glColor3f(1, 0, 0);
        }
        else {
            glColor3f(0, 1, 0);
        }
        drawFilledSquare(half);
    }
    glPopMatrix();

    // draw breathing circles (extra)
    for (auto& c : spawnedCircles) {
        float phase = c.phase + circlePhase;
        float bradius = 0.03f + 0.02f * (sinf(phase) + 1.0f);
        glColor3f(c.r, c.g, c.b);
        drawCircle(c.x, c.y, bradius, 32);
    }

    glutSwapBuffers();
}

void displaySub() {
    glutSetWindow(subWin);
    glClearColor(subBgR, subBgG, subBgB, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();
    glColor3f(0.8f, 0.6f, 0.2f);
    drawEllipse(0.0f, 0.0f, 0.6f, 0.35f, 64);

    glutSwapBuffers();
}

void displayWin2() {
    glutSetWindow(win2);
    glClearColor(0.15f, 0.18f, 0.22f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glLoadIdentity();
    float radius = 0.07f + 0.04f * (sinf(circlePhase) + 1.0f);
    glColor3f(w2_color[0], w2_color[1], w2_color[2]);
    drawCircle(-0.35f, -0.15f, radius, 64);

    glPushMatrix();
    glTranslatef(0.35f, 0.0f, 0.0f);
    glRotatef(triAngle, 0.0f, 0.0f, 1.0f);
    glColor3f(w2_color[0], w2_color[1], w2_color[2]);
    drawTriangleCentered(0.18f);
    glPopMatrix();

    glutSwapBuffers();
}

// -------------------- IDLE --------------------
void idleFunc() {
    if (!animate) return;

    squareAngle += 0.3f;
    if (squareAngle > 360) squareAngle -= 360;

    triAngle -= 0.8f;
    if (triAngle < -360) triAngle += 360;

    circlePhase += 0.05f;

    if (mainWin) glutPostWindowRedisplay(mainWin);
    if (subWin)  glutPostWindowRedisplay(subWin);
    if (win2)    glutPostWindowRedisplay(win2);
}

// -------------------- MENUS --------------------
void mainMenuHandler(int id) {
    switch (id) {
    case 1: animate = false; break;
    case 2: animate = true; break;
    case 10: squareColorMode = 0; break;
    case 11: squareColorMode = 1; break;
    case 12: squareColorMode = 2; break;
    }
}

void subBgMenuHandler(int id) {
    switch (id) {
    case 20: subBgR = 0.1f; subBgG = 0.2f; subBgB = 0.3f; break;
    case 21: subBgR = 0.9f; subBgG = 0.9f; subBgB = 0.9f; break;
    case 22: subBgR = 0.0f; subBgG = 0.3f; subBgB = 0.0f; break;
    }
    if (subWin) glutPostWindowRedisplay(subWin);
}

// -------------------- KEYBOARD --------------------
void keyboardWin2(unsigned char key, int, int) {
    switch (key) {
    case 'r': case 'R': w2_color[0] = 1; w2_color[1] = 0; w2_color[2] = 0; break;
    case 'g': case 'G': w2_color[0] = 0; w2_color[1] = 1; w2_color[2] = 0; break;
    case 'b': case 'B': w2_color[0] = 0; w2_color[1] = 0; w2_color[2] = 1; break;
    case 'y': case 'Y': w2_color[0] = 1; w2_color[1] = 1; w2_color[2] = 0; break;
    case 'o': case 'O': w2_color[0] = 1; w2_color[1] = 0.5f; w2_color[2] = 0; break;
    case 'p': case 'P': w2_color[0] = 0.6f; w2_color[1] = 0.2f; w2_color[2] = 0.8f; break;
    case 'w': case 'W': w2_color[0] = 1; w2_color[1] = 1; w2_color[2] = 1; break;
    }
    if (win2) glutPostWindowRedisplay(win2);
}

// -------------------- MOUSE --------------------
void mouseMain(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        float nx, ny;
        int w = glutGet(GLUT_WINDOW_WIDTH);
        int h = glutGet(GLUT_WINDOW_HEIGHT);
        pixelToNDC_main(x, y, w, h, nx, ny);
        BreathingCircle bc;
        bc.x = nx; bc.y = ny;
        bc.phase = rand01() * 6.28f;
        bc.r = 0.2f + 0.8f * rand01();
        bc.g = 0.2f + 0.8f * rand01();
        bc.b = 0.2f + 0.8f * rand01();
        spawnedCircles.push_back(bc);
    }
}

// -------------------- MAIN --------------------
int main(int argc, char** argv) {
    srand((unsigned int)time(NULL));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(MAIN_W, MAIN_H);

    // main window
    mainWin = glutCreateWindow("Main Window");
    glutDisplayFunc(displayMain);
    glutReshapeFunc([](int w, int h) {
        glViewport(0, 0, w, h);
        glMatrixMode(GL_PROJECTION); glLoadIdentity();
        glOrtho(-1, 1, -1, 1, -1, 1);
        });
    glutMouseFunc(mouseMain);

    // subwindow
    subWin = glutCreateSubWindow(mainWin, MAIN_W / 2, MAIN_H / 2, MAIN_W / 2, MAIN_H / 2);
    glutDisplayFunc(displaySub);
    glutReshapeFunc([](int w, int h) {
        glViewport(0, 0, w, h);
        glMatrixMode(GL_PROJECTION); glLoadIdentity();
        glOrtho(-1, 1, -1, 1, -1, 1);
        });

    // window 2
    glutInitWindowSize(400, 400);
    win2 = glutCreateWindow("Window 2");
    glutDisplayFunc(displayWin2);
    glutReshapeFunc([](int w, int h) {
        glViewport(0, 0, w, h);
        glMatrixMode(GL_PROJECTION); glLoadIdentity();
        glOrtho(-1, 1, -1, 1, -1, 1);
        });
    glutKeyboardFunc(keyboardWin2);

    // idle
    glutIdleFunc(idleFunc);

    // ----- attach menus -----
    // main window menu
    int sqColors = glutCreateMenu(mainMenuHandler);
    glutAddMenuEntry("White", 10);
    glutAddMenuEntry("Red", 11);
    glutAddMenuEntry("Green", 12);

    int mainMenuId = glutCreateMenu(mainMenuHandler);
    glutAddMenuEntry("Stop Animation", 1);
    glutAddMenuEntry("Start Animation", 2);
    glutAddSubMenu("Square Colors ->", sqColors);
    glutSetWindow(mainWin);
    glutAttachMenu(GLUT_RIGHT_BUTTON);

    // subwindow menu
    int subMenuId = glutCreateMenu(subBgMenuHandler);
    glutAddMenuEntry("Default Background", 20);
    glutAddMenuEntry("White Background", 21);
    glutAddMenuEntry("Greenish Background", 22);
    glutSetWindow(subWin);
    glutAttachMenu(GLUT_RIGHT_BUTTON);

    glutMainLoop();
    return 0;
}
