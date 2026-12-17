/*
 * hud.cpp  --  Owner: Faisal Ahmed Sany
 * Score panel, hearts and flood meter (all screen space).
 * Write your code inside each function. Do not rename functions or change common.h.
 * Steps and positions: Group Work Guide, Section 8 Step 4.
 */
#include "common.h"

// ID: OBJ-19
// Panel at (10, 535), 230 x 55: score, supplies, level.
void drawHUD()
{
    char text[60];

    glColor3f(0.05f, 0.08f, 0.15f);
    drawRect(10, 535, 230, 55);

    glColor3f(0.4f, 0.7f, 1.0f);
    bresenhamLine(10, 535, 240, 535);
    bresenhamLine(240, 535, 240, 590);
    bresenhamLine(240, 590, 10, 590);
    bresenhamLine(10, 590, 10, 535);


    glColor3f(1.0f, 1.0f, 1.0f);
    sprintf(text, "Score: %d", player.score);
    drawText(20, 568, text, GLUT_BITMAP_HELVETICA_18);


    glColor3f(1.0f, 0.9f, 0.3f);
    sprintf(text, "Supplies: %d / %d", player.supplies, suppliesRequired);
    drawText(20, 545, text, GLUT_BITMAP_HELVETICA_12);


    glColor3f(0.5f, 0.8f, 1.0f);
    sprintf(text, "Level %d", currentLevel);
    drawText(185, 568, text, GLUT_BITMAP_HELVETICA_12);

    if (rectsOverlap(player.x, player.y, player.w, player.h,
                     goalZone.x, goalZone.y, goalZone.w, goalZone.h)
        && player.supplies < suppliesRequired)
    {
        glColor3f(1.0f, 0.4f, 0.3f);
        sprintf(text, "Collect %d more supplies!", suppliesRequired - player.supplies);
        drawText(300, 40, text, GLUT_BITMAP_HELVETICA_18);
    }
}

// ID: OBJ-20
// Hearts at x = 590..780, y = 560, one per life.
void drawLives()
{
    for (int i = 0; i < player.lives; i++)
    {

        int x = 780 - i * 40;
        int y = 560;

        glColor3f(0.9f, 0.1f, 0.2f);


        filledMidpointCircle(x - 6, y + 4, 7);
        filledMidpointCircle(x + 6, y + 4, 7);

        glBegin(GL_TRIANGLES);
        glVertex2i(x - 13, y + 2);
        glVertex2i(x + 13, y + 2);
        glVertex2i(x, y - 14);
        glEnd();
    }
}

// ID: OBJ-21
// Vertical bar at (770, 100), 20 x 380; red above 0.8.
void drawFloodMeter()
{

    float fill = 1.0f - (player.y - water.level) / 300.0f;

    if (fill < 0.0f)
    {
        fill = 0.0f;
    }
    if (fill > 1.0f)
    {
        fill = 1.0f;
    }


    glColor3f(0.05f, 0.08f, 0.15f);
    drawRect(770, 100, 20, 380);

    if (fill > 0.8f)
    {
        glColor3f(1.0f, 0.2f, 0.2f);
    }
    else
    {
        glColor3f(0.2f, 0.6f, 1.0f);
    }
    drawRect(770, 100, 20, 380 * fill);

    glColor3f(1.0f, 1.0f, 1.0f);
    bresenhamLine(770, 100, 790, 100);
    bresenhamLine(790, 100, 790, 480);
    bresenhamLine(790, 480, 770, 480);
    bresenhamLine(770, 480, 770, 100);


    drawText(758, 488, "FLOOD", GLUT_BITMAP_HELVETICA_12);
}
