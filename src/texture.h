#ifndef MG_TEXTURE_H
#define MG_TEXTURE_H

#include "color.h"
#include <stdbool.h>

typedef uint8_t TextureId;

enum
{
    TEX_ID_WALL,
    TEX_ID_FLOOR,
    TEX_ID_SKY,
    TEX_ID_FAUN,
    TEX_ID_COUNT
};

typedef struct
{
    int width, height, channels;
    ARGB32 *pixels;
} Texture;

Texture *newTexture(const char *filepath, TextureId id, int format);
void freeTextureTable(void);
ARGB32 getTexturePixel(TextureId id, int x, int y);
void getTextureDimensions(TextureId id, int *width, int *height);
Texture *getTexture(TextureId id);

#endif