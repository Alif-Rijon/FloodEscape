#include "common.h"

struct EnvColor { float r, g, b; };

static const float ENV_PI      = 3.14159265f;
static const float WAVE_STEP   = 8.0f;
static const int   RAIN_TOTAL  = 200;
static const float RAIN_SLANT  = 0.25f;

static EnvColor envRGB(float r, float g, float b)
{
    EnvColor c;
    c.r = r; c.g = g; c.b = b;
    return c;
}

static float envClamp01(float v)
{
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

static EnvColor envMix(EnvColor a, EnvColor b, float t)
{
    return envRGB(a.r + (b.r - a.r) * t,
                  a.g + (b.g - a.g) * t,
                  a.b + (b.b - a.b) * t);
}

static EnvColor envScale(EnvColor c, float k)
{
    return envRGB(c.r * k, c.g * k, c.b * k);
}

static EnvColor envPalette(EnvColor day, EnvColor sunset, EnvColor night)
{
    float s = envClamp01(skyBlend);
    if (s <= 0.5f)
        return envMix(day, sunset, s / 0.5f);
    return envMix(sunset, night, (s - 0.5f) / 0.5f);
}

static void envSetColor(EnvColor c, float alpha)
{
    glColor4f(c.r, c.g, c.b, alpha);
}

static void envEnableBlend()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

static float envRand(float lo, float hi)
{
    return lo + (hi - lo) * ((float)rand() / (float)RAND_MAX);
}

static unsigned int envHash(unsigned int n)
{
    n = (n ^ 61u) ^ (n >> 16);
    n *= 9u;
    n ^= n >> 4;
    n *= 0x27d4eb2du;
    n ^= n >> 15;
    return n;
}

static float envHash01(int n)
{
    return (float)(envHash((unsigned int)n) & 0xFFFFu) / 65535.0f;
}

static void envViewOrigin(float& ox, float& oy)
{
    GLfloat m[16];
    glGetFloatv(GL_PROJECTION_MATRIX, m);
    ox = (m[0] != 0.0f) ? (-1.0f - m[12]) / m[0] : 0.0f;
    oy = (m[5] != 0.0f) ? (-1.0f - m[13]) / m[5] : 0.0f;
}

static float envWaveY(float x)
{
    return water.level + 6.0f * std::sin(x * 0.05f + water.wavePhase);
}

static void envSkyColors(EnvColor& top, EnvColor& bottom)
{
    top    = envPalette(envRGB(0.16f, 0.42f, 0.85f),
                        envRGB(0.30f, 0.22f, 0.52f),
                        envRGB(0.02f, 0.03f, 0.12f));
    bottom = envPalette(envRGB(0.66f, 0.86f, 1.00f),
                        envRGB(1.00f, 0.58f, 0.36f),
                        envRGB(0.10f, 0.13f, 0.30f));
}

#define SKYLINE_MAX 40
static float skylineX[SKYLINE_MAX];
static float skylineW[SKYLINE_MAX];
static float skylineH[SKYLINE_MAX];
static int   skylineCount = 0;

static void envBuildSkyline()
{
    if (skylineCount > 0) return;

    float need = WIN_W + 0.3f * (WORLD_W - WIN_W) + 100.0f;
    float x = -40.0f;
    while (x < need && skylineCount < SKYLINE_MAX)
    {
        int i = skylineCount;
        float w = 55.0f + envHash01(i * 3 + 1) * 55.0f;
        float h = 170.0f + envHash01(i * 3 + 2) * 170.0f;
        skylineX[i] = x;
        skylineW[i] = w;
        skylineH[i] = h;
        skylineCount++;
        x += w + 4.0f + envHash01(i * 3 + 3) * 10.0f;
    }
}

void initEnvironment()
{
    cloudCount = 8;
    for (int i = 0; i < cloudCount; i++)
    {
        clouds[i].x     = envRand(0.0f, (float)WORLD_W);
        clouds[i].y     = envRand(650.0f, 950.0f);
        clouds[i].scale = envRand(0.7f, 1.5f);
        clouds[i].speed = envRand(0.1f, 0.4f);
    }

    rainCount = RAIN_TOTAL;
    for (int i = 0; i < rainCount; i++)
    {
        raindrops[i].x     = envRand(0.0f, (float)WIN_W);
        raindrops[i].y     = envRand(0.0f, (float)WIN_H);
        raindrops[i].len   = envRand(10.0f, 20.0f);
        raindrops[i].speed = envRand(8.0f, 14.0f);
    }
}

// ID: OBJ-01
void drawSky()
{
    EnvColor top, bottom;
    envSkyColors(top, bottom);

    glBegin(GL_QUADS);
        glColor3f(bottom.r, bottom.g, bottom.b);
        glVertex2f(0.0f, 0.0f);
        glVertex2f((float)WIN_W, 0.0f);
        glColor3f(top.r, top.g, top.b);
        glVertex2f((float)WIN_W, (float)WIN_H);
        glVertex2f(0.0f, (float)WIN_H);
    glEnd();

    if (skyBlend > 0.7f)
    {
        envEnableBlend();
        float fade = envClamp01((skyBlend - 0.7f) / 0.3f);
        glPointSize(2.0f);
        glBegin(GL_POINTS);
        for (int i = 0; i < 60; i++)
        {
            float x = envHash01(i * 2 + 1) * WIN_W;
            float y = WIN_H * 0.35f + envHash01(i * 2 + 2) * WIN_H * 0.65f;
            float twinkle = 0.65f + 0.35f * std::sin(frameCounter * 0.05f + i);
            glColor4f(1.0f, 1.0f, 0.92f, fade * twinkle);
            glVertex2f(x, y);
        }
        glEnd();
        glPointSize(1.0f);
    }
}

// ID: OBJ-02
void drawSunMoon()
{
    envEnableBlend();
    float s = envClamp01(skyBlend);

    if (s < 0.7f)
    {
        float alpha = (s <= 0.5f) ? 1.0f : envClamp01((0.7f - s) / 0.2f);
        if (alpha < 0.01f) return;

        int cx = (int)(600.0f + s * 80.0f);
        int cy = (int)(470.0f - s * 260.0f);

        EnvColor core = envMix(envRGB(1.00f, 0.92f, 0.35f),
                               envRGB(1.00f, 0.55f, 0.20f),
                               envClamp01(s / 0.5f));

        envSetColor(core, 0.10f * alpha);  filledMidpointCircle(cx, cy, 64);
        envSetColor(core, 0.14f * alpha);  filledMidpointCircle(cx, cy, 50);
        envSetColor(core, 0.20f * alpha);  filledMidpointCircle(cx, cy, 38);
        envSetColor(core, alpha);          filledMidpointCircle(cx, cy, 28);
    }
    else
    {
        float alpha = envClamp01((s - 0.7f) / 0.15f);
        if (alpha < 0.01f) return;

        int mx = 620;
        int my = (int)(380.0f + (s - 0.7f) / 0.3f * 90.0f);

        glColor4f(0.75f, 0.82f, 1.0f, 0.08f * alpha);  filledMidpointCircle(mx, my, 46);
        glColor4f(0.75f, 0.82f, 1.0f, 0.10f * alpha);  filledMidpointCircle(mx, my, 36);
        glColor4f(0.90f, 0.92f, 0.96f, alpha);         filledMidpointCircle(mx, my, 26);

        EnvColor top, bottom;
        envSkyColors(top, bottom);
        float f = envClamp01((float)(my + 5) / (float)WIN_H);
        EnvColor sky = envMix(bottom, top, f);
        envSetColor(sky, alpha);
        filledMidpointCircle(mx + 11, my + 5, 23);
    }
}

// ID: OBJ-03
void drawClouds()
{
    EnvColor white = envPalette(envRGB(1.00f, 1.00f, 1.00f),
                                envRGB(1.00f, 0.80f, 0.72f),
                                envRGB(0.32f, 0.36f, 0.52f));
    EnvColor shade = envScale(white, 0.86f);

    static const float part[4][3] = {
        { -30.0f, -4.0f, 20.0f },
        {  -8.0f,  8.0f, 28.0f },
        {  18.0f,  5.0f, 24.0f },
        {  38.0f, -5.0f, 18.0f }
    };

    for (int i = 0; i < cloudCount; i++)
    {
        const Cloud& c = clouds[i];
        float s = c.scale;

        if (c.x + 80.0f * s < camX - 50.0f || c.x - 80.0f * s > camX + WIN_W + 50.0f) continue;
        if (c.y + 60.0f * s < camY || c.y - 60.0f * s > camY + WIN_H) continue;

        for (int pass = 0; pass < 2; pass++)
        {
            envSetColor(pass == 0 ? shade : white, 1.0f);
            float dy = (pass == 0) ? -5.0f * s : 0.0f;
            for (int k = 0; k < 4; k++)
            {
                filledMidpointCircle((int)(c.x + part[k][0] * s),
                                     (int)(c.y + dy + part[k][1] * s),
                                     (int)(part[k][2] * s));
            }
        }
    }
}

// ID: OBJ-04
void drawSkyline()
{
    envBuildSkyline();
    envEnableBlend();

    float ox, oy;
    envViewOrigin(ox, oy);

    EnvColor body = envPalette(envRGB(0.50f, 0.60f, 0.78f),
                               envRGB(0.36f, 0.27f, 0.46f),
                               envRGB(0.07f, 0.09f, 0.20f));
    EnvColor edge = envScale(body, 0.80f);

    float shiftX = camX * 0.3f;
    float shiftY = camY * 0.3f;
    float lights = envClamp01((skyBlend - 0.45f) / 0.4f);

    for (int i = 0; i < skylineCount; i++)
    {
        float w  = skylineW[i];
        float sx = skylineX[i] - shiftX;
        if (sx + w < 0.0f || sx > (float)WIN_W) continue;

        float x0    = ox + sx;
        float yBase = oy - 10.0f;
        float yTop  = oy + skylineH[i] - shiftY;

        envSetColor(body, 1.0f);
        drawRect(x0, yBase, w, yTop - yBase);
        if (envHash01(i * 5 + 3) > 0.5f)
            drawRect(x0 + w * 0.3f, yTop, w * 0.4f, 12.0f);

        envSetColor(edge, 1.0f);
        bresenhamLine((int)x0, (int)yBase, (int)x0, (int)yTop);
        bresenhamLine((int)(x0 + w), (int)yBase, (int)(x0 + w), (int)yTop);
        bresenhamLine((int)x0, (int)yTop, (int)(x0 + w), (int)yTop);

        if (lights > 0.01f)
        {
            glColor4f(1.0f, 0.85f, 0.40f, 0.75f * lights);
            glBegin(GL_QUADS);
            int row = 0;
            for (float wy = yTop - 22.0f; wy > oy; wy -= 16.0f, row++)
            {
                int col = 0;
                for (float wx = x0 + 8.0f; wx + 5.0f < x0 + w - 6.0f; wx += 12.0f, col++)
                {
                    if (envHash01(i * 1000 + row * 40 + col) > 0.30f) continue;
                    glVertex2f(wx, wy);
                    glVertex2f(wx + 5.0f, wy);
                    glVertex2f(wx + 5.0f, wy + 7.0f);
                    glVertex2f(wx, wy + 7.0f);
                }
            }
            glEnd();
        }
    }
}

// ID: OBJ-05
void drawBuildings()
{
    envEnableBlend();

    EnvColor body  = envPalette(envRGB(0.44f, 0.50f, 0.66f),
                                envRGB(0.34f, 0.26f, 0.44f),
                                envRGB(0.13f, 0.15f, 0.28f));
    EnvColor edge  = envScale(body, 0.60f);
    EnvColor glass = envPalette(envRGB(0.62f, 0.78f, 0.96f),
                                envRGB(0.46f, 0.42f, 0.64f),
                                envRGB(0.08f, 0.10f, 0.19f));
    EnvColor lamp  = envRGB(1.00f, 0.86f, 0.36f);

    float litChance = 0.65f * envClamp01((skyBlend - 0.35f) / 0.45f);

    for (int i = 0; i < platformCount; i++)
    {
        const Platform& p = platforms[i];
        if (p.moving) continue;
        if (p.x + p.w < camX - 20.0f || p.x > camX + WIN_W + 20.0f) continue;
        if (p.y < camY) continue;

        float bx = p.x + 4.0f;
        float bw = p.w - 8.0f;

        envSetColor(body, 1.0f);
        drawRect(bx, 0.0f, bw, p.y);

        envSetColor(edge, 1.0f);
        bresenhamLine((int)bx, 0, (int)bx, (int)p.y);
        bresenhamLine((int)(bx + bw), 0, (int)(bx + bw), (int)p.y);

        int cols = (int)((bw - 28.0f + 12.0f) / 26.0f);
        if (cols < 1) continue;
        float gridW  = cols * 26.0f - 12.0f;
        float startX = bx + (bw - gridW) * 0.5f;

        glBegin(GL_QUADS);
        int row = 0;
        for (float wy = p.y - 40.0f; wy > 16.0f; wy -= 34.0f, row++)
        {
            if (wy + 18.0f < camY - 10.0f) break;
            if (wy > camY + WIN_H + 10.0f) continue;

            for (int c = 0; c < cols; c++)
            {
                float wx = startX + c * 26.0f;
                if (envHash01(i * 997 + row * 31 + c) < litChance)
                    glColor3f(lamp.r, lamp.g, lamp.b);
                else
                    glColor3f(glass.r, glass.g, glass.b);
                glVertex2f(wx, wy);
                glVertex2f(wx + 14.0f, wy);
                glVertex2f(wx + 14.0f, wy + 18.0f);
                glVertex2f(wx, wy + 18.0f);
            }
        }
        glEnd();
    }
}

// ID: OBJ-08
void drawRooftopProps()
{
    envEnableBlend();

    EnvColor metal = envPalette(envRGB(0.18f, 0.20f, 0.26f),
                                envRGB(0.14f, 0.10f, 0.18f),
                                envRGB(0.32f, 0.36f, 0.48f));
    EnvColor tank  = envPalette(envRGB(0.50f, 0.34f, 0.20f),
                                envRGB(0.36f, 0.22f, 0.22f),
                                envRGB(0.22f, 0.16f, 0.17f));
    EnvColor band  = envScale(tank, 0.70f);
    bool blink = ((frameCounter / 30) % 2) == 0;

    for (int i = 0; i < platformCount; i++)
    {
        const Platform& p = platforms[i];
        if (p.moving || (i % 3) != 0) continue;
        if (p.x + p.w < camX - 40.0f || p.x > camX + WIN_W + 40.0f) continue;
        if (p.y + 80.0f < camY || p.y > camY + WIN_H) continue;

        float ax = p.x + p.w * 0.25f;
        float ay = p.y;
        envSetColor(metal, 1.0f);
        glPointSize(2.0f);
        ddaLine(ax, ay, ax, ay + 64.0f);
        ddaLine(ax - 11.0f, ay + 50.0f, ax + 11.0f, ay + 50.0f);
        ddaLine(ax - 7.0f,  ay + 38.0f, ax + 7.0f,  ay + 38.0f);
        ddaLine(ax, ay + 64.0f, ax - 11.0f, ay + 50.0f);
        ddaLine(ax, ay + 64.0f, ax + 11.0f, ay + 50.0f);
        glPointSize(1.0f);

        if (skyBlend > 0.3f && blink)
        {
            glColor4f(1.0f, 0.15f, 0.15f, 0.30f);
            filledMidpointCircle((int)ax, (int)(ay + 67.0f), 8);
            glColor4f(1.0f, 0.20f, 0.20f, 1.0f);
            filledMidpointCircle((int)ax, (int)(ay + 67.0f), 3);
        }

        if (p.w >= 140.0f)
        {
            float tx = p.x + p.w * 0.70f;
            float ty = p.y;

            envSetColor(metal, 1.0f);
            ddaLine(tx - 12.0f, ty, tx - 12.0f, ty + 16.0f);
            ddaLine(tx + 12.0f, ty, tx + 12.0f, ty + 16.0f);
            ddaLine(tx - 12.0f, ty, tx + 12.0f, ty + 16.0f);
            ddaLine(tx + 12.0f, ty, tx - 12.0f, ty + 16.0f);

            envSetColor(tank, 1.0f);
            drawRect(tx - 16.0f, ty + 16.0f, 32.0f, 26.0f);

            envSetColor(band, 1.0f);
            ddaLine(tx - 16.0f, ty + 24.0f, tx + 16.0f, ty + 24.0f);
            ddaLine(tx - 16.0f, ty + 34.0f, tx + 16.0f, ty + 34.0f);

            envSetColor(metal, 1.0f);
            glBegin(GL_TRIANGLES);
                glVertex2f(tx - 19.0f, ty + 42.0f);
                glVertex2f(tx + 19.0f, ty + 42.0f);
                glVertex2f(tx,         ty + 54.0f);
            glEnd();
        }
    }
}

// ID: OBJ-10
void drawWater()
{
    if (water.level + 8.0f < camY) return;

    envEnableBlend();

    EnvColor shallow = envPalette(envRGB(0.25f, 0.60f, 0.90f),
                                  envRGB(0.45f, 0.42f, 0.68f),
                                  envRGB(0.08f, 0.18f, 0.40f));
    EnvColor deep    = envPalette(envRGB(0.06f, 0.28f, 0.55f),
                                  envRGB(0.12f, 0.15f, 0.38f),
                                  envRGB(0.02f, 0.05f, 0.18f));

    float x0 = std::floor((camX - 24.0f) / WAVE_STEP) * WAVE_STEP;
    float x1 = camX + WIN_W + 24.0f;

    glBegin(GL_QUAD_STRIP);
    for (float x = x0; x <= x1; x += WAVE_STEP)
    {
        glColor4f(shallow.r, shallow.g, shallow.b, 0.75f);
        glVertex2f(x, envWaveY(x));
        glColor4f(deep.r, deep.g, deep.b, 0.88f);
        glVertex2f(x, -100.0f);
    }
    glEnd();
}

// ID: OBJ-11
void drawWaves()
{
    if (water.level + 12.0f < camY) return;

    envEnableBlend();

    EnvColor crest = envPalette(envRGB(0.90f, 0.97f, 1.00f),
                                envRGB(1.00f, 0.86f, 0.82f),
                                envRGB(0.55f, 0.70f, 0.92f));

    float x0 = std::floor((camX - 24.0f) / WAVE_STEP) * WAVE_STEP;
    float x1 = camX + WIN_W + 24.0f;

    envSetColor(crest, 0.95f);
    glPointSize(2.0f);
    float px = x0;
    float py = envWaveY(px);
    for (float x = x0 + WAVE_STEP; x <= x1; x += WAVE_STEP)
    {
        float y = envWaveY(x);
        ddaLine(px, py, x, y);
        px = x;
        py = y;
    }
    glPointSize(1.0f);

    int k0 = (int)std::floor((camX - 24.0f) / 40.0f);
    int k1 = (int)std::floor((camX + WIN_W + 24.0f) / 40.0f);
    glColor4f(1.0f, 1.0f, 1.0f, 0.85f);
    for (int k = k0; k <= k1; k++)
    {
        float fx = k * 40.0f + 8.0f * std::sin(water.wavePhase * 0.7f + k);
        float fy = envWaveY(fx) + 3.0f;
        int   r  = 2 + (int)(envHash01(k + 1000) * 3.0f);
        midpointCircle((int)fx, (int)fy, r);
    }
}

// ID: OBJ-12
void drawRain()
{
    envEnableBlend();

    int n = 80 + 40 * currentLevel;
    if (n > rainCount) n = rainCount;

    EnvColor c = envPalette(envRGB(0.80f, 0.88f, 1.00f),
                            envRGB(0.85f, 0.80f, 0.95f),
                            envRGB(0.60f, 0.72f, 0.95f));
    envSetColor(c, 0.45f + 0.08f * currentLevel);

    glPointSize(1.0f);
    for (int i = 0; i < n; i++)
    {
        const RainDrop& d = raindrops[i];
        ddaLine(d.x, d.y, d.x - d.len * RAIN_SLANT, d.y - d.len);
    }
}

// ID: ANI-08
void updateWater()
{
    if (water.level < (float)WORLD_H)
        water.level += water.speed;
}

// ID: ANI-09
void animateWaves()
{
    water.wavePhase += 0.1f;
    if (water.wavePhase > 2.0f * ENV_PI)
        water.wavePhase -= 2.0f * ENV_PI;
}

// ID: ANI-12
void updateClouds()
{
    for (int i = 0; i < cloudCount; i++)
    {
        clouds[i].x += clouds[i].speed;
        if (clouds[i].x > WORLD_W + 100.0f)
            clouds[i].x = -100.0f;
    }
}

// ID: ANI-13
void updateRain()
{
    const float spawnW = WIN_W + 150.0f;

    for (int i = 0; i < rainCount; i++)
    {
        raindrops[i].y -= raindrops[i].speed;
        raindrops[i].x -= raindrops[i].speed * RAIN_SLANT;

        if (raindrops[i].y < 0.0f)
        {
            raindrops[i].y = WIN_H + raindrops[i].len;
            raindrops[i].x = envRand(0.0f, spawnW);
        }
        if (raindrops[i].x < -20.0f)
            raindrops[i].x += spawnW;
    }
}

// ID: ANI-18
void updateSkyTransition()
{
    float target = (currentLevel - 1) * 0.5f;
    skyBlend += (target - skyBlend) * 0.02f;
    if (std::fabs(target - skyBlend) < 0.001f)
        skyBlend = target;
}
