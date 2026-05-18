// ============================================================
//  camera.cpp  –  FPS camera
//  Room: x[-10..10], z[-6..6], height 4
//  Default: đứng gần cửa chính (z≈+5), nhìn vào phòng (-Z)
// ============================================================

#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/glu.h>
#include <cmath>
#include "../include/camera.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

float camX      =  4.0f;   // giữa main room (x center = 4)
float camY      =  1.7f;   // chiều cao mắt người
float camZ      =  5.2f;   // gần cửa chính (z = +6)
float camYaw    = -90.0f;  // nhìn về -X (vào phòng)
float camPitch  = -10.0f;
float moveSpeed =  0.14f;
float mouseSens =  0.20f;

void initCamera()
{
    camX     =  4.0f;
    camY     =  1.7f;
    camZ     =  5.2f;
    camYaw   = -90.0f;
    camPitch = -10.0f;
}

void cameraApplyLookAt()
{
    float rx = cosf(camPitch*(float)M_PI/180.f)*cosf(camYaw*(float)M_PI/180.f);
    float ry = sinf(camPitch*(float)M_PI/180.f);
    float rz = cosf(camPitch*(float)M_PI/180.f)*sinf(camYaw*(float)M_PI/180.f);
    gluLookAt(camX, camY, camZ,
              camX+rx, camY+ry, camZ+rz,
              0.0, 1.0, 0.0);
}
