#ifndef MG_PLAYER_H
#define MG_PLAYER_H

#include "math_utils.h"
#include <stdbool.h>
#include <stdint.h>

typedef uint32_t ActionFlags;

typedef enum 
{
    ACTION_NONE             = 0,
    ACTION_MOVE_FORWARD     = 1,
    ACTION_MOVE_BACKWARD    = 1 << 1,
    ACTION_MOVE_LEFT        = 1 << 2,
    ACTION_MOVE_RIGHT       = 1 << 3,
    ACTION_SPRINT       = 1 << 4,
} Action;

typedef struct 
{
    float fov_deg;
    float movement_speed;
    ActionFlags action_flags;
    Vec2f position, direction;
}
Player;

Player *createPlayer(void);
Vec2f calcCameraPlane(const Player *player);
float calcPlayerAngleRadians(const Player *player);
float calcPlayerAngleDegrees(const Player *player);
void updatePlayerActionFlags(Player *player, Action flags, bool state);
void rotatePlayer(Player *player, float delta_yaw);
void updatePlayer(Player *player, float delta_time);

#endif