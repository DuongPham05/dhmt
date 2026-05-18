// ============================================================
//  input.cpp  –  Keyboard and mouse input handling
// ============================================================

#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>

#include "../include/input.h"
#include "../include/camera.h"
#include "../include/scene.h"
#include "../include/door.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Internal mouse drag state
static bool mouseLeft  = false;
static bool mouseRight = false;
static int  lastMX = 0, lastMY = 0;

// ============================================================
void keyboard(unsigned char key, int /*x*/, int /*y*/)
{
    float rx = cosf(camYaw  * (float)M_PI / 180.0f);
    float rz = sinf(camYaw  * (float)M_PI / 180.0f);

    switch(key){
    // --- Movement ---
    case 'w': case 'W': camX += moveSpeed*rx; camZ += moveSpeed*rz; break;
    case 's': case 'S': camX -= moveSpeed*rx; camZ -= moveSpeed*rz; break;
    case 'a': case 'A': camX += moveSpeed*rz; camZ -= moveSpeed*rx; break;
    case 'd': case 'D': camX -= moveSpeed*rz; camZ += moveSpeed*rx; break;
    case 'q': case 'Q': camY += moveSpeed; break;
    case 'e': case 'E': camY -= moveSpeed; break;

    // --- Toggles ---
    case 'l': case 'L': lightOn = !lightOn; break;
    case 'f': case 'F': fanOn   = !fanOn;   break;

    // --- Door ---
    case 'o': case 'O':
        doorAngle = (doorAngle < 85.0f) ? doorAngle + 10.0f : 90.0f;
        break;
    case 'c': case 'C':
        doorAngle = (doorAngle > 5.0f)  ? doorAngle - 10.0f : 0.0f;
        break;

    // --- Quit ---
    case 27: exit(0);
    }
    glutPostRedisplay();
}

// ============================================================
void mouseButton(int button, int state, int x, int y)
{
    if(button == GLUT_LEFT_BUTTON){
        mouseLeft = (state == GLUT_DOWN);
        lastMX = x; lastMY = y;
    }
    if(button == GLUT_RIGHT_BUTTON){
        mouseRight = (state == GLUT_DOWN);
        lastMX = x; lastMY = y;
    }
    // Scroll wheel zoom
    if(button == 3){ camZ -= 0.35f; glutPostRedisplay(); }
    if(button == 4){ camZ += 0.35f; glutPostRedisplay(); }
}

// ============================================================
void mouseMotion(int x, int y)
{
    float dx = (float)(x - lastMX);
    float dy = (float)(lastMY - y);
    lastMX = x; lastMY = y;

    if(mouseLeft){
        camYaw   += dx * mouseSens;
        camPitch += dy * mouseSens;
        if(camPitch >  89.0f) camPitch =  89.0f;
        if(camPitch < -89.0f) camPitch = -89.0f;
        glutPostRedisplay();
    }
    if(mouseRight){
        float rx = cosf(camYaw * (float)M_PI / 180.0f);
        float rz = sinf(camYaw * (float)M_PI / 180.0f);
        float spd = dy * 0.04f;
        camX += spd*rx; camZ += spd*rz;
        glutPostRedisplay();
    }
}
