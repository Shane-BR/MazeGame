#include "game.h"
#include <SDL3/SDL_log.h>
#include <stdlib.h>

static Player *initPlayer(void);

GameState *initGame(int map_w, int map_h)
{
    GameState *game_state = malloc(sizeof(*game_state)); // TODO Arena

    if (game_state == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, 
            "initGame: Failed to allocate memory for game state.");

        return NULL;
    }

    game_state->map = generateNewMap(map_w, map_h);
    game_state->player = initPlayer();

    return game_state;
}

void freeGameState(GameState *game_state)
{
    freeMap(game_state->map);
    free(game_state->player);
    free(game_state);
}

// TODO some of these should be configurable
static Player *initPlayer(void)
{
    Player *player = malloc(sizeof(*player)); // TODO Arena
    if (player == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, 
            "initGame: Failed to allocate memory for player.");

        return NULL;
    }

    player->height = 32;
    player->direction.x = 1;
    player->direction.y = 0;
    player->fov_deg = 60.0f;
    player->position.x = 2;
    player->position.y = 2;
    player->movement_speed = 0.01f;

    return player;
}