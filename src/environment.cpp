/*
 * environment.cpp  --  Owner: Munni Akter
 * Sky, sun / moon, clouds, skyline, buildings, rooftop props, water, waves and rain.
 * Write your code inside each function. Do not rename functions or change common.h.
 * Steps and coordinates: Group Work Guide, Section 9.
 */
#include "common.h"

// Helper (no ID): create 8 clouds and 150 rain drops (guide, Section 9 Step 1).
void initEnvironment()
{
}

// ID: OBJ-01
// Sky gradient (screen space). Blend day / sunset / night with skyBlend.
void drawSky()
{
}

// ID: OBJ-02
// Sun or moon with filledMidpointCircle (screen space).
void drawSunMoon()
{
}

// ID: OBJ-03
// Clouds: 3-4 overlapping filledMidpointCircles (world space).
void drawClouds()
{
}

// ID: OBJ-04
// Far skyline, moves with camX * 0.3 (parallax).
void drawSkyline()
{
}

// ID: OBJ-05
// Building body under every non-moving platform, with windows (world space).
void drawBuildings()
{
}

// ID: OBJ-08
// Antenna (ddaLine) and water tank on selected rooftops (world space).
void drawRooftopProps()
{
}

// ID: OBJ-10
// Translucent water from y = -100 up to water.level (world space).
void drawWater()
{
}

// ID: OBJ-11
// Sine-wave surface line and foam circles (world space).
void drawWaves()
{
}

// ID: OBJ-12
// Slanted rain drops with ddaLine (screen space).
void drawRain()
{
}

// ID: ANI-08
// water.level += water.speed
void updateWater()
{
}

// ID: ANI-09
// wavePhase += 0.1
void animateWaves()
{
}

// ID: ANI-12
// Move clouds, wrap at WORLD_W.
void updateClouds()
{
}

// ID: ANI-13
// Move rain drops down-left, wrap at the bottom.
void updateRain()
{
}

// ID: ANI-18
// skyBlend moves towards (currentLevel - 1) * 0.5
void updateSkyTransition()
{
}
