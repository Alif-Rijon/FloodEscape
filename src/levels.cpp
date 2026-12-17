// levels.cpp -- Owner: Jannatun Nayma Mim
// Flood Escape: Last Rooftop
// Level data, rooftops (OBJ-06), rafts (OBJ-07) and raft movement (ANI-10)

#include "common.h"

// ---------------- small helpers to fill the arrays ----------------

static void addPlatform(float x, float y, float w)
{
    if (platformCount >= MAX_PLATFORMS)
    {
        return;
    }
    platforms[platformCount].x = x;
    platforms[platformCount].y = y;
    platforms[platformCount].w = w;
    platforms[platformCount].moving = false;
    platforms[platformCount].minX = x;
    platforms[platformCount].maxX = x;
    platforms[platformCount].speed = 0.0f;
    platforms[platformCount].dir = 1;
    platformCount++;
}

static void addRaft(float x, float y, float w, float minX, float maxX, float speed)
{
    if (platformCount >= MAX_PLATFORMS)
    {
        return;
    }
    platforms[platformCount].x = x;
    platforms[platformCount].y = y;
    platforms[platformCount].w = w;
    platforms[platformCount].moving = true;
    platforms[platformCount].minX = minX;
    platforms[platformCount].maxX = maxX;
    platforms[platformCount].speed = speed;
    platforms[platformCount].dir = 1;
    platformCount++;
}

static void addCollectible(float x, float y, int type)
{
    if (collectibleCount >= MAX_COLLECTIBLES)
    {
        return;
    }
    collectibles[collectibleCount].x = x;
    collectibles[collectibleCount].y = y;
    collectibles[collectibleCount].type = type;
    collectibles[collectibleCount].taken = false;
    collectibles[collectibleCount].phase = collectibleCount * 0.7f;
    collectibleCount++;
}

static void addDebris(float x, float y)
{
    if (obstacleCount >= MAX_OBSTACLES)
    {
        return;
    }
    obstacles[obstacleCount].x = x;
    obstacles[obstacleCount].y = y;
    obstacles[obstacleCount].w = 30.0f;
    obstacles[obstacleCount].h = 20.0f;
    obstacles[obstacleCount].type = OBST_DEBRIS;
    obstacles[obstacleCount].vx = 1.0f;
    obstacles[obstacleCount].phase = obstacleCount * 1.3f;
    obstacleCount++;
}

static void addPowerLine(float x, float y, float w)
{
    if (obstacleCount >= MAX_OBSTACLES)
    {
        return;
    }
    obstacles[obstacleCount].x = x;
    obstacles[obstacleCount].y = y;
    obstacles[obstacleCount].w = w;
    obstacles[obstacleCount].h = 6.0f;
    obstacles[obstacleCount].type = OBST_POWERLINE;
    obstacles[obstacleCount].vx = 0.0f;
    obstacles[obstacleCount].phase = obstacleCount * 1.3f;
    obstacleCount++;
}

// ---------------- loadLevel ----------------

void loadLevel(int level)
{
    platformCount = 0;
    collectibleCount = 0;
    obstacleCount = 0;

    // the rescue area and the helicopter are the same in every level
    goalZone.x = 2920;
    goalZone.y = 600;
    goalZone.w = 200;
    goalZone.h = 80;

    heli.x = 3020;
    heli.y = 780;
    heli.rotor = 0;
    heli.bob = 0;
    heli.landed = false;

    if (level == 1)
    {
        water.speed = 0.15f;
        suppliesRequired = 3;

        // platform table (Table 1 of the report)
        addPlatform(0, 200, 300);        // P1
        addPlatform(380, 250, 200);      // P2
        addPlatform(660, 310, 180);      // P3
        addPlatform(920, 270, 220);      // P4
        addRaft(1220, 340, 120, 1220, 1400, 1.0f);   // P5
        addPlatform(1500, 400, 200);     // P6
        addPlatform(1780, 360, 180);     // P7
        addPlatform(2040, 430, 220);     // P8
        addRaft(2340, 500, 120, 2340, 2480, 1.0f);   // P9
        addPlatform(2600, 550, 200);     // P10
        addPlatform(2900, 600, 240);     // P11

        // 5 supplies
        addCollectible(440, 250, COLL_SUPPLY);
        addCollectible(980, 270, COLL_SUPPLY);
        addCollectible(1560, 400, COLL_SUPPLY);
        addCollectible(2100, 430, COLL_SUPPLY);
        addCollectible(2660, 550, COLL_SUPPLY);

        // life buoys
        addCollectible(720, 310, COLL_BUOY);
        addCollectible(1840, 360, COLL_BUOY);

        // hazards
        addDebris(920, 270);
        addDebris(2040, 430);
        addPowerLine(1140, 330, 80);
    }
    else if (level == 2)
    {
        water.speed = 0.22f;
        suppliesRequired = 5;

        // 14 platforms, 3 of them are rafts
        addPlatform(0, 200, 200);        // 1
        addPlatform(280, 240, 140);      // 2
        addPlatform(500, 280, 140);      // 3
        addPlatform(720, 250, 140);      // 4
        addRaft(940, 320, 100, 940, 1020, 1.1f);     // 5
        addPlatform(1190, 370, 140);     // 6
        addPlatform(1410, 330, 140);     // 7
        addPlatform(1630, 390, 130);     // 8
        addRaft(1840, 450, 100, 1840, 1920, 1.2f);   // 9
        addPlatform(2090, 490, 140);     // 10
        addPlatform(2310, 530, 130);     // 11
        addPlatform(2520, 560, 110);     // 12
        addRaft(2710, 580, 80, 2710, 2780, 1.2f);    // 13
        addPlatform(2900, 600, 240);     // 14

        // 7 supplies
        addCollectible(340, 240, COLL_SUPPLY);
        addCollectible(780, 250, COLL_SUPPLY);
        addCollectible(1250, 370, COLL_SUPPLY);
        addCollectible(1680, 390, COLL_SUPPLY);
        addCollectible(2150, 490, COLL_SUPPLY);
        addCollectible(2370, 530, COLL_SUPPLY);
        addCollectible(2560, 560, COLL_SUPPLY);

        // life buoys
        addCollectible(560, 280, COLL_BUOY);
        addCollectible(1470, 330, COLL_BUOY);

        // hazards
        addDebris(300, 240);
        addDebris(1410, 330);
        addDebris(2090, 490);
        addPowerLine(1550, 370, 80);
        addPowerLine(2440, 550, 80);
    }
    else
    {
        water.speed = 0.30f;
        suppliesRequired = 7;

        // 17 platforms, 4 of them are rafts
        addPlatform(0, 200, 160);        // 1
        addPlatform(220, 240, 100);      // 2
        addPlatform(380, 280, 100);      // 3
        addPlatform(540, 250, 100);      // 4
        addRaft(700, 310, 90, 700, 760, 1.2f);       // 5
        addPlatform(910, 360, 100);      // 6
        addPlatform(1070, 320, 100);     // 7
        addPlatform(1230, 380, 100);     // 8
        addRaft(1390, 430, 90, 1390, 1450, 1.3f);    // 9
        addPlatform(1600, 470, 100);     // 10
        addPlatform(1760, 430, 100);     // 11
        addPlatform(1920, 490, 100);     // 12
        addRaft(2080, 540, 90, 2080, 2140, 1.4f);    // 13
        addPlatform(2290, 500, 100);     // 14
        addPlatform(2450, 540, 100);     // 15
        addRaft(2640, 570, 80, 2640, 2740, 1.4f);    // 16
        addPlatform(2900, 600, 240);     // 17

        // 9 supplies
        addCollectible(260, 240, COLL_SUPPLY);
        addCollectible(420, 280, COLL_SUPPLY);
        addCollectible(570, 250, COLL_SUPPLY);
        addCollectible(940, 360, COLL_SUPPLY);
        addCollectible(1260, 380, COLL_SUPPLY);
        addCollectible(1630, 470, COLL_SUPPLY);
        addCollectible(1950, 490, COLL_SUPPLY);
        addCollectible(2320, 500, COLL_SUPPLY);
        addCollectible(2480, 540, COLL_SUPPLY);

        // life buoys
        addCollectible(1100, 320, COLL_BUOY);
        addCollectible(1790, 430, COLL_BUOY);

        // hazards
        addDebris(220, 240);
        addDebris(910, 360);
        addDebris(1600, 470);
        addDebris(2290, 500);
        addPowerLine(640, 300, 60);
        addPowerLine(1330, 410, 60);
        addPowerLine(2020, 530, 60);
    }
}

// ---------------- rooftops ----------------

void drawPlatforms()
{
    // ID: OBJ-06
    for (int i = 0; i < platformCount; i++)
    {
        if (platforms[i].moving)
        {
            continue;
        }

        float x = platforms[i].x;
        float y = platforms[i].y;
        float w = platforms[i].w;

        // roof slab
        glColor3f(0.80f, 0.83f, 0.90f);
        drawRect(x, y - 8, w, 8);

        // darker strip under the slab
        glColor3f(0.45f, 0.48f, 0.58f);
        drawRect(x, y - 11, w, 3);

        // parapet blocks on both corners
        glColor3f(0.93f, 0.95f, 0.99f);
        drawRect(x, y, 6, 6);
        drawRect(x + w - 6, y, 6, 6);

        // edges with bresenham
        glPointSize(2.0f);
        glColor3f(1.0f, 1.0f, 1.0f);
        bresenhamLine((int)x, (int)y, (int)(x + w), (int)y);
        glColor3f(0.25f, 0.28f, 0.38f);
        bresenhamLine((int)x, (int)(y - 8), (int)(x + w), (int)(y - 8));
        bresenhamLine((int)x, (int)y, (int)x, (int)(y + 6));
        bresenhamLine((int)(x + w), (int)y, (int)(x + w), (int)(y + 6));
        glPointSize(1.0f);
    }
}

// ---------------- rafts ----------------

void drawMovingPlatforms()
{
    // ID: OBJ-07
    for (int i = 0; i < platformCount; i++)
    {
        if (!platforms[i].moving)
        {
            continue;
        }

        float x = platforms[i].x;
        float w = platforms[i].w;
        // small up and down bob (only drawing, the collision stays at y)
        float y = platforms[i].y + 2.0f * sin(frameCounter * 0.08f + x * 0.02f);

        // two barrels under the raft
        glColor3f(0.15f, 0.35f, 0.80f);
        filledMidpointCircle((int)(x + w * 0.25f), (int)(y - 12), 9);
        filledMidpointCircle((int)(x + w * 0.75f), (int)(y - 12), 9);
        glColor3f(0.05f, 0.15f, 0.45f);
        midpointCircle((int)(x + w * 0.25f), (int)(y - 12), 9);
        midpointCircle((int)(x + w * 0.75f), (int)(y - 12), 9);

        // wooden planks
        glColor3f(0.65f, 0.45f, 0.20f);
        drawRect(x, y - 8, w, 8);

        // joints between the planks
        glPointSize(2.0f);
        glColor3f(0.90f, 0.78f, 0.50f);
        for (float px = x + 20; px < x + w - 5; px += 20)
        {
            ddaLine(px, y - 8, px, y);
        }

        // outline
        glColor3f(0.35f, 0.22f, 0.08f);
        bresenhamLine((int)x, (int)y, (int)(x + w), (int)y);
        bresenhamLine((int)x, (int)(y - 8), (int)(x + w), (int)(y - 8));
        bresenhamLine((int)x, (int)(y - 8), (int)x, (int)y);
        bresenhamLine((int)(x + w), (int)(y - 8), (int)(x + w), (int)y);
        glPointSize(1.0f);
    }
}

void updateMovingPlatforms()
{
    // ID: ANI-10
    for (int i = 0; i < platformCount; i++)
    {
        if (!platforms[i].moving)
        {
            continue;
        }

        platforms[i].x += platforms[i].speed * platforms[i].dir;

        if (platforms[i].x < platforms[i].minX)
        {
            platforms[i].x = platforms[i].minX;
            platforms[i].dir = 1;
        }
        if (platforms[i].x > platforms[i].maxX)
        {
            platforms[i].x = platforms[i].maxX;
            platforms[i].dir = -1;
        }
    }
}
