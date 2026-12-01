#ifndef MG_MAP_H
#define MG_MAP_H

#include "math_utils.h"
#include "texture.h"

typedef uint8_t TileType;

enum
{
    TILE_SOLID_WALL,
    TILE_PASSABLE_WALL,
    TILE_FLOOR
};

typedef struct 
{
    TextureId texture_id;
    TileType tile_type;
} Tile;

typedef struct 
{
    int width, height;
    Tile *tiles;
} Map;

static inline Tile *getMapTile(Map *map, Vec2i at)
{
    return &map->tiles[at.x + at.y*map->width];
}

Map *generateNewMap(int width, int height);
void freeMap(Map *map);
bool inMapBounds(Map *map, Vec2i at);

#endif