/*
 * physics.cpp  --  Owner: Faisal Ahmed Sany
 * Collision detection: platforms, rafts, supplies, buoys, hazards, drowning, rescue.
 * Write your code inside the function. Do not rename it or change common.h.
 * Steps: Group Work Guide, Section 8 Step 2.
 */
#include "common.h"

// ID: ANI-07
// AABB collisions with rectsOverlap() from common.h.
void updateCollisions()
{

    if (gameState != STATE_PLAYING)
    {
        return;
    }

    float prevBottom = player.y - player.vy;

    for (int i = 0; i < platformCount; i++)
    {
        Platform &p = platforms[i];


        bool overX = (player.x + player.w > p.x) && (player.x < p.x + p.w);

        if (player.vy <= 0 && overX && prevBottom >= p.y - 1.0f && player.y <= p.y)
        {
            player.y = p.y;
            player.vy = 0;
            player.onGround = true;
            player.standingOn = i;
        }
    }

    if (player.standingOn >= 0 && platforms[player.standingOn].moving)
    {
        Platform &raft = platforms[player.standingOn];
        player.x += raft.speed * raft.dir;
    }

    for (int i = 0; i < collectibleCount; i++)
    {
        Collectible &c = collectibles[i];

        if (c.taken)
        {
            continue;
        }


        if (rectsOverlap(player.x, player.y, player.w, player.h, c.x, c.y, 24, 24))
        {
            c.taken = true;

            if (c.type == COLL_SUPPLY)
            {
                player.supplies++;
                player.score += registerPickup(100);
            }
            else
            {

                player.score += registerPickup(250);
            }
        }
    }

    for (int i = 0; i < obstacleCount; i++)
    {
        Obstacle &o = obstacles[i];

        if (rectsOverlap(player.x, player.y, player.w, player.h, o.x, o.y, o.w, o.h))
        {

            if (player.invulnTimer == 0 && shieldTimer == 0)
            {
                player.lives--;
                player.invulnTimer = 90;
                player.vy = 8;

                if (player.lives <= 0)
                {
                    changeGameState(STATE_GAME_OVER);
                    return;
                }
            }
        }
    }

    if (water.level > player.y + player.h * 0.5f || player.y < -50)
    {
        changeGameState(STATE_GAME_OVER);
        return;
    }

    if (rectsOverlap(player.x, player.y, player.w, player.h,
                     goalZone.x, goalZone.y, goalZone.w, goalZone.h))
    {
        if (player.supplies >= suppliesRequired)
        {
            heli.landed = true;
            player.score += 500;
            changeGameState(STATE_LEVEL_COMPLETE);
        }
    }
}
