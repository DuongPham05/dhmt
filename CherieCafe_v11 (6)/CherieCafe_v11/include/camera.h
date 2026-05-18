#pragma once
// ============================================================
//  camera.h  –  Camera state and apply functions
// ============================================================

extern float camX, camY, camZ;
extern float camYaw, camPitch;
extern float moveSpeed, mouseSens;

void initCamera();         // set default values
void cameraApplyLookAt();  // call gluLookAt with current state
