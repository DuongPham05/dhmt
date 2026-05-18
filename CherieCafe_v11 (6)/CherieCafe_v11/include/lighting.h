#pragma once
// ============================================================
//  lighting.h  –  Lights: pendant lamps, ceiling fans, neon sign (den)
// ============================================================

extern bool lightOn;   // global on/off toggle

// Ceiling fan (animated via fanAngle)
void drawCeilingFan(float cx, float cy, float cz);

// Pendant lamp – also sets GL_LIGHT[lightIdx]
void drawPendantLight(float cx, float cy, float cz, int lightIdx);

// Neon sign "DDN Cafe" on -X wall + halo light
void drawNeonSign();
