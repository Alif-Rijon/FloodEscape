/*
 * powerups.cpp  --  Owner: Faisal Ahmed Sany
 * Shield / speed / high-jump power-ups and the combo score.
 * Write your code inside each function. Do not rename functions or change common.h.
 * Steps and positions: Group Work Guide, Section 8 Step 5.
 */
#include "common.h"

// Power-up variables (their names are in common.h, they are created here)
PowerUp powerups[MAX_POWERUPS];
int   powerUpCount = 0;
float speedMult = 1.0f, jumpMult = 1.0f;
int   shieldTimer = 0, speedTimer = 0, jumpTimer = 0;
int   comboCount = 0, comboTimer = 0;

static void drawTimerBox(int slot, float r, float g, float b,
                         const char* label, int timeLeft, int maxTime)
{
    float x = 10 + slot * 50;
    float y = 480;


    glColor3f(0.05f, 0.08f, 0.15f);
    drawRect(x, y, 44, 40);

    glColor3f(r, g, b);
    drawText(x + 6, y + 24, label, GLUT_BITMAP_HELVETICA_12);
    drawRect(x + 4, y + 6, 36 * ((float)timeLeft / maxTime), 8);


    glColor3f(1.0f, 1.0f, 1.0f);
    bresenhamLine((int)x, (int)y, (int)x + 44, (int)y);
    bresenhamLine((int)x + 44, (int)y, (int)x + 44, (int)y + 40);
    bresenhamLine((int)x + 44, (int)y + 40, (int)x, (int)y + 40);
    bresenhamLine((int)x, (int)y + 40, (int)x, (int)y);
}

// ID: PU-01
// Place one power-up on every 3rd non-moving platform.
void initPowerUps(int level)
{
    powerUpCount = 0;


    shieldTimer = 0;
    speedTimer = 0;
    jumpTimer = 0;
    speedMult = 1.0f;
    jumpMult = 1.0f;
    comboCount = 0;
    comboTimer = 0;

    int type = PU_SHIELD;

    for (int i = 2; i < platformCount; i += 3)
    {
        if (platforms[i].moving)
        {
            continue;
        }
        if (powerUpCount >= MAX_POWERUPS)
        {
            break;
        }

        powerups[powerUpCount].x = platforms[i].x + platforms[i].w / 2;
        powerups[powerUpCount].y = platforms[i].y + 30;
        powerups[powerUpCount].type = type;
        powerups[powerUpCount].taken = false;
        powerups[powerUpCount].phase = 0;
        powerUpCount++;


        type = (type + 1) % 3;
    }
}

// ID: PU-02
// Returns basePoints x combo (x1..x3). Until the combo is written it returns basePoints.
int registerPickup(int basePoints)
{
    if (comboTimer > 0)
    {

        if (comboCount < 3)
        {
            comboCount++;
        }
    }
    else
    {
        comboCount = 1;
    }

    comboTimer = 240;

    return basePoints * comboCount;
}

// ID: OBJ-32
// Floating glowing orbs with an icon (world space).
void drawPowerUps()
{
    for (int i = 0; i < powerUpCount; i++)
    {
        PowerUp &p = powerups[i];

        if (p.taken)
        {
            continue;
        }

        int x = (int)p.x;
        int y = (int)(p.y + 4 * sin(p.phase));

        float r, g, b;
        if (p.type == PU_SHIELD)
        {
            r = 0.2f; g = 0.6f; b = 1.0f;
        }
        else if (p.type == PU_SPEED)
        {
            r = 1.0f; g = 0.6f; b = 0.1f;
        }
        else
        {
            r = 0.2f; g = 0.9f; b = 0.4f;
        }

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(r, g, b, 0.5f);
        midpointCircle(x, y, 18);
        midpointCircle(x, y, 17);
        glDisable(GL_BLEND);


        glColor3f(r, g, b);
        filledMidpointCircle(x, y, 13);

        glColor3f(1.0f, 1.0f, 1.0f);
        if (p.type == PU_SHIELD)
        {

            midpointCircle(x, y, 6);
        }
        else if (p.type == PU_SPEED)
        {

            ddaLine(x - 6, y, x + 6, y);
            ddaLine(x + 6, y, x + 1, y + 5);
            ddaLine(x + 6, y, x + 1, y - 5);
        }
        else
        {

            ddaLine(x, y - 6, x, y + 6);
            ddaLine(x, y + 6, x - 5, y + 1);
            ddaLine(x, y + 6, x + 5, y + 1);
        }
    }
}

// ID: OBJ-33
// Pulsing translucent circle around the player while shieldTimer > 0 (world space).
void drawShieldBubble()
{
    if (shieldTimer <= 0)
    {
        return;
    }

    int cx = (int)(player.x + player.w / 2);
    int cy = (int)(player.y + player.h / 2);


    int r = 32 + (int)(3 * sin(frameCounter * 0.2f));

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


    glColor4f(0.3f, 0.7f, 1.0f, 0.2f);
    for (int dy = -r; dy <= r; dy++)
    {
        float halfW = sqrt((float)(r * r - dy * dy));
        drawRect(cx - halfW, cy + dy, 2 * halfW, 1);
    }


    glColor4f(0.6f, 0.9f, 1.0f, 0.9f);
    midpointCircle(cx, cy, r);

    glDisable(GL_BLEND);
}

// ID: OBJ-34
// Timer bars at (10, 480) for each active power-up (screen space).
void drawPowerUpBar()
{
    int slot = 0;

    if (shieldTimer > 0)
    {
        drawTimerBox(slot, 0.2f, 0.6f, 1.0f, "SHD", shieldTimer, 480);
        slot++;
    }
    if (speedTimer > 0)
    {
        drawTimerBox(slot, 1.0f, 0.6f, 0.1f, "SPD", speedTimer, 360);
        slot++;
    }
    if (jumpTimer > 0)
    {
        drawTimerBox(slot, 0.2f, 0.9f, 0.4f, "JMP", jumpTimer, 360);
        slot++;
    }
}

// ID: OBJ-35
// "COMBO x2" with a shrinking bar at (330, 520) (screen space).
void drawComboMeter()
{
    if (comboTimer <= 0)
    {
        return;
    }

    char text[30];


    glColor3f(0.1f, 0.05f, 0.2f);
    drawRect(330, 520, 140, 40);


    glColor3f(1.0f, 0.4f, 0.8f);
    bresenhamLine(330, 520, 470, 520);
    bresenhamLine(470, 520, 470, 560);
    bresenhamLine(470, 560, 330, 560);
    bresenhamLine(330, 560, 330, 520);


    glColor3f(1.0f, 0.9f, 0.3f);
    sprintf(text, "COMBO x%d", comboCount);
    drawText(345, 540, text, GLUT_BITMAP_HELVETICA_18);


    glColor3f(1.0f, 0.4f, 0.8f);
    drawRect(340, 526, 120 * (comboTimer / 240.0f), 6);
}

// ID: ANI-28
// Bob animation, pick-up check, count timers down.
void updatePowerUps()
{

    for (int i = 0; i < powerUpCount; i++)
    {
        PowerUp &p = powerups[i];

        if (p.taken)
        {
            continue;
        }

        p.phase += 0.1f;


        if (rectsOverlap(player.x, player.y, player.w, player.h,
                         p.x - 12, p.y - 12, 24, 24))
        {
            p.taken = true;

            if (p.type == PU_SHIELD)
            {
                shieldTimer = 480;
            }
            else if (p.type == PU_SPEED)
            {
                speedTimer = 360;
                speedMult = 1.5f;
            }
            else if (p.type == PU_JUMP)
            {
                jumpTimer = 360;
                jumpMult = 1.35f;
            }
        }
    }


    if (shieldTimer > 0)
    {
        shieldTimer--;
    }

    if (speedTimer > 0)
    {
        speedTimer--;
        if (speedTimer == 0)
        {
            speedMult = 1.0f;
        }
    }

    if (jumpTimer > 0)
    {
        jumpTimer--;
        if (jumpTimer == 0)
        {
            jumpMult = 1.0f;
        }
    }
}

// ID: ANI-29
// Count comboTimer down; comboCount = 0 at zero.
void updateCombo()
{
    if (comboTimer > 0)
    {
        comboTimer--;

        if (comboTimer == 0)
        {
            comboCount = 0;
        }
    }
}
