/*
 * levels.cpp  --  Owner: Jannatun Nayma Mim
 * Level data, rooftop platforms and moving rafts.
 * Write your code inside each function. Do not rename functions or change common.h.
 * Steps and coordinates: Group Work Guide, Section 10.
 *
 * Note: while loadLevel() leaves platforms empty, main.cpp shows a placeholder Level 1.
 * As soon as you fill platforms here, the placeholder switches itself off.
 */
#include "common.h"

// Helper (no ID): fill platforms, collectibles, obstacles, goalZone,
// water.speed, suppliesRequired and heli for level 1, 2 or 3.
void loadLevel(int level)
{
}

// ID: OBJ-06
// Rooftop slab and parapet on every non-moving platform (world space).
void drawPlatforms()
{
}

// ID: OBJ-07
// Wooden raft with two barrels for every moving platform (world space).
void drawMovingPlatforms()
{
}

// ID: ANI-10
// x += speed * dir; reverse dir at minX / maxX.
void updateMovingPlatforms()
{
}
