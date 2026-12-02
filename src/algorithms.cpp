/*
 * algorithms.cpp  --  Owner: MD Rijon Sikder
 * The three line / circle drawing algorithms from the CSC 4118 lab handouts,
 * plus two small helpers. Every member draws lines and circles with these.
 */
#include "common.h"
#include <algorithm>
using namespace std;

// ID: ALG-01
// DDA line: steps = max(|dx|, |dy|), add xInc / yInc every step, round only when plotting.
void ddaLine(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;

    int steps = (int)max(fabs(dx), fabs(dy));

    float xInc = dx / steps;
    float yInc = dy / steps;

    float x = x1, y = y1;

    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++)
    {
        glVertex2i((int)round(x), (int)round(y));
        x += xInc;
        y += yInc;
    }
    glEnd();
}

// ID: ALG-02
// Bresenham line (all octants): integer error term, no rounding.
void bresenhamLine(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int err = dx - dy;

    glBegin(GL_POINTS);
    while (true)
    {
        glVertex2i(x1, y1);                 // plot the current pixel
        if (x1 == x2 && y1 == y2) break;    // reached the end point

        int e2 = 2 * err;
        if (e2 > -dy)
        {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx)
        {
            err += dx;
            y1 += sy;
        }
    }
    glEnd();
}

// ID: ALG-03
// Midpoint circle: start at (0, r), d = 1 - r, E if d < 0 else SE, 8-way symmetry.
void midpointCircle(int cx, int cy, int r)
{
    int x = 0;
    int y = r;
    int d = 1 - r;

    glBegin(GL_POINTS);
    while (x <= y)
    {
        glVertex2i(cx + x, cy + y);
        glVertex2i(cx + x, cy - y);
        glVertex2i(cx - x, cy + y);
        glVertex2i(cx - x, cy - y);

        glVertex2i(cx + y, cy + x);
        glVertex2i(cx + y, cy - x);
        glVertex2i(cx - y, cy + x);
        glVertex2i(cx - y, cy - x);

        if (d < 0)
        {
            d += 2 * x + 3;              // E
        }
        else
        {
            d += 2 * (x - y) + 5;        // SE
            y--;
        }
        x++;
    }
    glEnd();
}

// ID: ALG-04
// Filled circle: same midpoint steps, but join each symmetric pair with a horizontal line.
void filledMidpointCircle(int cx, int cy, int r)
{
    int x = 0;
    int y = r;
    int d = 1 - r;

    glBegin(GL_LINES);
    while (x <= y)
    {
        glVertex2i(cx - x, cy + y);  glVertex2i(cx + x, cy + y);
        glVertex2i(cx - x, cy - y);  glVertex2i(cx + x, cy - y);
        glVertex2i(cx - y, cy + x);  glVertex2i(cx + y, cy + x);
        glVertex2i(cx - y, cy - x);  glVertex2i(cx + y, cy - x);

        if (d < 0)
        {
            d += 2 * x + 3;
        }
        else
        {
            d += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
    glEnd();
}

// ID: ALG-05
// Filled rectangle, (x, y) = bottom-left corner.
void drawRect(float x, float y, float w, float h)
{
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

// ID: ALG-06
// Bitmap text, e.g. drawText(20, 560, "Score", GLUT_BITMAP_HELVETICA_18);
void drawText(float x, float y, const char* s, void* font)
{
    glRasterPos2f(x, y);
    for (int i = 0; s[i] != '\0'; i++)
    {
        glutBitmapCharacter(font, s[i]);
    }
}

// Helper (no ID): true if box A and box B touch each other (used for collisions).
bool rectsOverlap(float ax, float ay, float aw, float ah,
                  float bx, float by, float bw, float bh)
{
    if (ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by)
        return true;
    return false;
}
