#include "texture.h"
#include "stb_image.h"
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_surface.h>
#include <stdlib.h>

typedef struct
{
    Texture *textures[TEX_ID_COUNT];
} TextureTable;

TextureTable table;

static void freeTexture(TextureId id);

Texture *createTexture(const char *filepath, TextureId id, int format)
{
    Texture *texture = malloc(sizeof(*texture)); // TODO Arena

    if (texture == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, 
                    "createTexture: Failed to allocate memory for texture struct at %s", filepath);
        return NULL;
    }

    ARGB32 *data = (ARGB32 *)stbi_load(filepath, 
        &texture->width, &texture->height, &texture->channels, STBI_rgb_alpha);

    if (data == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "createTexture: stb_image failed to load texture.");
        return NULL;
    }

    texture->pixels = malloc(sizeof(*texture->pixels)*texture->width*texture->height); // TODO Arena

    if (texture->pixels == NULL)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, 
                    "createTexture: Failed to allocate memory for texture pixels %s", filepath);
        return NULL;
    }

    int src_pitch = texture->width * SDL_BYTESPERPIXEL(SDL_PIXELFORMAT_RGBA32);
    int dst_pitch = texture->width * SDL_BYTESPERPIXEL(format);

    SDL_ConvertPixels(texture->width, texture->height, SDL_PIXELFORMAT_RGBA32, 
        data, src_pitch, format, texture->pixels, dst_pitch);

    stbi_image_free(data);

    table.textures[id] = texture;

    return texture;
}

void freeTextureTable(void)
{
    for (int id = 0; id < TEX_ID_COUNT; id++)
    {
        freeTexture(id);
    }
}

ARGB32 getTexturePixel(TextureId id, int x, int y)
{
    Texture *texture = getTexture(id);
    return texture->pixels[x + y*texture->width];
}

void getTextureDimensions(TextureId id, int *width, int *height)
{
    Texture *texture = getTexture(id);
    *width = texture->width;
    *height = texture->height;
}

Texture *getTexture(TextureId id)
{
    return table.textures[id];
}

static void freeTexture(TextureId id)
{
    Texture *texture = getTexture(id);

    if (texture == NULL)
        return;

    free(texture->pixels);
    free(texture);
}