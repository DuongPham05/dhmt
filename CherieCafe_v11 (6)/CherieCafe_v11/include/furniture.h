#pragma once
// ============================================================
//  furniture.h  –  Tables, chairs, bar stools (ban_ghe)
// ============================================================

// --- Core chair / table primitives ---
void drawChair(float cx, float cz, float angleDeg);
void drawRoundTable(float cx, float cz);
void drawRoundTableSet(float cx, float cz);   // 1 table + 4 chairs

// --- v10 modern set (metal legs + wood seat) ---
void drawModernChair(float cx, float cz, float angleDeg);
void drawModernTable(float cx, float cz);
void drawModernTableSet(float cx, float cz);  // 1 table + 4 modern chairs

// --- Bar stools ---
void drawBarStools(float cx, float cz, int count, float spacing);

// --- Coffee cup (shared decoration) ---
void drawCoffeeCup(float x, float y, float z);
