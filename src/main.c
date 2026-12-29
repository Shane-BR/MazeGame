#define STB_IMAGE_IMPLEMENTATION

#include "game.h"
#include "render.h"
#include "stb_image.h"
#include "texture.h"
#include "window.h"

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_timer.h>

#define MAP_WIDTH 16
#define MAP_HEIGHT 16
#define TILE_SIZE 32

Window *window;
bool stop;

float delta_time;

// TODO MOVE!
GameState *game_state;
Action bindings[SDL_SCANCODE_COUNT];

void gameLogic(void);
void render(void);

int main(void)
{

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, 
                    "SDL_Init failed %s\n", SDL_GetError());
        return 1;
    }

    window = newWindow(1280, 720, "Maze Game");
    game_state = initGame(MAP_WIDTH, MAP_HEIGHT);

    stop = false;
    delta_time = 0;

    newTexture("../res/textures/brick_gray_0.png", TEX_ID_WALL, SDL_PIXELFORMAT_ARGB8888);
    newTexture("../res/textures/crystal_floor_0.png", TEX_ID_FLOOR, SDL_PIXELFORMAT_ARGB8888);
    newTexture("../res/textures/sky.png", TEX_ID_SKY, SDL_PIXELFORMAT_ARGB8888);
    newTexture("../res/textures/faun.png", TEX_ID_FAUN, SDL_PIXELFORMAT_ARGB8888);

    bindings[SDL_SCANCODE_W] = ACTION_MOVE_FORWARD;
    bindings[SDL_SCANCODE_S] = ACTION_MOVE_BACKWARD;
    bindings[SDL_SCANCODE_A] = ACTION_MOVE_LEFT;
    bindings[SDL_SCANCODE_D] = ACTION_MOVE_RIGHT;
    bindings[SDL_SCANCODE_LSHIFT] = ACTION_SPRINT;

    while (!stop)
    {
        gameLogic();
        render();
    }

    freeTextureTable();
    freeWindow(window);
    freeGameState(game_state);
    SDL_Quit();
    return 0;
}

void render(void)
{

    draw_frame(window, game_state);

    updateWindow(window);
}

void gameLogic(void)
{
    static uint64_t last_ticks = 0;

    uint64_t now = SDL_GetTicks();
    SDL_Event e;
    Player *player = game_state->player;

    delta_time = (now - last_ticks) / 1000.0f;
    last_ticks = now;

    while (SDL_PollEvent(&e))
    {
        if (e.type == SDL_EVENT_QUIT)
        {
            stop = true;
            return;
        }

        if (e.type == SDL_EVENT_KEY_DOWN) 
        {
            updatePlayerActionFlags(player, bindings[e.key.scancode], true);
        }

        if (e.type == SDL_EVENT_KEY_UP) 
        {
            updatePlayerActionFlags(player, bindings[e.key.scancode], false);
        }

        if (e.type == SDL_EVENT_MOUSE_MOTION)
        {
            rotatePlayer(player, e.motion.xrel);
        }
    }

    updatePlayer(player, delta_time);
}