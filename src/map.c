#include "map.h"
#include <SDL3/SDL_log.h>
#include <stdlib.h>
#include <time.h>

static void generateMaze(Map *map, Vec2i from);

Map *generateNewMap(int width, int height)
{
    Map *map = malloc(sizeof(*map)); // TODO Arena
    if (map == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, 
            "generateNewMap: Failed to allocate memory for game map.");

        return NULL;
    }

    map->width = width;
    map->height = height;

    map->tiles = malloc(sizeof(*map->tiles)*map->width*map->height);

    if (map->tiles == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, 
            "generateNewMap: Failed to allocate memory for map tiles array.");

        return NULL;
    }

    // Init all as default walls
    for (int i = 0; i < width*height; i++)
    {
        Tile *t = &map->tiles[i];
        t->tile_type = TILE_SOLID_WALL;
        t->texture_id = TEX_WALL; // FIXME prob don't set this here
    }

    srand((unsigned)time(NULL)); // TODO move this to a file that handles random stuff
    Vec2i origin = { map->width / 2, map->height / 2 };
    

    generateMaze(map, origin);

    return map;
}

void freeMap(Map *map)
{
    free(map->tiles);
    free(map);
}

bool inMapBounds(Map *map, Vec2i at)
{
    return  at.x >= 0 && at.x < map->width &&
            at.y >= 0 && at.y < map->height;
}

static void generateMaze(Map *map, Vec2i from)
{
    const int dir_count = 4;
    Vec2i directions[dir_count];
    directions[0] = (Vec2i){1, 0};
    directions[1] = (Vec2i){-1, 0};
    directions[2] = (Vec2i){0, 1};
    directions[3] = (Vec2i){0, -1};

    int frontier_sz = 0;
    Vec2i frontier[map->height*map->width];

    frontier[frontier_sz++] = from;

    while (frontier_sz > 0)
    {
        int rand_index = rand() % frontier_sz;
        int num_neighbor_floors = 0;
        int num_neighbor_walls = 0;
        Vec2i neighbor_walls[dir_count];
        Vec2i tile_pos = frontier[rand_index];
        Tile *tile = getMapTile(map, tile_pos);


        for (int i = 0; i < dir_count; i++)
        {
            Vec2i n = directions[i];
            vec2i_add(tile_pos, directions[i], &n);

            if (!inMapBounds(map, n))
                continue;

            if (getMapTile(map, n)->tile_type == TILE_FLOOR)
            {
                num_neighbor_floors++;
            }
            else 
            {
                neighbor_walls[num_neighbor_walls++] = n;
            }
        }  
        
        if (num_neighbor_floors < 2)
        {
            tile->tile_type = TILE_FLOOR;
            tile->texture_id = TEX_FLOOR;

            // Add neighbors to list
            for (int i = 0; i < num_neighbor_walls; i++)
            {
                frontier[frontier_sz++] = neighbor_walls[i];
            }
        }

        // Remove current tile from list
        frontier[rand_index] = frontier[frontier_sz-1];
        frontier[frontier_sz-1] = tile_pos;
        frontier_sz--;
    }
}