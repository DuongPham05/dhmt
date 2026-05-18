#pragma once
// ============================================================
//  scene.h  –  Global state shared across all modules
// ============================================================

extern bool  fanOn;      // ceiling fan spinning
extern float fanAngle;   // current fan blade angle (degrees)
extern bool  lightOn;    // pendant lights on/off

// Pendant light positions (8 lights)
extern const float LIGHT_POS[8][2];

// Called once at startup to configure OpenGL lighting model
void setupLighting();

// Called once at startup to initialize light slots
void initLights();

// Called every frame before rendering objects
void applySpotlights();

// Main scene render – calls all sub-modules in order
void renderScene();

// Animation timer tick
void timerCallback(int value);
