/*
 * camera.cpp  --  Owner: Faisal Ahmed Sany
 * Scrolling camera and the two projections (world and screen).
 * Write your code inside each function. Do not rename functions or change common.h.
 * Steps: Group Work Guide, Section 8 Step 3.
 */
#include "common.h"

// ID: ANI-17
// Smooth follow: camX += (target - camX) * 0.1, then clamp to the world.
void updateCamera()
{
}

// Helper (no ID): gluOrtho2D(camX, camX + WIN_W, camY, camY + WIN_H)
void applyWorldCamera()
{
}

// Helper (no ID): gluOrtho2D(0, WIN_W, 0, WIN_H) for HUD and menus
void applyScreenCamera()
{
}
