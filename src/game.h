#ifndef MG_GAME_H
#define MG_GAME_H

#include "map.h"
#include "player.h"

#define MAX_ENTITIES 16

typedef struct
{
    TextureId texture_id;
    Vec2f position;
} Entity;

typedef struct 
{
    int entities_count;
    Map *map;
    Player *player;
    Entity entities[MAX_ENTITIES];
} GameState;

GameState *initGame(int map_w, int map_h);
void freeGameState(GameState *game_state);

#endif