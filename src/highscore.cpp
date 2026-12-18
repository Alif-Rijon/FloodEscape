#include "common.h"

// ID: SAVE-01
void loadHighScore()
{
    FILE* file = fopen("highscore.txt", "r");
    if (file == NULL)
    {
        highScore = 0;
        return;
    }

    if (fscanf(file, "%d", &highScore) != 1)
    {
        highScore = 0;
    }
    fclose(file);
}


// ID: SAVE-02
void saveHighScore()
{
    FILE* file = fopen("highscore.txt", "w");
    if (file == NULL)
    {
        return;
    }

    fprintf(file, "%d\n", highScore);
    fclose(file);
}


// ID: SAVE-03
void submitScore()
{
    if (player.score > highScore)
    {
        highScore = player.score;
        newHighScore = true;
        saveHighScore();
    }
    else
    {
        newHighScore = false;
    }
}
