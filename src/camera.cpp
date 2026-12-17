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

    float targetX = player.x - WIN_W / 2;
    float targetY = player.y - WIN_H / 3;


    camX += (targetX - camX) * 0.1f;
    camY += (targetY - camY) * 0.1f;

    if (camX < 0)
    {
        camX = 0;
    }
    if (camX > WORLD_W - WIN_W)
    {
        camX = WORLD_W - WIN_W;
    }
    if (camY < 0)
    {
        camY = 0;
    }
    if (camY > WORLD_H - WIN_H)
    {
        camY = WORLD_H - WIN_H;
    }
}

// Helper (no ID): gluOrtho2D(camX, camX + WIN_W, camY, camY + WIN_H)
void applyWorldCamera()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(camX, camX + WIN_W, camY, camY + WIN_H);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Helper (no ID): gluOrtho2D(0, WIN_W, 0, WIN_H) for HUD and menus
void applyScreenCamera()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIN_W, 0, WIN_H);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
