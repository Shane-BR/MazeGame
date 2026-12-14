#include "game.h"
#include <SDL3/SDL_log.h>
#include <stdlib.h>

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
    game_state->player = createPlayer();

    return game_state;
}

void freeGameState(GameState *game_state)
{
    freeMap(game_state->map);
    free(game_state->player);
    free(game_state);
}