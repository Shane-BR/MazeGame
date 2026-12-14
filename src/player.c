#include "player.h"
#include <math.h>


/* 
    Camera plane: a segment perpendicular to player direction.
    
        tan(fov/2) = opp / adj
    =>  tan(fov/2) = (cam_width/2) / |player_dir|
    =>  cam_width  = 2 * tan(fov/2) * |player_dir|
    
    |player_dir| = 1 (unit vector), so cam_width = 2 * tan(fov/2).
    Direction: (dir.y, -dir.x) is dir rotated 90deg.
*/
Vec2f computeCameraPlane(Player *player)
{
    Vec2f camera_plane;
    camera_plane.x = player->direction.y;
    camera_plane.y = -player->direction.x;

    float fov_tan = tan(DEG2RAD(player->fov_deg / 2.0f));
    vec2f_scale(&camera_plane, 2*fov_tan);

    return camera_plane;
}

float computePlayerAngleRadians(Player *player)
{
    float player_angle = atan2(player->direction.y, player->direction.x);
    if (player_angle < 0) player_angle += 2*PI;
    return player_angle;
}

float computePlayerAngleDegress(Player *player)
{
    return RAD2DEG(computePlayerAngleRadians(player));
}