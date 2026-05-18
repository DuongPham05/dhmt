#pragma once
// ============================================================
//  decoration.h  –  Plants, paintings, corner decor, seating
// ============================================================

void drawCornerDecor();         // 4-corner decorations + floor lamps
void drawPlants();              // scattered accent plants
void drawPaintings();           // wall art frames
void drawVIPBox();              // community table area (no partition wall)
void drawSeatingArea();         // main seating: 5 modern + 3 round
void drawPrepSeatingArea();     // seating inside prep room

// Shared table helpers
void drawLongBenchTable(float cx, float cz, float w, float d);
void drawSquareTable4(float cx, float cz);

void drawRockGarden(float cx, float cz, float scale = 1.0f);  // hon non bo
