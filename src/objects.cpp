/*
 * objects.cpp  --  Owner: Jannatun Nayma Mim
 * Supplies, buoys, debris, power lines, helicopter and rescue pad.
 * Write your code inside each function. Do not rename functions or change common.h.
 * Steps and coordinates: Group Work Guide, Section 10.
 */
#include "common.h"

// ID: OBJ-13
// Wooden crate (24 x 24) with ddaLine cross and a pulsing glow.
void drawSupplies()
{
}

// ID: OBJ-14
// Red and white life buoy (two midpointCircles).
void drawBuoys()
{
}

// ID: OBJ-15
// Floating barrel / plank that rotates a little.
void drawDebris()
{
}

// ID: OBJ-16
// Two poles and a hanging cable (ddaLine pieces) with sparks.
void drawPowerLines()
{
}

// ID: OBJ-17
// Helicopter body, tail, rotor (glRotatef) and rescue cable.
void drawHelicopter()
{
}

// ID: OBJ-18
// Rescue pad with circle and letter H inside goalZone.
void drawRescuePad()
{
}

// ID: ANI-11
// Debris drifts with vx, reverses every 180 frames, bobs with sin(phase).
void updateDebris()
{
}

// ID: ANI-14
// Supplies and buoys: phase += 0.1 (bobbing).
void updateCollectibles()
{
}

// ID: ANI-15
// Rotor += 25 degrees per frame; hover; move down when heli.landed.
void updateHelicopter()
{
}

// ID: ANI-16
// Power line spark phase += 0.3
void updatePowerLines()
{
}
