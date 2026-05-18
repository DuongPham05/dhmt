// ============================================================
//  main.cpp  –  Entry point, GLUT setup, display, reshape
//
//  Cherie Cafe & Bakery  –  3D OpenGL / GLUT
//  Controls:
//    W / S / A / D        – FPS movement
//    Q / E                – up / down
//    Mouse LEFT + drag    – look around
//    Mouse RIGHT + drag   – zoom/pan
//    Scroll wheel         – zoom
//    L                    – toggle lights
//    F                    – toggle ceiling fans
//    O / C                – open / close front door
//    ESC                  – quit
// ============================================================

#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include "include/camera.h"
#include "include/scene.h"
#include "include/input.h"

// ============================================================
//  display
// ============================================================
static void display()
{
    // Always restore blend/depth state in case sub-module forgot
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    cameraApplyLookAt();

    if(lightOn) glEnable(GL_LIGHTING);
    else        glDisable(GL_LIGHTING);

    renderScene();

    glutSwapBuffers();
}

// ============================================================
//  reshape
// ============================================================
static void reshape(int w, int h)
{
    if(h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(58.0, (double)w / h, 0.20, 120.0);
    glMatrixMode(GL_MODELVIEW);
}

// ============================================================
//  init
// ============================================================
static void init()
{
    glClearColor(0.06f, 0.05f, 0.04f, 1.0f);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glDepthRange(0.0, 1.0);
    glClearDepth(1.0);

    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // Global ambient + shade model
    GLfloat globalAmb[] = {0.15f, 0.12f, 0.08f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);
    glShadeModel(GL_SMOOTH);

    initLights();
    initCamera();
}

// ============================================================
//  main
// ============================================================
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1280, 720);
    glutInitWindowPosition(80, 50);
    glutCreateWindow("Cherie Cafe & Bakery  –  3D OpenGL");

    init();

    glutDisplayFunc (display);
    glutReshapeFunc (reshape);
    glutKeyboardFunc(keyboard);
    glutMouseFunc   (mouseButton);
    glutMotionFunc  (mouseMotion);
    glutTimerFunc   (16, timerCallback, 0);

    glutMainLoop();
    return 0;
}
