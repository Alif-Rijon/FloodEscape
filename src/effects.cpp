#include "common.h"


// Particle system
#define MAX_PARTICLES 200

struct Particle
{
    float x, y;
    float vx, vy;
    int life;
    int maxLife;
    int type;
    float angle;
};

Particle particles[MAX_PARTICLES];
int particleCount = 0;


// Score popups
#define MAX_POPUPS 20

struct Popup
{
    float x, y;
    int life;
    char text[16];
};

Popup popups[MAX_POPUPS];
int popupCount = 0;


// Screen shake, fade and flash
int shakeTimer = 0;
float shakeSize = 0;
float shakeX = 0, shakeY = 0;
float fadeAlpha = 0;
float flashAlpha = 0;


// Lightning
int lightningTimer = 200;
int boltLife = 0;
float boltX[12], boltY[12];
int boltPoints = 0;
float skyFlash = 0;


// Previous frame values
int lastScore = 0;
int lastLives = START_LIVES;
int lastSupplies = 0;
bool lastOnGround = true;
int lastState = STATE_MENU;


// Generates a random number between a and b
float randomBetween(float a, float b)
{
    return a + (b - a) * (rand() % 1000) / 1000.0f;
}


// Spawns particles
// ID: EFX-01
void spawnParticles(float x, float y, int type, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (particleCount >= MAX_PARTICLES)
        {
            return;
        }

        Particle p;
        p.x = x;
        p.y = y;
        p.type = type;
        p.angle = 0;

        if (type == PART_SPARKLE)       { p.vx = randomBetween(-2, 2);     p.vy = randomBetween(1, 4); p.life = 30; }
        else if (type == PART_DUST)     { p.vx = randomBetween(-1.5, 1.5); p.vy = randomBetween(0, 1); p.life = 20; }
        else if (type == PART_SPLASH)   { p.vx = randomBetween(-2, 2);     p.vy = randomBetween(2, 5); p.life = 35; }
        else                            { p.vx = randomBetween(-3, 3);     p.vy = randomBetween(2, 6); p.life = 60; }

        p.maxLife = p.life;
        particles[particleCount] = p;
        particleCount++;
    }
}


// Adds floating score text
// ID: EFX-02
void addScorePopup(float x, float y, const char* text)
{
    if (popupCount >= MAX_POPUPS)
    {
        return;
    }

    popups[popupCount].x = x;
    popups[popupCount].y = y;
    popups[popupCount].life = 50;

    int i = 0;
    while (text[i] != '\0' && i < 15)
    {
        popups[popupCount].text[i] = text[i];
        i++;
    }
    popups[popupCount].text[i] = '\0';

    popupCount++;
}


// Controls screen shake
// ID: EFX-03
void triggerShake(int frames, float magnitude)
{
    shakeTimer = frames;
    shakeSize = magnitude;
}


// Starts screen fade
// ID: EFX-04
void startFade()
{
    fadeAlpha = 1.0f;
}


// Applies screen shake
// ID: EFX-05
void applyScreenShake()
{
    glTranslatef(shakeX, shakeY, 0);
}


// Draws particles
// ID: OBJ-27
void drawParticles()
{
    for (int i = 0; i < particleCount; i++)
    {
        Particle p = particles[i];
        float alpha = (float)p.life / p.maxLife;

        if (p.type == PART_SPARKLE)
        {
            glColor4f(1.0f, 0.85f, 0.25f, alpha);
            ddaLine(p.x - 4, p.y, p.x + 4, p.y);
            ddaLine(p.x, p.y - 4, p.x, p.y + 4);
        }
        else if (p.type == PART_DUST)
        {
            glColor4f(0.75f, 0.75f, 0.75f, alpha);
            midpointCircle((int)p.x, (int)p.y, 3);
        }
        else if (p.type == PART_SPLASH)
        {
            glColor4f(0.45f, 0.70f, 1.0f, alpha);
            filledMidpointCircle((int)p.x, (int)p.y, 2);
        }
        else
        {
            if (i % 3 == 0) glColor4f(1.0f, 0.3f, 0.3f, alpha);
            if (i % 3 == 1) glColor4f(0.3f, 1.0f, 0.4f, alpha);
            if (i % 3 == 2) glColor4f(0.3f, 0.6f, 1.0f, alpha);

            glPushMatrix();
            glTranslatef(p.x, p.y, 0);
            glRotatef(p.angle, 0, 0, 1);
            drawRect(-3, -2, 6, 4);
            glPopMatrix();
        }
    }
}


// Draws score popups
// ID: OBJ-28
void drawScorePopups()
{
    for (int i = 0; i < popupCount; i++)
    {
        float alpha = popups[i].life / 50.0f;
        glColor4f(1.0f, 0.85f, 0.2f, alpha);
        drawText(popups[i].x, popups[i].y, popups[i].text, GLUT_BITMAP_HELVETICA_18);
    }
}


// Draws lightning
// ID: OBJ-29
void drawLightning()
{
    if (skyFlash > 0)
    {
        glColor4f(1.0f, 1.0f, 1.0f, skyFlash);
        drawRect(0, 0, WIN_W, WIN_H);
    }

    if (boltLife > 0)
    {
        glPointSize(5);
        glColor4f(0.7f, 0.8f, 1.0f, 0.35f);
        for (int i = 0; i < boltPoints - 1; i++)
        {
            ddaLine(boltX[i], boltY[i], boltX[i + 1], boltY[i + 1]);
        }

        glPointSize(2);
        glColor3f(1.0f, 1.0f, 1.0f);
        for (int i = 0; i < boltPoints - 1; i++)
        {
            ddaLine(boltX[i], boltY[i], boltX[i + 1], boltY[i + 1]);
        }
        glPointSize(1);
    }
}


// Draws the mini-map
// ID: OBJ-30
void drawMiniMap()
{
    float s = 1.0f / 16;

    glColor4f(0.05f, 0.08f, 0.18f, 0.8f);
    drawRect(10, 10, 200, 62);

    float waterH = water.level * s;
    if (waterH > 62) waterH = 62;
    if (waterH > 0)
    {
        glColor4f(0.2f, 0.5f, 0.9f, 0.6f);
        drawRect(10, 10, 200, waterH);
    }

    for (int i = 0; i < platformCount; i++)
    {
        if (platforms[i].moving) glColor3f(1.0f, 0.65f, 0.2f);
        else glColor3f(0.85f, 0.88f, 0.95f);
        drawRect(10 + platforms[i].x * s, 10 + platforms[i].y * s - 1, platforms[i].w * s, 2);
    }

    glColor3f(1.0f, 0.82f, 0.3f);
    for (int i = 0; i < collectibleCount; i++)
    {
        if (collectibles[i].taken == false)
        {
            drawRect(10 + collectibles[i].x * s, 10 + collectibles[i].y * s, 3, 3);
        }
    }

    glColor3f(0.3f, 0.95f, 0.5f);
    drawRect(10 + goalZone.x * s, 10 + goalZone.y * s, goalZone.w * s, goalZone.h * s);

    int cx1 = 10 + (int)(camX * s);
    int cy1 = 10 + (int)(camY * s);
    int cx2 = cx1 + (int)(WIN_W * s);
    int cy2 = cy1 + (int)(WIN_H * s);

    glColor3f(1.0f, 1.0f, 1.0f);
    bresenhamLine(cx1, cy1, cx2, cy1);
    bresenhamLine(cx2, cy1, cx2, cy2);
    bresenhamLine(cx2, cy2, cx1, cy2);
    bresenhamLine(cx1, cy2, cx1, cy1);

    glColor3f(1.0f, 0.25f, 0.25f);
    filledMidpointCircle(10 + (int)((player.x + 14) * s), 10 + (int)((player.y + 22) * s), 2);

    glColor3f(0.4f, 0.7f, 1.0f);
    bresenhamLine(10, 10, 210, 10);
    bresenhamLine(210, 10, 210, 72);
    bresenhamLine(210, 72, 10, 72);
    bresenhamLine(10, 72, 10, 10);
    drawText(12, 76, "MAP", GLUT_BITMAP_HELVETICA_10);
}


// Draws fade and damage flash
// ID: OBJ-31
void drawFade()
{
    if (fadeAlpha > 0)
    {
        glColor4f(0.0f, 0.0f, 0.0f, fadeAlpha);
        drawRect(0, 0, WIN_W, WIN_H);
    }
    if (flashAlpha > 0)
    {
        glColor4f(1.0f, 0.0f, 0.0f, flashAlpha);
        drawRect(0, 0, WIN_W, WIN_H);
    }
}


// Updates particle movement
// ID: ANI-22
void updateParticles()
{
    for (int i = 0; i < particleCount; i++)
    {
        particles[i].x = particles[i].x + particles[i].vx;
        particles[i].y = particles[i].y + particles[i].vy;
        if (particles[i].type != PART_SPARKLE)
        {
            particles[i].vy = particles[i].vy - 0.15f;
        }
        particles[i].angle = particles[i].angle + 8;
        particles[i].life--;

        if (particles[i].life <= 0)
        {
            particles[i] = particles[particleCount - 1];
            particleCount--;
            i--;
        }
    }
}


// Updates score popups
// ID: ANI-23
void updateScorePopups()
{
    for (int i = 0; i < popupCount; i++)
    {
        popups[i].y = popups[i].y + 1;
        popups[i].life--;

        if (popups[i].life <= 0)
        {
            popups[i] = popups[popupCount - 1];
            popupCount--;
            i--;
        }
    }
}


// Updates lightning
// ID: ANI-24
void updateLightning()
{
    if (boltLife > 0) boltLife--;
    if (skyFlash > 0) skyFlash = skyFlash - 0.02f;

    lightningTimer--;
    if (lightningTimer > 0)
    {
        return;
    }

    float x = randomBetween(100, 700);
    float y = WIN_H;
    boltPoints = 0;
    while (y > 250 && boltPoints < 12)
    {
        boltX[boltPoints] = x;
        boltY[boltPoints] = y;
        boltPoints++;
        x = x + randomBetween(-25, 25);
        y = y - randomBetween(20, 40);
    }

    boltLife = 12;
    skyFlash = 0.35f;

    lightningTimer = 450 - 120 * (currentLevel - 1) + rand() % 200;
}


// Updates fade and flash
// ID: ANI-25
void updateFade()
{
    if (fadeAlpha > 0) fadeAlpha = fadeAlpha - 0.04f;
    if (fadeAlpha < 0) fadeAlpha = 0;
    if (flashAlpha > 0) flashAlpha = flashAlpha - 0.03f;
    if (flashAlpha < 0) flashAlpha = 0;
}


// Updates screen shake
// ID: ANI-26
void updateScreenShake()
{
    if (shakeTimer > 0)
    {
        shakeX = randomBetween(-shakeSize, shakeSize);
        shakeY = randomBetween(-shakeSize, shakeSize);
        shakeTimer--;
    }
    else
    {
        shakeX = 0;
        shakeY = 0;
    }
}


// Detects game events and triggers effects
// ID: ANI-27
void detectGameEvents()
{
    if (player.supplies > lastSupplies)
    {
        spawnParticles(player.x + 14, player.y + 30, PART_SPARKLE, 12);
    }

    if (player.score > lastScore)
    {
        char text[16];
        sprintf(text, "+%d", player.score - lastScore);
        addScorePopup(player.x, player.y + 55, text);
    }

    if (player.lives < lastLives)
    {
        flashAlpha = 0.5f;
        triggerShake(15, 6);
    }

    if (player.onGround && lastOnGround == false)
    {
        spawnParticles(player.x + 14, player.y, PART_DUST, 6);
    }

    if (gameState != lastState)
    {
        if (gameState == STATE_LEVEL_COMPLETE)
        {
            spawnParticles(player.x + 14, player.y + 40, PART_CONFETTI, 40);
        }
        if (gameState == STATE_GAME_OVER)
        {
            spawnParticles(player.x + 14, water.level, PART_SPLASH, 25);
        }
    }

    lastScore = player.score;
    lastLives = player.lives;
    lastSupplies = player.supplies;
    lastOnGround = player.onGround;
    lastState = gameState;
}
