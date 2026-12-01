#ifndef MG_GAME_H
#define MG_GAME_H

#include "map.h"
#include "player.h"

#define TILE_SIZE 32

typedef struct 
{
    Map *map;
    Player *player;
    
} GameState;

GameState *initGame(int map_w, int map_h);
void freeGameState(GameState *game_state);

#endif