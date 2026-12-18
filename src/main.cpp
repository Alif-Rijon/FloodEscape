// main.cpp  --  Owner: MD Rijon Sikder (Team Leader)
// Game loop, scene change and drawing order.
// It also has two test helpers so every member can run the game alone:
//   1) a placeholder Level 1 (plain boxes) until levels.cpp is written
//   2) dev preview: press F1, then move the camera with J / L / I / K

#include "common.h"

// ---------------- Global variables (shared through common.h) ----------------
int   gameState = STATE_MENU;
int   currentLevel = 1;
int   suppliesRequired = 3;
int   frameCounter = 0;
bool  keys[256];
bool  specialKeys[256];
int   mouseX = 0, mouseY = 0;
float camX = 0, camY = 0;
float skyBlend = 0;
int   highScore = 0;
bool  newHighScore = false;

Player     player;
Water      water;
Helicopter heli;
Rect       goalZone;

Platform    platforms[MAX_PLATFORMS];        int platformCount = 0;
Collectible collectibles[MAX_COLLECTIBLES];  int collectibleCount = 0;
Obstacle    obstacles[MAX_OBSTACLES];        int obstacleCount = 0;
RainDrop    raindrops[MAX_RAIN];             int rainCount = 0;
Cloud       clouds[MAX_CLOUDS];              int cloudCount = 0;

// ---------------- Test helpers (used only in this file) ----------------
bool devMode = false;          // F1 turns the dev preview on / off
bool usePlaceholder = false;   // true while levels.cpp is still empty
bool useFallback = false;      // false = Faisal's input, physics and camera are used (they are merged)


// =====================================================================
//  PLACEHOLDER LEVEL (only until Mim writes loadLevel)
// =====================================================================
void addPlatform(float x, float y, float w, bool moving, float minX, float maxX)
{
    platforms[platformCount].x = x;
    platforms[platformCount].y = y;
    platforms[platformCount].w = w;
    platforms[platformCount].moving = moving;
    platforms[platformCount].minX = minX;
    platforms[platformCount].maxX = maxX;
    platforms[platformCount].speed = 1;
    platforms[platformCount].dir = 1;
    platformCount++;
}

void addSupply(float x, float y)
{
    collectibles[collectibleCount].x = x;
    collectibles[collectibleCount].y = y;
    collectibles[collectibleCount].type = COLL_SUPPLY;
    collectibles[collectibleCount].taken = false;
    collectibles[collectibleCount].phase = 0;
    collectibleCount++;
}

void addHazard(float x, float y, float w, float h, int type)
{
    obstacles[obstacleCount].x = x;
    obstacles[obstacleCount].y = y;
    obstacles[obstacleCount].w = w;
    obstacles[obstacleCount].h = h;
    obstacles[obstacleCount].type = type;
    obstacles[obstacleCount].vx = 0;
    obstacles[obstacleCount].phase = 0;
    obstacleCount++;
}

// Level 1 from the report (Table 1)
void loadPlaceholderLevel()
{
    addPlatform(0,    200, 300, false, 0, 0);          // P1
    addPlatform(380,  250, 200, false, 0, 0);          // P2
    addPlatform(660,  310, 180, false, 0, 0);          // P3
    addPlatform(920,  270, 220, false, 0, 0);          // P4
    addPlatform(1220, 340, 120, true, 1220, 1400);     // P5 raft
    addPlatform(1500, 400, 200, false, 0, 0);          // P6
    addPlatform(1780, 360, 180, false, 0, 0);          // P7
    addPlatform(2040, 430, 220, false, 0, 0);          // P8
    addPlatform(2340, 500, 120, true, 2340, 2480);     // P9 raft
    addPlatform(2600, 550, 200, false, 0, 0);          // P10
    addPlatform(2900, 600, 240, false, 0, 0);          // P11

    addSupply(440, 250);
    addSupply(980, 270);
    addSupply(1560, 400);
    addSupply(2100, 430);
    addSupply(2660, 550);

    addHazard(1140, 330, 80, 6, OBST_POWERLINE);
    addHazard(1850, 360, 30, 20, OBST_DEBRIS);
    addHazard(2720, 550, 30, 20, OBST_DEBRIS);

    goalZone.x = 2920;
    goalZone.y = 600;
    goalZone.w = 200;
    goalZone.h = 80;

    heli.x = 3020;
    heli.y = 780;
    heli.rotor = 0;
    heli.bob = 0;
    heli.landed = false;

    suppliesRequired = 3;
    water.speed = 0.15f;
}

// rafts slide left and right
void movePlaceholderRafts()
{
    for (int i = 0; i < platformCount; i++)
    {
        if (platforms[i].moving)
        {
            platforms[i].x += platforms[i].speed * platforms[i].dir;
            if (platforms[i].x < platforms[i].minX || platforms[i].x > platforms[i].maxX)
                platforms[i].dir = -platforms[i].dir;
        }
    }
}

// plain boxes: grey buildings, gold supplies, red hazards, green rescue zone
void drawPlaceholderLevel()
{
    for (int i = 0; i < platformCount; i++)
    {
        if (platforms[i].moving)
        {
            glColor3f(0.55f, 0.38f, 0.20f);
            drawRect(platforms[i].x, platforms[i].y - 12, platforms[i].w, 12);
        }
        else
        {
            glColor3f(0.25f, 0.28f, 0.35f);
            drawRect(platforms[i].x, 0, platforms[i].w, platforms[i].y);
            glColor3f(0.72f, 0.74f, 0.80f);
            drawRect(platforms[i].x, platforms[i].y - 8, platforms[i].w, 8);
        }
    }

    for (int i = 0; i < collectibleCount; i++)
    {
        if (!collectibles[i].taken)
        {
            glColor3f(0.55f, 0.45f, 0.10f);
            drawRect(collectibles[i].x, collectibles[i].y, 24, 24);
        }
    }

    for (int i = 0; i < obstacleCount; i++)
    {
        glColor3f(0.50f, 0.12f, 0.12f);
        drawRect(obstacles[i].x, obstacles[i].y, obstacles[i].w, obstacles[i].h);
    }

    int gx = goalZone.x, gy = goalZone.y, gw = goalZone.w, gh = goalZone.h;
    glColor3f(0.2f, 0.9f, 0.5f);
    bresenhamLine(gx, gy, gx + gw, gy);
    bresenhamLine(gx + gw, gy, gx + gw, gy + gh);
    bresenhamLine(gx + gw, gy + gh, gx, gy + gh);
    bresenhamLine(gx, gy + gh, gx, gy);

    glColor3f(0.3f, 0.6f, 1.0f);                       // thin water line
    ddaLine(camX, water.level, camX + WIN_W, water.level);
}


// =====================================================================
//  CAMERA VIEWS
// =====================================================================
// world view: moves with the camera
void setWorldView()
{
    if (useFallback)
    {
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(camX, camX + WIN_W, camY, camY + WIN_H);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }
    else
    {
        applyWorldCamera();
    }
}

// screen view: fixed, for sky, HUD and menus
void setScreenView()
{
    if (useFallback)
    {
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(0, WIN_W, 0, WIN_H);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
    }
    else
    {
        applyScreenCamera();
    }
}

void keepCameraInWorld()
{
    if (camX < 0) camX = 0;
    if (camX > WORLD_W - WIN_W) camX = WORLD_W - WIN_W;
    if (camY < 0) camY = 0;
    if (camY > WORLD_H - WIN_H) camY = WORLD_H - WIN_H;
}


// =====================================================================
//  FALLBACKS (only until Faisal's files are merged)
// =====================================================================
// stand on a roof when falling onto it
void fallbackLanding(float oldY)
{
    for (int i = 0; i < platformCount; i++)
    {
        bool overRoof = player.x + player.w > platforms[i].x &&
                        player.x < platforms[i].x + platforms[i].w;

        if (player.vy <= 0 && overRoof && oldY >= platforms[i].y && player.y <= platforms[i].y)
        {
            player.y = platforms[i].y;
            player.vy = 0;
            player.onGround = true;
            player.standingOn = i;
        }
    }

    // ride the raft
    int s = player.standingOn;
    if (s >= 0 && platforms[s].moving)
        player.x += platforms[s].speed * platforms[s].dir;
}

// camera follows the player
void fallbackCamera()
{
    camX = camX + (player.x - WIN_W / 2 - camX) * 0.1f;
    camY = camY + (player.y - WIN_H / 3 - camY) * 0.1f;
    keepCameraInWorld();
}

// Enter = start / next, P = pause, R = restart, Esc = menu
void fallbackKeys(unsigned char key)
{
    if (key == 13)
    {
        if (gameState == STATE_MENU) startNewGame();
        else if (gameState == STATE_LEVEL_COMPLETE) advanceLevel();
        else if (gameState == STATE_GAME_OVER || gameState == STATE_VICTORY) changeGameState(STATE_MENU);
    }
    else if (key == 'p' || key == 'P')
    {
        if (gameState == STATE_PLAYING) changeGameState(STATE_PAUSED);
        else if (gameState == STATE_PAUSED) changeGameState(STATE_PLAYING);
    }
    else if (key == 'r' || key == 'R')
    {
        resetLevel(currentLevel);
        changeGameState(STATE_PLAYING);
    }
    else if (key == 27)
    {
        if (gameState == STATE_MENU) exit(0);
        else changeGameState(STATE_MENU);
    }
}


// =====================================================================
//  DEV PREVIEW (F1)
// =====================================================================
void devCameraMove()
{
    if (keys['j']) camX -= 8;
    if (keys['l']) camX += 8;
    if (keys['i']) camY += 8;
    if (keys['k']) camY -= 8;
    keepCameraInWorld();
}

void devKeys(unsigned char key)
{
    if (key == '1') { currentLevel = 1; resetLevel(1); }
    if (key == '2') { currentLevel = 2; resetLevel(2); }
    if (key == '3') { currentLevel = 3; resetLevel(3); }
    if (key == '0') water.level = 20;
}

void drawDevBar()
{
    char text[150];

    glColor3f(1.0f, 0.85f, 0.2f);
    sprintf(text, "DEV PREVIEW   level %d   camera (%d, %d)   water y = %d   skyBlend %.2f",
            currentLevel, (int)camX, (int)camY, (int)water.level, skyBlend);
    drawText(10, WIN_H - 20, text, GLUT_BITMAP_HELVETICA_12);
    drawText(10, WIN_H - 40, "J / L / I / K = move camera    1 / 2 / 3 = level    0 = reset water    F1 = exit dev",
             GLUT_BITMAP_HELVETICA_12);
}


// =====================================================================
//  GAME FLOW
// =====================================================================
void initGame()
{
    for (int i = 0; i < 256; i++)
    {
        keys[i] = false;
        specialKeys[i] = false;
    }
    player.lives = START_LIVES;
    player.score = 0;

    initEnvironment();
    loadHighScore();
    resetLevel(1);
    gameState = STATE_MENU;
}

// start a level again from the beginning
void resetLevel(int level)
{
    platformCount = 0;
    collectibleCount = 0;
    obstacleCount = 0;

    water.level = 20;
    water.speed = 0;
    water.wavePhase = 0;

    loadLevel(level);                      // Mim fills the level here

    usePlaceholder = (platformCount == 0);
    if (usePlaceholder) loadPlaceholderLevel();

    player.w = PLAYER_W;
    player.h = PLAYER_H;
    player.x = platforms[0].x + 40;        // start on the first roof
    player.y = platforms[0].y;
    player.vx = 0;
    player.vy = 0;
    player.onGround = true;
    player.facingRight = true;
    player.standingOn = 0;
    player.supplies = 0;
    player.invulnTimer = 0;
    player.walkPhase = 0;

    camX = 0;
    camY = 0;
    initPowerUps(level);
}

// ID: ANI-19
// change the scene: menu, playing, paused, level complete, game over, victory
void changeGameState(int s)
{
    int old = gameState;
    gameState = s;

    bool pausing = (old == STATE_PLAYING && s == STATE_PAUSED) ||
                   (old == STATE_PAUSED && s == STATE_PLAYING);
    if (!pausing) startFade();

    if (s == STATE_GAME_OVER || s == STATE_VICTORY) submitScore();
}

void startNewGame()
{
    player.lives = START_LIVES;
    player.score = 0;
    currentLevel = 1;
    resetLevel(1);
    changeGameState(STATE_PLAYING);
}

void advanceLevel()
{
    if (currentLevel < MAX_LEVEL)
    {
        currentLevel++;
        resetLevel(currentLevel);
        changeGameState(STATE_PLAYING);
    }
    else
    {
        changeGameState(STATE_VICTORY);
    }
}

// ID: ANI-20
// called every 16 ms: update everything, then redraw
void timerUpdate(int value)
{
    frameCounter++;

    // sky, rain and waves always move (also behind the menu)
    updateRain();
    updateClouds();
    animateWaves();
    updateSkyTransition();

    if (gameState == STATE_PLAYING)
    {
        updateMovingPlatforms();
        if (usePlaceholder) movePlaceholderRafts();

        if (devMode)
        {
            devCameraMove();
        }
        else
        {
            float oldY = player.y;
            updatePlayer();
            updateCollisions();
            if (useFallback) fallbackLanding(oldY);
            updatePlayerDamage();
            updatePowerUps();
            updateCombo();
        }

        // the flood rises by itself until Munni writes updateWater()
        float before = water.level;
        updateWater();
        if (water.level == before) water.level += water.speed;

        updateDebris();
        updateCollectibles();
        updateHelicopter();
        updatePowerLines();

        if (!devMode)
        {
            updateCamera();
            if (useFallback) fallbackCamera();
            detectGameEvents();
        }
    }

    updateParticles();
    updateScorePopups();
    updateLightning();
    updateFade();
    updateScreenShake();

    glutPostRedisplay();
    glutTimerFunc(FRAME_MS, timerUpdate, 0);
}


// =====================================================================
//  DRAWING
// =====================================================================
// drawing order agreed by the group (back to front)
void drawWorldScene()
{
    setScreenView();
    drawSky();
    drawSunMoon();
    drawSkyline();

    setWorldView();
    glPushMatrix();
    applyScreenShake();
    drawClouds();
    drawBuildings();
    drawPlatforms();
    drawMovingPlatforms();
    drawRooftopProps();
    drawRescuePad();
    drawHelicopter();
    drawSupplies();
    drawBuoys();
    drawPowerLines();
    drawDebris();
    drawPowerUps();
    if (usePlaceholder) drawPlaceholderLevel();
    if (!devMode)
    {
        drawPlayer();
        drawShieldBubble();
    }
    drawParticles();
    drawScorePopups();
    drawWater();
    drawWaves();
    glPopMatrix();

    setScreenView();
    drawRain();
    drawLightning();
    if (!devMode)
    {
        drawHUD();
        drawLives();
        drawFloodMeter();
        drawPowerUpBar();
        drawComboMeter();
    }
    drawMiniMap();

    if (usePlaceholder)
    {
        glColor3f(1.0f, 0.8f, 0.3f);
        drawText(250, 8, "[placeholder level: waiting for loadLevel() in levels.cpp]", GLUT_BITMAP_HELVETICA_12);
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    if (gameState == STATE_MENU)
    {
        setScreenView();
        drawMenuScreen();
    }
    else
    {
        drawWorldScene();
        setScreenView();
        if (gameState == STATE_PAUSED) drawPause();
        if (gameState == STATE_LEVEL_COMPLETE) drawLevelComplete();
        if (gameState == STATE_GAME_OVER) drawGameOver();
        if (gameState == STATE_VICTORY) drawVictory();
    }

    setScreenView();
    drawFade();
    if (devMode) drawDevBar();

    glutSwapBuffers();
}


// =====================================================================
//  KEYBOARD (save the key in keys[], then call Faisal's functions)
// =====================================================================
void keyPressed(unsigned char key, int x, int y)
{
    if (key >= 'A' && key <= 'Z') key = key + 32;     // capital -> small letter
    keys[key] = true;

    if (devMode) devKeys(key);
    else if (useFallback) fallbackKeys(key);

    keyboardDown(key, x, y);
}

void keyReleased(unsigned char key, int x, int y)
{
    if (key >= 'A' && key <= 'Z') key = key + 32;
    keys[key] = false;
    keyboardUp(key, x, y);
}

void specialPressed(int key, int x, int y)
{
    if (key == GLUT_KEY_F1)                            // dev preview on / off
    {
        devMode = !devMode;
        if (devMode) startNewGame();
        else changeGameState(STATE_MENU);
    }
    if (key < 256) specialKeys[key] = true;
    specialKeyDown(key, x, y);
}

void specialReleased(int key, int x, int y)
{
    if (key < 256) specialKeys[key] = false;
    specialKeyUp(key, x, y);
}


// =====================================================================
//  MAIN
// =====================================================================
void init()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_BLEND);                                 // allows see-through colours (glColor4f)
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIN_W, 0, WIN_H);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(100, 50);
    glutCreateWindow("Flood Escape: Last Rooftop");

    init();
    initGame();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyPressed);
    glutKeyboardUpFunc(keyReleased);
    glutSpecialFunc(specialPressed);
    glutSpecialUpFunc(specialReleased);
    glutMouseFunc(mouseClick);
    glutPassiveMotionFunc(mouseMotion);
    glutTimerFunc(FRAME_MS, timerUpdate, 0);

    glutMainLoop();
    return 0;
}
