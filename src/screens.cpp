#include "common.h"

bool showInstructions = false;


// Text and UI Helpers

// Calculates text width
int textWidth(const char* s, void* font)
{
    int w = 0;
    for (int i = 0; s[i] != '\0'; i++)
    {
        w = w + glutBitmapWidth(font, s[i]);
    }
    return w;
}

// Draws centered text
void drawCenteredText(float cx, float y, const char* s, void* font)
{
    drawText(cx - textWidth(s, font) / 2.0f, y, s, font);
}

// Draws large stroke text
void drawBigText(float cx, float y, const char* s, float size)
{
    float w = 0;
    for (int i = 0; s[i] != '\0'; i++)
    {
        w = w + glutStrokeWidth(GLUT_STROKE_ROMAN, s[i]);
    }

    glPushMatrix();
    glTranslatef(cx - w * size / 2, y, 0);
    glScalef(size, size, 1);
    glLineWidth(3);
    for (int i = 0; s[i] != '\0'; i++)
    {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, s[i]);
    }
    glLineWidth(1);
    glPopMatrix();
}

// Draws rectangle outline using Bresenham
void drawBox(int x, int y, int w, int h)
{
    bresenhamLine(x, y, x + w, y);
    bresenhamLine(x + w, y, x + w, y + h);
    bresenhamLine(x + w, y + h, x, y + h);
    bresenhamLine(x, y + h, x, y);
}

// Checks mouse position inside rectangle
bool mouseInside(int x, int y, int w, int h)
{
    return mouseX >= x && mouseX <= x + w && mouseY >= y && mouseY <= y + h;
}

// Draws menu button with hover effect
void drawButton(int x, int y, int w, int h, const char* label)
{
    bool hover = mouseInside(x, y, w, h);

    glPushMatrix();
    if (hover)
    {
        glTranslatef(x + w / 2, y + h / 2, 0);
        glScalef(1.08f, 1.08f, 1);
        glTranslatef(-(x + w / 2), -(y + h / 2), 0);
    }

    if (hover) glColor4f(0.20f, 0.45f, 0.80f, 0.95f);
    else       glColor4f(0.10f, 0.22f, 0.45f, 0.90f);
    drawRect(x, y, w, h);

    glColor3f(0.45f, 0.80f, 1.0f);
    drawBox(x, y, w, h);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawCenteredText(x + w / 2, y + h / 2 - 6, label, GLUT_BITMAP_HELVETICA_18);
    glPopMatrix();
}

// Draws transparent dark layer
void drawDarkLayer(float r, float g, float b, float alpha)
{
    glColor4f(r, g, b, alpha);
    drawRect(0, 0, WIN_W, WIN_H);
}

// Draws five-point star
void drawStar(float cx, float cy, float r, bool earned)
{
    if (earned) glColor3f(1.0f, 0.85f, 0.2f);
    else        glColor3f(0.35f, 0.35f, 0.40f);

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 10; i++)
    {
        float angle = (90 + i * 36) * 3.1415926f / 180;
        float len = (i % 2 == 0) ? r : r * 0.45f;
        glVertex2f(cx + len * cos(angle), cy + len * sin(angle));
    }
    glEnd();
}


// Menu Background

// Draws storm background with city, rain and flood
void drawStormBackdrop()
{
    glBegin(GL_QUADS);
    glColor3f(0.02f, 0.04f, 0.12f);
    glVertex2f(0, WIN_H);
    glVertex2f(WIN_W, WIN_H);
    glColor3f(0.12f, 0.18f, 0.35f);
    glVertex2f(WIN_W, 0);
    glVertex2f(0, 0);
    glEnd();

    glColor3f(0.95f, 0.93f, 0.80f);
    filledMidpointCircle(680, 500, 35);
    glColor3f(0.04f, 0.06f, 0.16f);
    filledMidpointCircle(695, 510, 32);

    int bx[8] = {0, 90, 170, 260, 360, 450, 560, 660};
    int bw[8] = {80, 70, 80, 90, 80, 100, 90, 140};
    int bh[8] = {180, 250, 150, 220, 280, 170, 240, 200};
    for (int i = 0; i < 8; i++)
    {
        glColor3f(0.06f, 0.08f, 0.16f);
        drawRect(bx[i], 0, bw[i], bh[i]);

        glColor3f(1.0f, 0.85f, 0.35f);
        for (int wy = 20; wy < bh[i] - 20; wy = wy + 25)
        {
            for (int wx = 10; wx < bw[i] - 15; wx = wx + 20)
            {
                if ((wx + wy + i * 7) % 3 == 0)
                {
                    drawRect(bx[i] + wx, wy, 8, 10);
                }
            }
        }
    }

    glColor4f(0.7f, 0.8f, 1.0f, 0.5f);
    for (int i = 0; i < 80; i++)
    {
        float x = (i * 97 + frameCounter * 2) % 820;
        float y = WIN_H - (i * 53 + frameCounter * 9) % WIN_H;
        ddaLine(x, y, x - 3, y - 12);
    }

    float level = 70 + 15 * sin(frameCounter * 0.02f);
    glColor4f(0.15f, 0.40f, 0.75f, 0.75f);
    drawRect(0, 0, WIN_W, level);

    glColor3f(0.75f, 0.90f, 1.0f);
    glBegin(GL_LINE_STRIP);
    for (int x = 0; x <= WIN_W; x = x + 10)
    {
        glVertex2f(x, level + 5 * sin(x * 0.05f + frameCounter * 0.1f));
    }
    glEnd();
}


// Instructions Page and Algorithm Demo

int demoX[60], demoY[60];
int demoCount = 0;

// Stores algorithm pixel coordinates
void addDemoPixel(int x, int y)
{
    if (demoCount < 60)
    {
        demoX[demoCount] = x;
        demoY[demoCount] = y;
        demoCount++;
    }
}

// Generates DDA demo pixels
void makeDemoDDA()
{
    demoCount = 0;
    float x1 = 1, y1 = 1, x2 = 14, y2 = 8;
    float dx = x2 - x1, dy = y2 - y1;
    int steps = (int)(fabs(dx) > fabs(dy) ? fabs(dx) : fabs(dy));
    float xInc = dx / steps, yInc = dy / steps;
    float x = x1, y = y1;
    for (int i = 0; i <= steps; i++)
    {
        addDemoPixel((int)round(x), (int)round(y));
        x += xInc;
        y += yInc;
    }
}

// Generates Bresenham demo pixels
void makeDemoBresenham()
{
    demoCount = 0;
    int x1 = 1, y1 = 8, x2 = 14, y2 = 2;
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    while (true)
    {
        addDemoPixel(x1, y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx)  { err += dx; y1 += sy; }
    }
}

// Generates Midpoint Circle demo pixels
void makeDemoCircle()
{
    demoCount = 0;
    int cx = 8, cy = 5, r = 4;
    int x = 0, y = r, d = 1 - r;
    while (x <= y)
    {
        addDemoPixel(cx + x, cy + y);  addDemoPixel(cx + y, cy + x);
        addDemoPixel(cx - x, cy + y);  addDemoPixel(cx - y, cy + x);
        addDemoPixel(cx - x, cy - y);  addDemoPixel(cx - y, cy - x);
        addDemoPixel(cx + x, cy - y);  addDemoPixel(cx + y, cy - x);
        if (d < 0) d += 2 * x + 3;
        else { d += 2 * (x - y) + 5; y--; }
        x++;
    }
}

// Draws animated algorithm demo grid
void drawDemoGrid(int gx, int gy, float r, float g, float b, const char* title, const char* note)
{
    glColor3f(0.06f, 0.10f, 0.20f);
    drawRect(gx, gy, 16 * 12, 10 * 12);
    glColor3f(0.18f, 0.25f, 0.40f);
    for (int i = 0; i <= 16; i++) bresenhamLine(gx + i * 12, gy, gx + i * 12, gy + 120);
    for (int j = 0; j <= 10; j++) bresenhamLine(gx, gy + j * 12, gx + 192, gy + j * 12);

    int shown = (frameCounter / 8) % (demoCount + 10);
    if (shown > demoCount) shown = demoCount;

    for (int k = 0; k < shown; k++)
    {
        if (k == shown - 1) glColor3f(1.0f, 1.0f, 1.0f);
        else glColor3f(r, g, b);
        drawRect(gx + demoX[k] * 12 + 1, gy + demoY[k] * 12 + 1, 10, 10);
    }

    glColor3f(r, g, b);
    drawCenteredText(gx + 96, gy - 18, title, GLUT_BITMAP_HELVETICA_12);
    glColor3f(0.8f, 0.85f, 0.95f);
    drawCenteredText(gx + 96, gy - 34, note, GLUT_BITMAP_HELVETICA_10);
}

// Draws instructions and algorithm demonstrations
void drawInstructions()
{
    drawStormBackdrop();
    drawDarkLayer(0.0f, 0.0f, 0.05f, 0.75f);

    glColor3f(0.45f, 0.80f, 1.0f);
    drawBox(30, 30, 740, 540);

    glColor3f(1.0f, 0.85f, 0.3f);
    drawCenteredText(400, 540, "HOW TO PLAY", GLUT_BITMAP_TIMES_ROMAN_24);

    glColor3f(0.45f, 0.80f, 1.0f);
    drawText(60, 500, "A / D  or  Arrows", GLUT_BITMAP_HELVETICA_12);
    drawText(60, 482, "W / Space / Up", GLUT_BITMAP_HELVETICA_12);
    drawText(60, 464, "P", GLUT_BITMAP_HELVETICA_12);
    drawText(60, 446, "R", GLUT_BITMAP_HELVETICA_12);
    drawText(60, 428, "Enter", GLUT_BITMAP_HELVETICA_12);
    drawText(60, 410, "Esc", GLUT_BITMAP_HELVETICA_12);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(200, 500, "Move left / right", GLUT_BITMAP_HELVETICA_12);
    drawText(200, 482, "Jump", GLUT_BITMAP_HELVETICA_12);
    drawText(200, 464, "Pause / resume", GLUT_BITMAP_HELVETICA_12);
    drawText(200, 446, "Restart level", GLUT_BITMAP_HELVETICA_12);
    drawText(200, 428, "Start / next level", GLUT_BITMAP_HELVETICA_12);
    drawText(200, 410, "Back to menu / quit", GLUT_BITMAP_HELVETICA_12);

    glColor3f(1.0f, 0.85f, 0.3f);
    drawText(420, 500, "GOAL", GLUT_BITMAP_HELVETICA_12);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(420, 482, "Jump across the rooftops while the", GLUT_BITMAP_HELVETICA_12);
    drawText(420, 464, "flood rises. Collect enough supply", GLUT_BITMAP_HELVETICA_12);
    drawText(420, 446, "crates, avoid debris and power lines,", GLUT_BITMAP_HELVETICA_12);
    drawText(420, 428, "then reach the rescue helicopter.", GLUT_BITMAP_HELVETICA_12);
    drawText(420, 410, "3 levels, 3 lives.", GLUT_BITMAP_HELVETICA_12);

    glColor3f(1.0f, 0.85f, 0.3f);
    drawCenteredText(400, 370, "ALGORITHM DEMO  -  how each pixel is chosen", GLUT_BITMAP_HELVETICA_12);

    makeDemoDDA();
    drawDemoGrid(60, 210, 0.3f, 0.9f, 0.4f, "DDA Line", "x += xInc, y += yInc, round");
    makeDemoBresenham();
    drawDemoGrid(304, 210, 1.0f, 0.6f, 0.2f, "Bresenham Line", "integer error term, no rounding");
    makeDemoCircle();
    drawDemoGrid(548, 210, 0.4f, 0.7f, 1.0f, "Midpoint Circle", "d = 1 - r, 8-way symmetry");

    drawButton(340, 60, 120, 40, "BACK");
}


// Game Screens

// Draws main menu
// ID: OBJ-22
void drawMenuScreen()
{
    if (showInstructions)
    {
        drawInstructions();
        return;
    }

    drawStormBackdrop();

    glColor3f(0.45f, 0.85f, 1.0f);
    drawBigText(400, 480, "FLOOD ESCAPE", 0.45f);
    glColor3f(1.0f, 0.75f, 0.25f);
    drawBigText(400, 425, "LAST ROOFTOP", 0.28f);

    glColor3f(0.9f, 0.9f, 0.95f);
    drawCenteredText(400, 395, "Survive the rising water. Reach the rescue helicopter.", GLUT_BITMAP_HELVETICA_12);

    char text[40];
    sprintf(text, "HIGH SCORE: %d", highScore);
    glColor3f(1.0f, 0.85f, 0.3f);
    drawCenteredText(400, 368, text, GLUT_BITMAP_HELVETICA_18);

    if (newHighScore && (frameCounter / 20) % 2 == 0)
    {
        glColor3f(1.0f, 0.4f, 0.4f);
        drawCenteredText(400, 348, "NEW HIGH SCORE!", GLUT_BITMAP_HELVETICA_12);
    }

    drawButton(250, 280, 300, 50, "START GAME");
    drawButton(250, 215, 300, 50, "INSTRUCTIONS");
    drawButton(250, 150, 300, 50, "EXIT");

    glColor3f(0.85f, 0.85f, 0.9f);
    drawCenteredText(400, 100, "MD Rijon Sikder  |  Faisal Ahmed Sany  |  Munni Akter  |  Jannatun Nayma Mim",
                     GLUT_BITMAP_HELVETICA_10);
    drawCenteredText(400, 86, "Computer Graphics Project  -  C++ and OpenGL (FreeGLUT)", GLUT_BITMAP_HELVETICA_10);
}

// Draws pause screen
// ID: OBJ-26
void drawPause()
{
    drawDarkLayer(0, 0, 0, 0.55f);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawBigText(400, 320, "PAUSED", 0.4f);
    glColor3f(0.8f, 0.85f, 0.95f);
    drawCenteredText(400, 280, "Press P to continue   |   Esc for menu", GLUT_BITMAP_HELVETICA_18);
}

// Draws level completion screen
// ID: OBJ-23
void drawLevelComplete()
{
    drawDarkLayer(0, 0.05f, 0.1f, 0.6f);

    char text[40];
    sprintf(text, "LEVEL %d COMPLETE", currentLevel);
    glColor3f(0.4f, 1.0f, 0.6f);
    drawBigText(400, 400, text, 0.3f);

    int stars = 1;
    if (player.supplies > suppliesRequired) stars++;
    if (player.lives == START_LIVES) stars++;
    for (int i = 0; i < 3; i++)
    {
        drawStar(320 + i * 80, 320, 30, i < stars);
    }

    sprintf(text, "Score: %d", player.score);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCenteredText(400, 250, text, GLUT_BITMAP_HELVETICA_18);
    glColor3f(1.0f, 0.85f, 0.3f);
    drawCenteredText(400, 215, "Press Enter for the next level", GLUT_BITMAP_HELVETICA_18);
}

// Draws game over screen
// ID: OBJ-24
void drawGameOver()
{
    drawDarkLayer(0.25f, 0, 0, 0.65f);

    glColor3f(1.0f, 0.35f, 0.35f);
    drawBigText(400, 360, "GAME OVER", 0.45f);

    char text[40];
    sprintf(text, "Score: %d      High score: %d", player.score, highScore);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCenteredText(400, 300, text, GLUT_BITMAP_HELVETICA_18);

    if (newHighScore && (frameCounter / 20) % 2 == 0)
    {
        glColor3f(1.0f, 0.85f, 0.3f);
        drawCenteredText(400, 270, "NEW HIGH SCORE!", GLUT_BITMAP_HELVETICA_18);
    }

    glColor3f(0.9f, 0.9f, 0.95f);
    drawCenteredText(400, 220, "Press R to try again   |   Enter for menu", GLUT_BITMAP_HELVETICA_18);
}

// Draws helicopter with rotating rotor
void drawVictoryHelicopter(float x, float y, float rotorAngle)
{
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(-1, 1, 1);         // mirror: the nose faces right (the way it flies)

    glColor3f(0.85f, 0.2f, 0.2f);
    drawRect(20, 2, 55, 8);
    filledMidpointCircle(0, 5, 22);
    glColor3f(0.6f, 0.85f, 1.0f);
    filledMidpointCircle(-10, 9, 9);

    glColor3f(0.2f, 0.2f, 0.25f);
    drawRect(-25, -24, 50, 3);
    drawRect(-2, 26, 4, 6);

    glPushMatrix();
    glTranslatef(0, 33, 0);
    glScalef(cos(rotorAngle), 1, 1);
    drawRect(-60, -1, 120, 3);
    glPopMatrix();

    glPopMatrix();
}

// Draws victory screen
// ID: OBJ-25
void drawVictory()
{
    glBegin(GL_QUADS);
    glColor3f(0.25f, 0.45f, 0.85f);
    glVertex2f(0, WIN_H);
    glVertex2f(WIN_W, WIN_H);
    glColor3f(1.0f, 0.65f, 0.35f);
    glVertex2f(WIN_W, 0);
    glVertex2f(0, 0);
    glEnd();

    glPushMatrix();
    glTranslatef(400, 150, 0);
    glRotatef(frameCounter * 0.5f, 0, 0, 1);
    glColor4f(1.0f, 0.95f, 0.6f, 0.6f);
    for (int i = 0; i < 12; i++)
    {
        float a = i * 30 * 3.1415926f / 180;
        ddaLine(90 * cos(a), 90 * sin(a), 170 * cos(a), 170 * sin(a));
    }
    glPopMatrix();

    glColor3f(1.0f, 0.85f, 0.3f);
    filledMidpointCircle(400, 150, 70);

    glColor4f(0.15f, 0.40f, 0.75f, 0.85f);
    drawRect(0, 0, WIN_W, 110);

    float heliX = (frameCounter * 2) % 1000 - 100;
    drawVictoryHelicopter(heliX, 470, frameCounter * 0.4f);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawBigText(400, 330, "YOU ARE RESCUED!", 0.35f);

    char text[40];
    sprintf(text, "Final score: %d      High score: %d", player.score, highScore);
    drawCenteredText(400, 290, text, GLUT_BITMAP_HELVETICA_18);
    if (newHighScore)
    {
        glColor3f(1.0f, 0.95f, 0.5f);
        drawCenteredText(400, 262, "NEW HIGH SCORE!", GLUT_BITMAP_HELVETICA_18);
    }
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCenteredText(400, 60, "Press Enter for the menu", GLUT_BITMAP_HELVETICA_18);
}


// Mouse Controls

// Handles menu button clicks
// ID: ANI-04
void mouseClick(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
    {
        return;
    }

    mouseX = x * WIN_W / glutGet(GLUT_WINDOW_WIDTH);
    mouseY = WIN_H - y * WIN_H / glutGet(GLUT_WINDOW_HEIGHT);

    if (gameState != STATE_MENU)
    {
        return;
    }

    if (showInstructions)
    {
        if (mouseInside(340, 60, 120, 40)) showInstructions = false;
        return;
    }

    if (mouseInside(250, 280, 300, 50)) startNewGame();
    if (mouseInside(250, 215, 300, 50)) showInstructions = true;
    if (mouseInside(250, 150, 300, 50)) exit(0);
}

// Updates mouse position for hover effect
// ID: ANI-05
void mouseMotion(int x, int y)
{
    mouseX = x * WIN_W / glutGet(GLUT_WINDOW_WIDTH);
    mouseY = WIN_H - y * WIN_H / glutGet(GLUT_WINDOW_HEIGHT);
}

// Controls instructions page visibility
void setInstructionsVisible(bool v)
{
    showInstructions = v;
}
