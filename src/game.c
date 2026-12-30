#include "game.h"
#include <SDL3/SDL_log.h>
#include <stdlib.h>

static void addEntity(GameState *game_state, Vec2f position, TextureId tex_id);

GameState *initGame(int map_w, int map_h)
{
    GameState *game_state = malloc(sizeof(*game_state)); // TODO Arena

    if (game_state == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, 
            "%s: Failed to allocate memory for game state.", __func__);

        return NULL;
    }

    game_state->map = generateNewMap(map_w, map_h);
    game_state->player = newPlayer();
    game_state->entities_count = 0;

    // TODO test
    addEntity(game_state, (Vec2f){4.5f, 4.5f}, TEX_ID_FAUN);
    addEntity(game_state, (Vec2f){6.5f, 5.5f}, TEX_ID_FAUN);
    addEntity(game_state, (Vec2f){5.5f, 5.5f}, TEX_ID_FAUN);

    return game_state;
}

void freeGameState(GameState *game_state)
{
    freeMap(game_state->map);
    free(game_state->player);
    free(game_state);
}

static void addEntity(GameState *game_state, Vec2f position, TextureId tex_id)
{
    game_state->entities[game_state->entities_count++] = (Entity) 
    {
        .position = position,
        .texture_id = tex_id
    };
}