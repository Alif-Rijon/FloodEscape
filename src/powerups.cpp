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

// ID: PU-01
// Place one power-up on every 3rd non-moving platform.
void initPowerUps(int level)
{
}

// ID: PU-02
// Returns basePoints x combo (x1..x3). Until the combo is written it returns basePoints.
int registerPickup(int basePoints)
{
    return basePoints;
}

// ID: OBJ-32
// Floating glowing orbs with an icon (world space).
void drawPowerUps()
{
}

// ID: OBJ-33
// Pulsing translucent circle around the player while shieldTimer > 0 (world space).
void drawShieldBubble()
{
}

// ID: OBJ-34
// Timer bars at (10, 480) for each active power-up (screen space).
void drawPowerUpBar()
{
}

// ID: OBJ-35
// "COMBO x2" with a shrinking bar at (330, 520) (screen space).
void drawComboMeter()
{
}

// ID: ANI-28
// Bob animation, pick-up check, count timers down.
void updatePowerUps()
{
}

// ID: ANI-29
// Count comboTimer down; comboCount = 0 at zero.
void updateCombo()
{
}
