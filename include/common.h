// common.h - shared constants, structs, global variables and functions of Flood Escape

#ifndef COMMON_H
#define COMMON_H

#include <GL/glut.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>

// Window and world (origin = bottom-left)
#define WIN_W     800
#define WIN_H     600
#define WORLD_W   3200
#define WORLD_H   1000
#define FRAME_MS  16

// Physics
#define GRAVITY        -0.55f
#define JUMP_SPEED     12.5f
#define MOVE_SPEED     4.5f
#define MAX_FALL_SPEED -14.0f
#define MAX_LEVEL      3
#define PLAYER_W       28.0f
#define PLAYER_H       44.0f
#define START_LIVES    3

// Game states
#define STATE_MENU            0
#define STATE_PLAYING         1
#define STATE_PAUSED          2
#define STATE_LEVEL_COMPLETE  3
#define STATE_GAME_OVER       4
#define STATE_VICTORY         5

// Array sizes
#define MAX_PLATFORMS     30
#define MAX_COLLECTIBLES  30
#define MAX_OBSTACLES     20
#define MAX_RAIN          300
#define MAX_CLOUDS        10
#define MAX_POWERUPS      10

// Structs
struct Rect
{
    float x, y, w, h;
};

struct Player
{
    float x, y;
    float w, h;
    float vx, vy;
    bool  onGround;
    bool  facingRight;
    int   standingOn;
    int   lives;
    int   supplies;
    int   score;
    int   invulnTimer;
    float walkPhase;
};

struct Platform
{
    float x;
    float y;
    float w;
    bool  moving;
    float minX, maxX;
    float speed;
    int   dir;
};

#define COLL_SUPPLY  0
#define COLL_BUOY    1
struct Collectible
{
    float x, y;
    int   type;
    bool  taken;
    float phase;
};

#define OBST_DEBRIS     0
#define OBST_POWERLINE  1
struct Obstacle
{
    float x, y, w, h;
    int   type;
    float vx;
    float phase;
};

struct Water      { float level, speed, wavePhase; };
struct RainDrop   { float x, y, len, speed; };
struct Cloud      { float x, y, scale, speed; };
struct Helicopter { float x, y, rotor, bob; bool landed; };

#define PU_SHIELD  0
#define PU_SPEED   1
#define PU_JUMP    2
struct PowerUp
{
    float x, y;
    int   type;
    bool  taken;
    float phase;
};

// Global variables (created in main.cpp, extern lets every file use them)
extern int   gameState;
extern int   currentLevel;
extern int   suppliesRequired;
extern int   frameCounter;
extern bool  keys[256];
extern bool  specialKeys[256];
extern int   mouseX, mouseY;
extern float camX, camY;
extern float skyBlend;
extern int   highScore;
extern bool  newHighScore;

extern Player     player;
extern Water      water;
extern Helicopter heli;
extern Rect       goalZone;

extern Platform    platforms[MAX_PLATFORMS];        extern int platformCount;
extern Collectible collectibles[MAX_COLLECTIBLES];  extern int collectibleCount;
extern Obstacle    obstacles[MAX_OBSTACLES];        extern int obstacleCount;
extern RainDrop    raindrops[MAX_RAIN];             extern int rainCount;
extern Cloud       clouds[MAX_CLOUDS];              extern int cloudCount;

// Power-up variables (created in powerups.cpp)
extern PowerUp powerups[MAX_POWERUPS];              extern int powerUpCount;
extern float   speedMult, jumpMult;
extern int     shieldTimer, speedTimer, jumpTimer;
extern int     comboCount, comboTimer;

// algorithms.cpp (Rijon)
void ddaLine(float x1, float y1, float x2, float y2);
void bresenhamLine(int x1, int y1, int x2, int y2);
void midpointCircle(int cx, int cy, int r);
void filledMidpointCircle(int cx, int cy, int r);
void drawRect(float x, float y, float w, float h);
void drawText(float x, float y, const char* s, void* font);
bool rectsOverlap(float ax, float ay, float aw, float ah,
                  float bx, float by, float bw, float bh);

// main.cpp (Rijon)
void initGame();
void resetLevel(int level);
void changeGameState(int s);
void startNewGame();
void advanceLevel();
void timerUpdate(int value);

// screens.cpp (Rijon)
void drawMenuScreen();
void drawStormBackdrop();
void drawLevelComplete();
void drawGameOver();
void drawVictory();
void drawPause();
void mouseClick(int button, int state, int x, int y);
void mouseMotion(int x, int y);
void setInstructionsVisible(bool v);

// player.cpp (Rijon)
void drawPlayer();
void updatePlayer();
void updatePlayerDamage();

// effects.cpp (Rijon)
#define PART_SPARKLE   0
#define PART_DUST      1
#define PART_SPLASH    2
#define PART_CONFETTI  3
void spawnParticles(float x, float y, int type, int count);
void addScorePopup(float x, float y, const char* text);
void triggerShake(int frames, float magnitude);
void startFade();
void applyScreenShake();
void drawParticles();
void drawScorePopups();
void drawLightning();
void drawMiniMap();
void drawFade();
void updateParticles();
void updateScorePopups();
void updateLightning();
void updateFade();
void updateScreenShake();
void detectGameEvents();

// highscore.cpp (Rijon)
void loadHighScore();
void saveHighScore();
void submitScore();

// input.cpp (Faisal)
void keyboardDown(unsigned char key, int x, int y);
void keyboardUp(unsigned char key, int x, int y);
void specialKeyDown(int key, int x, int y);
void specialKeyUp(int key, int x, int y);

// physics.cpp (Faisal)
void updateCollisions();

// camera.cpp (Faisal)
void updateCamera();
void applyWorldCamera();
void applyScreenCamera();

// hud.cpp (Faisal)
void drawHUD();
void drawLives();
void drawFloodMeter();

// powerups.cpp (Faisal)
void initPowerUps(int level);
int  registerPickup(int basePoints);
void drawPowerUps();
void drawShieldBubble();
void drawPowerUpBar();
void drawComboMeter();
void updatePowerUps();
void updateCombo();

// environment.cpp (Munni)
void initEnvironment();
void drawSky();
void drawSunMoon();
void drawClouds();
void drawSkyline();
void drawBuildings();
void drawRooftopProps();
void drawWater();
void drawWaves();
void drawRain();
void updateWater();
void animateWaves();
void updateClouds();
void updateRain();
void updateSkyTransition();

// levels.cpp (Mim)
void loadLevel(int level);
void drawPlatforms();
void drawMovingPlatforms();
void updateMovingPlatforms();

// objects.cpp (Mim)
void drawSupplies();
void drawBuoys();
void drawDebris();
void drawPowerLines();
void drawHelicopter();
void drawRescuePad();
void updateDebris();
void updateCollectibles();
void updateHelicopter();
void updatePowerLines();

#endif
