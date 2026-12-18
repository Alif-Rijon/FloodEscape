/*
 * input.cpp  --  Owner: Faisal Ahmed Sany
 * Keyboard handling. main.cpp already fills keys[] and specialKeys[] before
 * calling these functions, so here you only handle the scene keys.
 * Write your code inside each function. Do not rename functions or change common.h.
 * Steps: Group Work Guide, Section 8.
 */
#include "common.h"

// ID: ANI-01
// Scene keys: Enter, P (pause), R (restart), Esc (menu / exit).
void keyboardDown(unsigned char key, int x, int y)
{

    if (key >= 'A' && key <= 'Z')
    {
        key = key + 32;
    }

    keys[key] = true;

    if (key == 13)
    {
        if (gameState == STATE_MENU)
        {
            startNewGame();
        }
        else if (gameState == STATE_LEVEL_COMPLETE)
        {
            advanceLevel();
        }
        else if (gameState == STATE_GAME_OVER || gameState == STATE_VICTORY)
        {
            changeGameState(STATE_MENU);
        }
    }


    if (key == 'p')
    {
        if (gameState == STATE_PLAYING)
        {
            changeGameState(STATE_PAUSED);
        }
        else if (gameState == STATE_PAUSED)
        {
            changeGameState(STATE_PLAYING);
        }
    }


    if (key == 'r')
    {
        if (gameState == STATE_PLAYING || gameState == STATE_GAME_OVER)
        {
            if (player.lives <= 0)
            {
                player.lives = START_LIVES;   // full lives again after game over
            }
            resetLevel(currentLevel);
            changeGameState(STATE_PLAYING);   // leave the game over screen
        }
    }

    if (key == 27)
    {
        if (gameState == STATE_PLAYING || gameState == STATE_PAUSED)
        {
            changeGameState(STATE_MENU);
        }
        else if (gameState == STATE_MENU)
        {
            exit(0);
        }
    }
}

// ID: ANI-02
// Key released.
void keyboardUp(unsigned char key, int x, int y)
{

    if (key >= 'A' && key <= 'Z')
    {
        key = key + 32;
    }

    keys[key] = false;
}

// ID: ANI-03
// Arrow key pressed.
void specialKeyDown(int key, int x, int y)
{
    if (key >= 0 && key < 256)
    {
        specialKeys[key] = true;
    }
}

// ID: ANI-03
// Arrow key released.
void specialKeyUp(int key, int x, int y)
{
    if (key >= 0 && key < 256)
    {
        specialKeys[key] = false;
    }
}
