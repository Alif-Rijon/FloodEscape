// objects.cpp -- Owner: Jannatun Nayma Mim
// Flood Escape: Last Rooftop
// Gameplay objects: supplies, buoys, debris, power lines, helicopter, rescue pad

#include "common.h"

const float PI_VALUE = 3.1415926f;

// ---------------- small helpers ----------------

// soft glow: bright in the center, fades to nothing at the edge
static void glowCircle(float cx, float cy, float r, float red, float green, float blue, float alpha)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBegin(GL_TRIANGLE_FAN);
    glColor4f(red, green, blue, alpha);
    glVertex2f(cx, cy);
    glColor4f(red, green, blue, 0.0f);
    for (int i = 0; i <= 360; i += 15)
    {
        float angle = i * PI_VALUE / 180.0f;
        glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
    }
    glEnd();

    glDisable(GL_BLEND);
}

// dashed rectangle border made from short bresenham lines
static void dashedBox(int x1, int y1, int x2, int y2, int dash)
{
    for (int x = x1; x < x2; x += dash * 2)
    {
        int e = x + dash;
        if (e > x2)
        {
            e = x2;
        }
        bresenhamLine(x, y1, e, y1);
        bresenhamLine(x, y2, e, y2);
    }
    for (int y = y1; y < y2; y += dash * 2)
    {
        int e = y + dash;
        if (e > y2)
        {
            e = y2;
        }
        bresenhamLine(x1, y, x1, e);
        bresenhamLine(x2, y, x2, e);
    }
}

// ---------------- supplies ----------------

void drawSupplies()
{
    // ID: OBJ-13
    for (int i = 0; i < collectibleCount; i++)
    {
        if (collectibles[i].type != COLL_SUPPLY || collectibles[i].taken)
        {
            continue;
        }

        float bob = 4.0f * sin(collectibles[i].phase);
        float pulse = 1.0f + 0.15f * sin(collectibles[i].phase * 2.0f);

        glPushMatrix();
        glTranslatef(collectibles[i].x + 12, collectibles[i].y + 12 + bob, 0);

        // glow that pulses (scaling)
        glPushMatrix();
        glScalef(pulse, pulse, 1.0f);
        glowCircle(0, 0, 26, 1.0f, 0.85f, 0.30f, 0.55f);
        glPopMatrix();

        // crate body 24 x 24
        glColor3f(0.72f, 0.50f, 0.25f);
        drawRect(-12, -12, 24, 24);

        glPointSize(2.0f);

        // dark border
        glColor3f(0.40f, 0.25f, 0.10f);
        bresenhamLine(-12, -12, 12, -12);
        bresenhamLine(12, -12, 12, 12);
        bresenhamLine(12, 12, -12, 12);
        bresenhamLine(-12, 12, -12, -12);

        // cross lines
        ddaLine(-11, -11, 11, 11);
        ddaLine(-11, 11, 11, -11);

        glPointSize(1.0f);

        // red cross on a white circle
        glColor3f(1.0f, 1.0f, 1.0f);
        filledMidpointCircle(0, 0, 6);
        glColor3f(0.85f, 0.10f, 0.10f);
        drawRect(-1.5f, -4, 3, 8);
        drawRect(-4, -1.5f, 8, 3);

        glPopMatrix();
    }
}

// ---------------- life buoys ----------------

void drawBuoys()
{
    // ID: OBJ-14
    for (int i = 0; i < collectibleCount; i++)
    {
        if (collectibles[i].type != COLL_BUOY || collectibles[i].taken)
        {
            continue;
        }

        float bob = 4.0f * sin(collectibles[i].phase);

        glPushMatrix();
        glTranslatef(collectibles[i].x + 12, collectibles[i].y + 13 + bob, 0);
        // slow spin
        glRotatef(collectibles[i].phase * 10.0f, 0, 0, 1);

        // red ring (many midpoint circles next to each other, radius 7 to 13)
        glPointSize(2.0f);
        glColor3f(0.90f, 0.15f, 0.15f);
        for (int r = 7; r <= 13; r++)
        {
            midpointCircle(0, 0, r);
        }

        // four white stripes on the ring
        glColor3f(1.0f, 1.0f, 1.0f);
        for (int k = 0; k < 4; k++)
        {
            glPushMatrix();
            glRotatef(k * 90.0f, 0, 0, 1);
            drawRect(7, -2.5f, 5.5f, 5);
            glPopMatrix();
        }

        // dark red edges
        glColor3f(0.50f, 0.05f, 0.05f);
        midpointCircle(0, 0, 13);
        midpointCircle(0, 0, 6);
        glPointSize(1.0f);

        glPopMatrix();
    }
}

void updateCollectibles()
{
    // ID: ANI-14
    for (int i = 0; i < collectibleCount; i++)
    {
        collectibles[i].phase += 0.1f;
    }
}

// ---------------- floating debris ----------------

void drawDebris()
{
    // ID: OBJ-15
    for (int i = 0; i < obstacleCount; i++)
    {
        if (obstacles[i].type != OBST_DEBRIS)
        {
            continue;
        }

        float bob = 2.0f * sin(obstacles[i].phase);
        float tilt = 8.0f * sin(obstacles[i].phase * 0.7f);

        glPushMatrix();
        glTranslatef(obstacles[i].x + 15, obstacles[i].y + 10 + bob, 0);
        glRotatef(tilt, 0, 0, 1);

        if (i % 2 == 0)
        {
            // barrel
            glColor3f(0.45f, 0.30f, 0.15f);
            drawRect(-15, -10, 30, 20);
            glColor3f(0.20f, 0.12f, 0.05f);
            drawRect(-9, -10, 3, 20);
            drawRect(6, -10, 3, 20);

            glPointSize(2.0f);
            bresenhamLine(-15, -10, 15, -10);
            bresenhamLine(15, -10, 15, 10);
            bresenhamLine(15, 10, -15, 10);
            bresenhamLine(-15, 10, -15, -10);
            glPointSize(1.0f);
        }
        else
        {
            // plank with three nails
            glColor3f(0.60f, 0.42f, 0.22f);
            drawRect(-15, -5, 30, 10);
            glColor3f(0.25f, 0.15f, 0.07f);
            filledMidpointCircle(-9, 0, 1);
            filledMidpointCircle(0, 0, 1);
            filledMidpointCircle(9, 0, 1);

            glPointSize(2.0f);
            bresenhamLine(-15, -5, 15, -5);
            bresenhamLine(-15, 5, 15, 5);
            glPointSize(1.0f);
        }

        glPopMatrix();
    }
}

void updateDebris()
{
    // ID: ANI-11
    for (int i = 0; i < obstacleCount; i++)
    {
        if (obstacles[i].type != OBST_DEBRIS)
        {
            continue;
        }

        obstacles[i].x += obstacles[i].vx;
        obstacles[i].phase += 0.05f;

        // change direction every 180 frames
        if (frameCounter % 180 == 0)
        {
            obstacles[i].vx = -obstacles[i].vx;
        }
    }
}

// ---------------- power lines ----------------

void drawPowerLines()
{
    // ID: OBJ-16
    for (int i = 0; i < obstacleCount; i++)
    {
        if (obstacles[i].type != OBST_POWERLINE)
        {
            continue;
        }

        float x = obstacles[i].x;
        float y = obstacles[i].y;
        float w = obstacles[i].w;

        // two wooden poles
        glColor3f(0.40f, 0.26f, 0.12f);
        drawRect(x - 3, y - 50, 6, 80);
        drawRect(x + w - 3, y - 50, 6, 80);

        // cross arms on top of the poles
        drawRect(x - 9, y + 22, 18, 4);
        drawRect(x + w - 9, y + 22, 18, 4);

        // small white insulators
        glColor3f(0.95f, 0.95f, 0.95f);
        filledMidpointCircle((int)(x - 6), (int)(y + 28), 2);
        filledMidpointCircle((int)(x + 6), (int)(y + 28), 2);
        filledMidpointCircle((int)(x + w - 6), (int)(y + 28), 2);
        filledMidpointCircle((int)(x + w + 6), (int)(y + 28), 2);

        // hanging cable, short dda pieces
        glPointSize(2.0f);
        glColor3f(0.10f, 0.10f, 0.10f);
        int pieces = 8;
        for (int k = 0; k < pieces; k++)
        {
            float t1 = (float)k / pieces;
            float t2 = (float)(k + 1) / pieces;
            float x1 = x + w * t1;
            float x2 = x + w * t2;
            float y1 = y + 22 - 19 * sin(PI_VALUE * t1);
            float y2 = y + 22 - 19 * sin(PI_VALUE * t2);
            ddaLine(x1, y1, x2, y2);
        }

        // spark in the middle, it flickers
        if (sin(obstacles[i].phase) > 0.7f)
        {
            float cx = x + w / 2;
            float cy = y + 3;

            glowCircle(cx, cy, 16, 1.0f, 0.90f, 0.30f, 0.6f);

            glColor3f(1.0f, 0.90f, 0.20f);
            ddaLine(cx - 8, cy, cx + 8, cy);
            ddaLine(cx, cy - 8, cx, cy + 8);
            ddaLine(cx - 5, cy - 5, cx + 5, cy + 5);
            ddaLine(cx - 5, cy + 5, cx + 5, cy - 5);

            glColor3f(1.0f, 1.0f, 1.0f);
            filledMidpointCircle((int)cx, (int)cy, 2);
        }
        glPointSize(1.0f);
    }
}

void updatePowerLines()
{
    // ID: ANI-16
    for (int i = 0; i < obstacleCount; i++)
    {
        if (obstacles[i].type == OBST_POWERLINE)
        {
            obstacles[i].phase += 0.3f;
        }
    }
}

// ---------------- rescue helicopter ----------------

void drawHelicopter()
{
    // ID: OBJ-17
    float hover = 0.0f;
    if (!heli.landed)
    {
        hover = 6.0f * sin(heli.bob);
    }
    float hy = heli.y + hover;

    // cable down to the pad (top of the goal zone)
    float padTop = goalZone.y + goalZone.h;
    float cableLen = hy - padTop;

    glPushMatrix();
    // heli.x is the middle of the helicopter, the drawing is 104 wide
    glTranslatef(heli.x - 52, hy, 0);

    if (cableLen > 4.0f)
    {
        glPointSize(2.0f);
        glColor3f(0.15f, 0.15f, 0.15f);
        ddaLine(30, 6, 30, -cableLen);
        glPointSize(1.0f);

        // yellow hook at the end of the cable
        glColor3f(0.95f, 0.80f, 0.10f);
        drawRect(26, -cableLen - 4, 8, 6);
    }

    // skids
    glPointSize(2.0f);
    glColor3f(0.15f, 0.15f, 0.15f);
    bresenhamLine(6, 2, 56, 2);
    bresenhamLine(16, 2, 18, 12);
    bresenhamLine(44, 2, 42, 12);
    glPointSize(1.0f);

    // tail boom and tail fin
    glColor3f(0.80f, 0.12f, 0.15f);
    drawRect(44, 24, 56, 7);
    glBegin(GL_TRIANGLES);
    glVertex2f(90, 30);
    glVertex2f(98, 46);
    glVertex2f(104, 30);
    glEnd();

    // body
    glColor3f(0.85f, 0.15f, 0.18f);
    filledMidpointCircle(30, 26, 20);
    glColor3f(0.65f, 0.10f, 0.12f);
    drawRect(14, 8, 34, 5);

    // window
    glColor3f(0.55f, 0.82f, 0.98f);
    filledMidpointCircle(20, 30, 7);

    // white cross
    glColor3f(1.0f, 1.0f, 1.0f);
    drawRect(36, 25, 10, 3);
    drawRect(39.5f, 21.5f, 3, 10);

    // tail rotor (grey disc)
    glColor3f(0.60f, 0.62f, 0.70f);
    filledMidpointCircle(99, 34, 6);

    // mast
    glColor3f(0.20f, 0.20f, 0.22f);
    drawRect(28, 46, 4, 6);

    // main rotor, rotates with heli.rotor
    glPushMatrix();
    glTranslatef(30, 53, 0);
    glRotatef(heli.rotor, 0, 0, 1);
    glColor3f(0.15f, 0.15f, 0.18f);
    drawRect(-48, -1.5f, 96, 3);
    glPopMatrix();

    glColor3f(0.30f, 0.30f, 0.34f);
    filledMidpointCircle(30, 53, 3);

    glPopMatrix();
}

void updateHelicopter()
{
    // ID: ANI-15
    heli.rotor += 25.0f;
    if (heli.rotor >= 360.0f)
    {
        heli.rotor -= 360.0f;
    }

    heli.bob += 0.05f;

    // after the rescue the helicopter goes down to the pad
    if (heli.landed)
    {
        float landY = goalZone.y + 6;
        if (heli.y > landY)
        {
            heli.y -= 1.5f;
            if (heli.y < landY)
            {
                heli.y = landY;
            }
        }
    }
}

// ---------------- rescue pad ----------------

void drawRescuePad()
{
    // ID: OBJ-18
    float x = goalZone.x;
    float y = goalZone.y;
    float w = goalZone.w;
    float h = goalZone.h;

    // light green zone
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.10f, 0.80f, 0.40f, 0.18f);
    drawRect(x, y, w, h);
    glDisable(GL_BLEND);

    // dashed border
    glPointSize(2.0f);
    glColor3f(0.25f, 0.90f, 0.55f);
    dashedBox((int)x, (int)y, (int)(x + w), (int)(y + h), 8);
    glPointSize(1.0f);

    // yellow and black stripes along the bottom
    int count = (int)(w / 20);
    for (int i = 0; i < count; i++)
    {
        if (i % 2 == 0)
        {
            glColor3f(0.98f, 0.80f, 0.10f);
        }
        else
        {
            glColor3f(0.12f, 0.12f, 0.14f);
        }
        drawRect(x + i * 20, y, 20, 6);
    }

    // green circle with the letter H
    int cx = (int)(x + w / 2);
    int cy = (int)(y + h / 2 + 4);

    glColor3f(0.10f, 0.65f, 0.35f);
    filledMidpointCircle(cx, cy, 26);

    glPointSize(2.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    midpointCircle(cx, cy, 26);
    midpointCircle(cx, cy, 27);
    glPointSize(1.0f);

    drawRect(cx - 10, cy - 12, 5, 24);
    drawRect(cx + 5, cy - 12, 5, 24);
    drawRect(cx - 10, cy - 2.5f, 20, 5);
}
