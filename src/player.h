#ifndef MG_PLAYER_H
#define MG_PLAYER_H

#include "math_utils.h"
#include <stdint.h>

typedef struct 
{
    float fov_deg;
    float movement_speed;
    Vec2f position, direction;
}
Player;

Vec2f computeCameraPlane(Player *player);
float computePlayerAngleRadians(Player *player);
float computePlayerAngleDegrees(Player *player);

#endif