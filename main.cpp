#include "graphics.h"

#include "input.h"
#include "scene.h"

namespace {

Scene g_scene;
InputController g_input;
int g_lastTick = 0;

void displayCallback() {
    g_scene.render();
}

void reshapeCallback(int width, int height) {
    g_scene.resize(width, height);
}

void keyboardDownCallback(unsigned char key, int x, int y) {
    g_input.onKeyDown(key, x, y);
}

void keyboardUpCallback(unsigned char key, int x, int y) {
    g_input.onKeyUp(key, x, y);
}

void specialDownCallback(int key, int x, int y) {
    g_input.onSpecialDown(key, x, y);
}

void specialUpCallback(int key, int x, int y) {
    g_input.onSpecialUp(key, x, y);
}

void timerCallback(int) {
    const int currentTick = glutGet(GLUT_ELAPSED_TIME);
    float deltaTime = static_cast<float>(currentTick - g_lastTick) / 1000.0f;
    g_lastTick = currentTick;

    if (deltaTime < 0.0f || deltaTime > 0.1f) {
        deltaTime = 0.016f;
    }

    g_input.update(deltaTime);
    g_scene.update(deltaTime);

    glutPostRedisplay();
    glutTimerFunc(16, timerCallback, 0);
}

}  // namespace

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH | GLUT_MULTISAMPLE);
    glutInitWindowSize(1280, 720);
    glutCreateWindow("3D Windmill Environment Simulation");

#ifdef FREEGLUT
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);
#endif

    glutIgnoreKeyRepeat(1);

    g_scene.initialize();
    g_input.attachScene(&g_scene);

    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutKeyboardFunc(keyboardDownCallback);
    glutKeyboardUpFunc(keyboardUpCallback);
    glutSpecialFunc(specialDownCallback);
    glutSpecialUpFunc(specialUpCallback);

    g_lastTick = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, timerCallback, 0);
    glutMainLoop();
    return 0;
}
