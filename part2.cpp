// part2.cpp - improved version: gradient cube + depth + initial rotation
#include <GL/freeglut.h>
#include <iostream>
#include <cctype>

// режим трансформации
enum Mode { SCALE, ROTATE, TRANSLATE };
Mode currentMode = SCALE;

// трансформации
float scaleX = 1.0f, scaleY = 1.0f, scaleZ = 1.0f;
float rotX = 25.0f, rotY = 45.0f, rotZ = 0.0f; // <-- начальный поворот, чтобы куб был "3D"
float transX = 0.0f, transY = 0.0f, transZ = 0.0f;

// шаги (дельты)
float deltaScale = 0.1f;
float deltaRot = 5.0f;
float deltaTrans = 0.1f;

void printControls() {
    std::cout << "=== Assignment2_OpenGL (Part2) ===\n";
    std::cout << "Right click menu: choose mode (SCALE / ROTATE / TRANSLATE)\n";
    std::cout << "Keys:\n";
    std::cout << "  X/x - increase/decrease X (hold Shift for uppercase to increase)\n";
    std::cout << "  Y/y - increase/decrease Y\n";
    std::cout << "  Z/z - increase/decrease Z\n";
    std::cout << "  +   - increase delta\n";
    std::cout << "  -   - decrease delta\n";
    std::cout << "  r   - reset all transformations\n\n";
    std::cout << "Current initial rotation: rotX=" << rotX << " rotY=" << rotY << " rotZ=" << rotZ << "\n";
}

// –исуем куб, задава€ цвет дл€ каждой вершины (получаетс€ градиент)
void drawGradientCube() {
    // вершины (x,y,z)
    GLfloat v[8][3] = {
        {-0.5f,-0.5f,-0.5f}, // 0
        { 0.5f,-0.5f,-0.5f}, // 1
        { 0.5f, 0.5f,-0.5f}, // 2
        {-0.5f, 0.5f,-0.5f}, // 3
        {-0.5f,-0.5f, 0.5f}, // 4
        { 0.5f,-0.5f, 0.5f}, // 5
        { 0.5f, 0.5f, 0.5f}, // 6
        {-0.5f, 0.5f, 0.5f}  // 7
    };
    // цвета дл€ каждой вершины (подбираем €ркие "радужные")
    GLfloat c[8][3] = {
        {1.0f, 0.0f, 0.0f},  // red
        {1.0f, 1.0f, 0.0f},  // yellow
        {0.0f, 1.0f, 1.0f},  // cyan
        {1.0f, 0.0f, 1.0f},  // magenta
        {1.0f, 0.5f, 0.0f},  // orange
        {0.0f, 1.0f, 0.0f},  // green
        {0.0f, 0.0f, 1.0f},  // blue
        {0.5f, 0.0f, 0.5f}   // purple
    };

    // шесть граней, кажда€ через 4 индекса (ccw)
    int faces[6][4] = {
        {4,5,6,7}, // front
        {0,1,2,3}, // back
        {0,4,7,3}, // left
        {1,5,6,2}, // right
        {3,7,6,2}, // top
        {0,1,5,4}  // bottom
    };

    for (int f = 0; f < 6; ++f) {
        glBegin(GL_QUADS);
        for (int k = 0; k < 4; ++k) {
            int idx = faces[f][k];
            glColor3fv(c[idx]);
            glVertex3fv(v[idx]);
        }
        glEnd();
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // пор€док применени€: scale -> rotate -> translate
    // OpenGL: вызывать translate, затем rotate, затем scale (тогда итогова€ матрица = T*R*S,
    // и вершина будет подвергнута S, затем R, затем T)
    glTranslatef(transX, transY, transZ);
    glRotatef(rotX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);
    glScalef(scaleX, scaleY, scaleZ);

    drawGradientCube();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (w <= h)
        glOrtho(-2, 2, -2 * (GLfloat)h / w, 2 * (GLfloat)h / w, -10, 10);
    else
        glOrtho(-2 * (GLfloat)w / h, 2 * (GLfloat)w / h, -2, 2, -10, 10);
    glMatrixMode(GL_MODELVIEW);
}

void printCurrentValues() {
    std::cout << "S=(" << scaleX << "," << scaleY << "," << scaleZ << ") "
        << "R=(" << rotX << "," << rotY << "," << rotZ << ") "
        << "T=(" << transX << "," << transY << "," << transZ << ") "
        << "deltaScale=" << deltaScale << " deltaRot=" << deltaRot << " deltaTrans=" << deltaTrans << "\n";
}

void keyboard(unsigned char key, int x, int y) {
    bool upper = std::isupper((unsigned char)key);
    char lower = std::tolower((unsigned char)key);

    if (lower == 'x') {
        if (upper) {
            if (currentMode == SCALE) scaleX += deltaScale;
            if (currentMode == ROTATE) rotX += deltaRot;
            if (currentMode == TRANSLATE) transX += deltaTrans;
        }
        else {
            if (currentMode == SCALE) scaleX -= deltaScale;
            if (currentMode == ROTATE) rotX -= deltaRot;
            if (currentMode == TRANSLATE) transX -= deltaTrans;
        }
    }
    else if (lower == 'y') {
        if (upper) {
            if (currentMode == SCALE) scaleY += deltaScale;
            if (currentMode == ROTATE) rotY += deltaRot;
            if (currentMode == TRANSLATE) transY += deltaTrans;
        }
        else {
            if (currentMode == SCALE) scaleY -= deltaScale;
            if (currentMode == ROTATE) rotY -= deltaRot;
            if (currentMode == TRANSLATE) transY -= deltaTrans;
        }
    }
    else if (lower == 'z') {
        if (upper) {
            if (currentMode == SCALE) scaleZ += deltaScale;
            if (currentMode == ROTATE) rotZ += deltaRot;
            if (currentMode == TRANSLATE) transZ += deltaTrans;
        }
        else {
            if (currentMode == SCALE) scaleZ -= deltaScale;
            if (currentMode == ROTATE) rotZ -= deltaRot;
            if (currentMode == TRANSLATE) transZ -= deltaTrans;
        }
    }
    else if (key == '+') {
        if (currentMode == SCALE) deltaScale += 0.05f;
        if (currentMode == ROTATE) deltaRot += 1.0f;
        if (currentMode == TRANSLATE) deltaTrans += 0.05f;
        std::cout << "Delta increased\n";
    }
    else if (key == '-') {
        if (currentMode == SCALE && deltaScale > 0.05f) deltaScale -= 0.05f;
        if (currentMode == ROTATE && deltaRot > 1.0f) deltaRot -= 1.0f;
        if (currentMode == TRANSLATE && deltaTrans > 0.05f) deltaTrans -= 0.05f;
        std::cout << "Delta decreased\n";
    }
    else if (lower == 'r') {
        scaleX = scaleY = scaleZ = 1.0f;
        rotX = rotY = rotZ = 0.0f;
        transX = transY = transZ = 0.0f;
        std::cout << "Reset transformations\n";
    }

    printCurrentValues();
    glutPostRedisplay();
}

void menuHandler(int v) {
    if (v == 1) currentMode = SCALE;
    if (v == 2) currentMode = ROTATE;
    if (v == 3) currentMode = TRANSLATE;
    std::cout << "Mode switched to: ";
    if (v == 1) std::cout << "SCALE\n";
    if (v == 2) std::cout << "ROTATE\n";
    if (v == 3) std::cout << "TRANSLATE\n";
    printCurrentValues();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    // важно: GLUT_DEPTH чтобы был depth buffer
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(700, 700);
    glutCreateWindow("3D Cube Transformations (Part2)");

    // глубина + сглаженное окрашивание
    glEnable(GL_DEPTH_TEST);
    glClearDepth(1.0f);
    glDepthFunc(GL_LEQUAL);
    glShadeModel(GL_SMOOTH);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    int menu = glutCreateMenu(menuHandler);
    glutAddMenuEntry("Scale", 1);
    glutAddMenuEntry("Rotate", 2);
    glutAddMenuEntry("Translate", 3);
    glutAttachMenu(GLUT_RIGHT_BUTTON);

    printControls();
    printCurrentValues();

    glutMainLoop();
    return 0;
}
