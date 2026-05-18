#pragma once
// ============================================================
//  config.h  –  Global constants
//  v11b: room scaled down to realistic cafe proportions
// ============================================================

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Room dimensions  (main + prep combined)
// Main room:  x ∈ [0 .. 12],  z ∈ [-6 .. +6]  → 12 wide, 12 deep
// Prep room:  x ∈ [-8 .. 0],  z ∈ [-6 .. +6]  →  8 wide, 12 deep
// Total:      ROOM_W = 20, ROOM_D = 12, height = 4

constexpr float ROOM_W = 28.0f;
constexpr float ROOM_H =  4.0f;
constexpr float ROOM_D = 16.0f;

// Prep room
constexpr float PC_W  =  8.0f;
constexpr float PC_D  = ROOM_D;
constexpr float PC_H  =  ROOM_H;
constexpr float PC_X0 = -ROOM_W * 0.5f;           // = -10 (left outer wall)
constexpr float PC_X1 =  PC_X0 + PC_W;            // =  -2 (dividing wall)
constexpr float PC_Z0 = -PC_D  * 0.5f;            // =  -6
constexpr float PC_Z1 =  PC_D  * 0.5f;            // =  +6

// Door constants
constexpr float DOOR2_ZC =  0.0f;
constexpr float DOOR2_W  =  1.4f;
constexpr float DOOR2_H  =  2.4f;
