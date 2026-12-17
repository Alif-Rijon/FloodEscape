#include "common.h"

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
