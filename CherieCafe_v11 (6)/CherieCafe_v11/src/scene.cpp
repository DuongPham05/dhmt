// ============================================================
//  scene.cpp  –  Scene orchestrator  v11b
//  Room resized: ROOM_W=20, ROOM_D=12, ROOM_H=4
//  Main room x: [-2..+10],  z: [-6..+6]   (12 wide, 12 deep)
//  Prep room x: [-10..-2],  z: [-6..+6]
// ============================================================

#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

#include "../include/scene.h"
#include "../include/config.h"
#include "../include/architecture.h"
#include "../include/furniture.h"
#include "../include/lighting.h"
#include "../include/bar_counter.h"
#include "../include/decoration.h"
#include "../include/door.h"

bool  fanOn    = true;
float fanAngle = 0.0f;
bool  lightOn  = true;

// ── Pendant lights: 6 lights over seating positions ──────────
//   Main room center x = (-2+10)/2 = 4,  z center = 0
const float LIGHT_POS[8][2] = {
    { 1.5f,  3.5f},   // front-left zone
    { 4.5f,  3.5f},   // front-center zone
    { 7.5f,  3.0f},   // front-right zone
    { 1.5f, -3.5f},   // back-left zone
    { 4.5f, -3.5f},   // back-center zone
    { 7.5f, -3.0f},   // back-right zone
    { 4.0f,  0.0f},   // mid-left
    { 7.0f,  0.0f},   // mid-right
};

void setupLighting()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
    GLfloat globalAmb[] = {0.12f, 0.10f, 0.08f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb);
    glShadeModel(GL_SMOOTH);
}

void initLights()
{
    for(int i = 0; i < 8; i++)
        glDisable(GL_LIGHT0 + i);
}

void applySpotlights()
{
    for(int i = 0; i < 8; i++)
        glDisable(GL_LIGHT0 + i);
    glDisable(GL_LIGHT6);
    glDisable(GL_LIGHT7);
}

// ============================================================
void renderScene()
{
    applySpotlights();

    // 1. Structure
    drawFloor();
    drawCeiling();
    drawWalls();

    // 2. Bar counters
    drawServiceCounter();
    drawModernBarCounter();

    // 3. Neon sign + 8 pendant lights
    drawNeonSign();
    for(int i = 0; i < 8; i++)
        drawPendantLight(LIGHT_POS[i][0], ROOM_H, LIGHT_POS[i][1], i);

    // 4. Ceiling fans (2 in main room)
    drawCeilingFan( 2.5f, ROOM_H - 0.01f,  2.0f);
    drawCeilingFan( 6.5f, ROOM_H - 0.01f, -2.0f);

    // 5. Corner decor (plants, shelves – NO floor lamps)
    drawCornerDecor();

    // 6. Plants + paintings
    drawPlants();
    drawPaintings();

    // 7. Hòn non bộ – giữa phòng chính
    //    Main room center: x = 4, z = 0
    drawRockGarden(4.0f, 0.0f, 4.0f);  // 4x scale

    // 8. Bar stools (dọc quầy, phía trước counter bar bên phải)
    //    Bar counter at x ≈ hw-1.5 = 8.5,  stools at x = 7.0, z: -2..+2
    drawBarStools(7.0f, -1.5f, 3, 1.2f);

    // 9. Seating area (main room  x:[-2..10], z:[-6..6])
    drawSeatingArea();

    // 10. VIP/community long bench table
    drawVIPBox();

    // 11. Prep room
    drawPrepRoom();
    drawPrepSeatingArea();

    // 12. Main door
    drawMainDoor();
}

void timerCallback(int)
{
    if(fanOn){
        fanAngle += 3.5f;
        if(fanAngle >= 360.0f) fanAngle -= 360.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(16, timerCallback, 0);
}
