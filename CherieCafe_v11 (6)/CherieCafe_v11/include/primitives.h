#pragma once
// ============================================================
//  primitives.h  –  Shared drawing utilities & material helpers
//  All sub-modules include this header.
// ============================================================

// ---- Material helpers ----
void setMaterial(float r, float g, float b,
                 float spec = 0.25f, float shin = 28.0f);

void setEmissiveMaterial(float r, float g, float b,
                         float er, float eg, float eb);

// ---- Primitive shapes ----
void drawBox(float x, float y, float z,
             float w, float h, float d);

void drawCylinder(float cx, float y0, float cz,
                  float r_bot, float r_top, float height, int seg = 20);

void drawDisk(float cx, float y, float cz, float r, int seg = 28);
