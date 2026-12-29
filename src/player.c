#include "player.h"
#include <SDL3/SDL_log.h>
#include <math.h>
#include <stdlib.h>

static void updatePlayerMovement(Player *player, float delta_time);

// TODO some of these should be configurable
Player *newPlayer(void)
{
    Player *player = malloc(sizeof(*player)); // TODO Arena
    if (player == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, 
            "%s: Failed to allocate memory for player.", __func__);

        return NULL;
    }

    player->direction.x = 1;
    player->direction.y = 0;
    player->fov_deg = 60;
    player->position.x = 2;
    player->position.y = 2;
    player->movement_speed = 1.0f;
    player->action_flags = 0;

    return player;
}

/* 
    Camera plane: a segment perpendicular to player direction.
    
        tan(fov/2) = opp / adj
    =>  tan(fov/2) = (cam_width/2) / |player_dir|
    =>  cam_width  = 2 * tan(fov/2) * |player_dir|
    
    |player_dir| = 1 (unit vector), so cam_width = 2 * tan(fov/2).
    Direction: (dir.y, -dir.x) is dir rotated 90deg.
*/
Vec2f calcCameraPlane(const Player *player)
{
    Vec2f camera_plane;
    camera_plane.x = player->direction.y;
    camera_plane.y = -player->direction.x;

    float fov_tan = tan(DEG2RAD(player->fov_deg / 2.0f));
    vec2f_scale(&camera_plane, 2*fov_tan);

    return camera_plane;
}

float calcPlayerAngleRadians(const Player *player)
{
    float player_angle = atan2(player->direction.y, player->direction.x);
    if (player_angle < 0) player_angle += 2*PI;
    return player_angle;
}

float computePlayerAngleDegress(const Player *player)
{
    return RAD2DEG(calcPlayerAngleRadians(player));
}

void updatePlayerActionFlags(Player *player, Action action, bool state)
{
    if (state)
        player->action_flags |= action;
    else
        player->action_flags &= ~action;
}

void rotatePlayer(Player *player, float delta_yaw)
{
    float dir_x = player->direction.x;
    float dir_y = player->direction.y;
    float rad = -DEG2RAD(delta_yaw) * 0.2f; // TODO Replace with player settings

    player->direction.x = dir_x * cos(rad) - dir_y * sin(rad);
    player->direction.y = dir_x * sin(rad) + dir_y * cos(rad);
}

void updatePlayer(Player *player, float delta_time)
{
    updatePlayerMovement(player, delta_time);
}

static void updatePlayerMovement(Player *player, float delta_time)
{
    ActionFlags flags = player->action_flags;
    Vec2f left_dir = {-player->direction.y, player->direction.x};
    float velocity = player->movement_speed * delta_time;

    if (flags & ACTION_SPRINT)
    {
        velocity *= 2.5f;
    }

    if (flags & ACTION_MOVE_FORWARD)
    {
        player->position.x += player->direction.x * velocity;
        player->position.y += player->direction.y * velocity;
    }

    if (flags & ACTION_MOVE_BACKWARD)
    {
        player->position.x -= player->direction.x * velocity;
        player->position.y -= player->direction.y * velocity;
    }

    if (flags & ACTION_MOVE_LEFT)
    {
        player->position.x += left_dir.x * velocity;
        player->position.y += left_dir.y * velocity;
    }

    if (flags & ACTION_MOVE_RIGHT)
    {
        player->position.x -= left_dir.x * velocity;
        player->position.y -= left_dir.y * velocity;
    }
}