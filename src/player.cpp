#include "common.h"

// Player variables
int coyoteTimer = 0;
int jumpBufferTimer = 0;
bool jumpWasHeld = false;
bool wasOnGround = true;
int landSquash = 0;


// Draws a rotating arm or leg
void drawLimb(float topX, float topY, float w, float h, float angle)
{
    glPushMatrix();
    glTranslatef(topX, topY, 0);
    glRotatef(angle, 0, 0, 1);
    drawRect(-w / 2, -h, w, h);
    glPopMatrix();
}


// Draws the player character
// ID: OBJ-09
void drawPlayer()
{
    // Damage blinking effect
    if (player.invulnTimer > 0 && (player.invulnTimer / 5) % 2 == 0)
    {
        return;
    }

    float swing = sin(player.walkPhase) * 30;
    if (player.onGround == false)
    {
        swing = 25;
    }

    glPushMatrix();

    glTranslatef(player.x + player.w / 2, player.y, 0);

    // Jump and landing effects
    if (landSquash > 0)
    {
        glScalef(1.15f, 0.85f, 1);
    }
    else if (player.onGround == false)
    {
        glScalef(0.9f, 1.1f, 1);
    }

    // Face left or right
    if (player.facingRight == false)
    {
        glScalef(-1, 1, 1);
    }

    // Backpack
    glColor3f(0.95f, 0.70f, 0.15f);
    drawRect(-14, 18, 6, 14);

    // Back arm
    glColor3f(0.12f, 0.30f, 0.60f);
    drawLimb(-9, 31, 3, 12, -swing);

    // Legs
    glColor3f(0.15f, 0.18f, 0.35f);
    drawLimb(-4, 17, 6, 17, swing);
    drawLimb(4, 17, 6, 17, -swing);

    // Body
    glColor3f(0.20f, 0.45f, 0.85f);
    drawRect(-8, 16, 16, 16);

    // Front arm
    glColor3f(0.15f, 0.35f, 0.70f);
    drawLimb(9, 31, 3, 12, swing);

    // Head and eye
    glColor3f(0.97f, 0.80f, 0.65f);
    filledMidpointCircle(1, 38, 7);

    glColor3f(0.0f, 0.0f, 0.0f);
    drawRect(4, 38, 2, 2);

    // Red cap
    glColor3f(0.85f, 0.15f, 0.20f);
    drawRect(-6, 41, 13, 5);
    drawRect(6, 41, 6, 2);

    glPopMatrix();
}


// Handles player movement and physics
// ID: ANI-06
void updatePlayer()
{
    // Coyote time
    if (player.onGround)
    {
        coyoteTimer = 6;
    }
    else if (coyoteTimer > 0)
    {
        coyoteTimer--;
    }

    // Landing effect
    if (player.onGround && wasOnGround == false)
    {
        landSquash = 8;
    }
    wasOnGround = player.onGround;
    if (landSquash > 0)
    {
        landSquash--;
    }

    // Horizontal movement
    player.vx = 0;
    if (keys['a'] || specialKeys[GLUT_KEY_LEFT])
    {
        player.vx = -MOVE_SPEED * speedMult;
        player.facingRight = false;
    }
    if (keys['d'] || specialKeys[GLUT_KEY_RIGHT])
    {
        player.vx = MOVE_SPEED * speedMult;
        player.facingRight = true;
    }

    // Jump input and buffer
    bool jumpKey = keys['w'] || keys[' '] || specialKeys[GLUT_KEY_UP];
    if (jumpKey && jumpWasHeld == false)
    {
        jumpBufferTimer = 6;
    }
    else if (jumpBufferTimer > 0)
    {
        jumpBufferTimer--;
    }
    jumpWasHeld = jumpKey;

    // Jump execution
    if (jumpBufferTimer > 0 && coyoteTimer > 0)
    {
        player.vy = JUMP_SPEED * jumpMult;
        jumpBufferTimer = 0;
        coyoteTimer = 0;
    }

    // Variable jump height
    if (jumpKey == false && player.vy > 4)
    {
        player.vy = 4;
    }

    // Gravity and falling speed
    player.vy = player.vy + GRAVITY;
    if (player.vy < MAX_FALL_SPEED)
    {
        player.vy = MAX_FALL_SPEED;
    }

    // Update position
    player.x = player.x + player.vx;
    player.y = player.y + player.vy;

    // World boundaries
    if (player.x < 0)
    {
        player.x = 0;
    }
    if (player.x > WORLD_W - player.w)
    {
        player.x = WORLD_W - player.w;
    }

    // Reset ground state for collision detection
    player.onGround = false;
    player.standingOn = -1;

    // Walking animation
    if (player.vx != 0)
    {
        player.walkPhase = player.walkPhase + 0.25f;
    }
    else
    {
        player.walkPhase = 0;
    }
}


// Updates the damage protection timer
// ID: ANI-21
void updatePlayerDamage()
{
    if (player.invulnTimer > 0)
    {
        player.invulnTimer--;
    }
}
