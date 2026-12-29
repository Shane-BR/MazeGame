#include "render.h"
#include "texture.h"

#include <SDL3/SDL_log.h>
#include <math.h>
#include <stdlib.h>

typedef struct 
{
    TextureId tex_id;

    int16_t tex_x_offset;
    int16_t start_row;
    int16_t end_row;

    float tex_y_step;
    float perp_distance;
} WallSlice;

static const WallSlice EMPTY_SLICE = { .start_row = 0, .end_row = 0, .perp_distance = INFINITY};
static WallSlice *slices = NULL;
static float *floor_distances = NULL;
static float entity_distances[MAX_ENTITIES];
static int entity_order[MAX_ENTITIES];

static inline bool is_empty_wall_slice(const WallSlice *slice)
{
    return slice->end_row == slice->start_row;
}

static void store_wall_hit(const Window *window, const GameState *g_state, 
    const Vec2f cam_plane, int column);

static ARGB32 calcSkyPixel(Window *window, float player_fov_ratio, float player_angle_ratio,
    int x, int y, int sky_texture_width, int sky_texture_height);

static ARGB32 calcFloorPixel(TextureId tex_id, Vec2f floor_pos, Vec2i grid_floor_pos);
static void init_tables(const Window *window, const GameState *g_state, Vec2f cam_plane);
static void draw_entities(Window *window, const GameState *g_state, Vec2f cam_plane);

void draw_frame(Window *window, const GameState *g_state)
{

    Player *player = g_state->player;
    Vec2f cam_plane = calcCameraPlane(player);

    int sky_width, sky_height;
    int horizon = window->height / 2;
    float player_angle = calcPlayerAngleRadians(player);
    float player_angle_ratio = player_angle / (2*PI);
    float player_fov_ratio = player->fov_deg / 360.0f;


    getTextureDimensions(TEX_ID_SKY, &sky_width, &sky_height);

    init_tables(window, g_state, cam_plane);

    Vec2f leftmost_ray = 
    {
        player->direction.x - cam_plane.x,  
        player->direction.y - cam_plane.y
    };

    Vec2f rightmost_ray = 
    {
        player->direction.x + cam_plane.x,  
        player->direction.y + cam_plane.y
    };

    for (int y = 0; y < window->height; y++)
    {
        // Floorcast
        float floor_distance = floor_distances[y];
        bool draw_skybox = y < horizon;

        Vec2f floor_step = 
        {
            floor_distance * (rightmost_ray.x - leftmost_ray.x) / window->width,
            floor_distance * (rightmost_ray.y - leftmost_ray.y) / window->width
        };

        Vec2f floor_pos = 
        {
            player->position.x + floor_distance * leftmost_ray.x,
            player->position.y + floor_distance * leftmost_ray.y
        };
            
        for (int x = 0; x < window->width; x++)
        {
            // Draw pixels
            // If column has wall slice AND within range of wall slice
            ARGB32 color = 0x0;
            if (!is_empty_wall_slice(&slices[x]) && 
                in_closed_interval(slices[x].start_row, slices[x].end_row, y))
            {
                int tex_y = (y - slices[x].start_row) * slices[x].tex_y_step;
                color = getTexturePixel(slices[x].tex_id, slices[x].tex_x_offset, tex_y);
            }
            else if (draw_skybox)
            {
                color = calcSkyPixel(window, player_fov_ratio, player_angle_ratio, x, y, sky_width, sky_height);
            }
            else 
            {
                Vec2i grid_floor_pos = {(int)floor_pos.x, (int)floor_pos.y};
                if (inMapBounds(g_state->map, grid_floor_pos))
                {
                    TextureId tex_id = getMapTile(g_state->map, grid_floor_pos)->texture_id;
                    color = calcFloorPixel(tex_id, floor_pos, grid_floor_pos);
                }
            }

            putPixel(window, color, x, y);
            floor_pos.x += floor_step.x;
            floor_pos.y += floor_step.y;
        }
    }

    draw_entities(window, g_state, cam_plane);
}

static void store_wall_hit(const Window *window, const GameState *g_state, 
    const Vec2f cam_plane, int column)
{
    float cam_ratio_x = 2 * (column / (float)window->width) - 1;
    Vec2i cur_map_pos = {(int)g_state->player->position.x, (int)g_state->player->position.y};

    float next_hor_dist;
    float next_vert_dist;

    Vec2f ray_dir = 
    {
        g_state->player->direction.x + cam_plane.x * cam_ratio_x,
        g_state->player->direction.y + cam_plane.y * cam_ratio_x
    };

    float delta_hor_dist = fabs(1 / ray_dir.x);
    float delta_vert_dist = fabs(1 / ray_dir.y);
    float perp_wall_dist;

    Vec2i step;

    bool hit = false;
    bool horizontal_intersection;

    if (ray_dir.x < 0)
    {
        step.x = -1;
        next_hor_dist = (g_state->player->position.x - cur_map_pos.x) * delta_hor_dist;
    }
    else 
    {
        step.x = 1;
        next_hor_dist = (cur_map_pos.x + 1 - g_state->player->position.x) * delta_hor_dist;
    }

    if (ray_dir.y < 0)
    {
        step.y = -1;
        next_vert_dist = (g_state->player->position.y - cur_map_pos.y) * delta_vert_dist;
    }
    else 
    {
        step.y = 1;
        next_vert_dist = (cur_map_pos.y + 1 - g_state->player->position.y) * delta_vert_dist;
    }

    TextureId tex_id;
    while (!hit)
    {
        if (next_hor_dist < next_vert_dist)
        {
            next_hor_dist += delta_hor_dist;
            cur_map_pos.x += step.x;
            horizontal_intersection = true;
        }
        else 
        {
            next_vert_dist += delta_vert_dist;
            cur_map_pos.y += step.y;
            horizontal_intersection = false;
        }

        if (cur_map_pos.x < 0 || cur_map_pos.x >= g_state->map->width || 
            cur_map_pos.y < 0 || cur_map_pos.y >= g_state->map->height)
        {
            break;
        }

        Tile *tile = getMapTile(g_state->map, cur_map_pos);
        if (tile->tile_type == TILE_SOLID_WALL) 
        {
            hit = true;
            tex_id = tile->texture_id;
        }
    }

    if (hit == false)
    {
        slices[column] = EMPTY_SLICE;
        return;
    }

    // Get distance to camera plane by stepping back
    if (horizontal_intersection)
    {
        perp_wall_dist = next_hor_dist - delta_hor_dist;
    }
    else 
    {
        perp_wall_dist = next_vert_dist - delta_vert_dist;
    }

    int window_centre = window->height / 2;
    int line_height = (int)(window->height / perp_wall_dist);

    int16_t draw_start = window_centre - (line_height / 2);
    int16_t draw_end = window_centre + (line_height / 2);

    float wall_x;

    if (!horizontal_intersection)
    {
        wall_x = g_state->player->position.x + perp_wall_dist * ray_dir.x;
    }
    else 
    {
        wall_x = g_state->player->position.y + perp_wall_dist * ray_dir.y;
    }

    // How far along tile
    wall_x -= floor(wall_x);

    int tex_width, tex_height;
    getTextureDimensions(tex_id, &tex_width, &tex_height);

    int16_t texture_xoffset = (int16_t)(wall_x * tex_width);
    
    if (horizontal_intersection && ray_dir.x > 0) 
    {
        texture_xoffset = tex_width - texture_xoffset - 1;
    }
    if (!horizontal_intersection && ray_dir.y < 0) 
    {
        texture_xoffset = tex_width - texture_xoffset - 1;
    }

    // Make entry
    float step_y = ((float)tex_height-1)/(line_height);
    WallSlice slice =
    {
        .tex_id = tex_id,
        .tex_x_offset = texture_xoffset,
        .tex_y_step = step_y,
        .start_row = draw_start,
        .end_row = draw_end,
        .perp_distance = perp_wall_dist
    };

    slices[column] = slice;

}

static ARGB32 calcSkyPixel(Window *window, float player_fov_ratio, float player_angle_ratio,
    int x, int y, int sky_texture_width, int sky_texture_height)
{
    // FIXME Magic number
    ARGB32 color;
    float scaled_x = ((float)x/window->width) * player_fov_ratio * 2;
    float u = scaled_x - player_angle_ratio;

    int tex_x = (sky_texture_width-1) * u;
    
    if (tex_x < 0) tex_x = tex_x + sky_texture_width;
    if (tex_x >= sky_texture_width) tex_x = tex_x - sky_texture_width;

    int tex_y = (sky_texture_height-1) * ((float)y/window->height);

    color = getTexturePixel(TEX_ID_SKY, tex_x, tex_y);
    return color;
}

static ARGB32 calcFloorPixel(TextureId tex_id, Vec2f floor_pos, Vec2i grid_floor_pos)
{
    ARGB32 color;
    int floor_tex_width, floor_tex_height;
    getTextureDimensions(tex_id, &floor_tex_width, &floor_tex_height);

    int tex_x = (int)(floor_tex_width * 
        (floor_pos.x - grid_floor_pos.x)) & (floor_tex_width - 1);
    int tex_y = (int)(floor_tex_height * 
        (floor_pos.y - grid_floor_pos.y)) & (floor_tex_height - 1);

    color = getTexturePixel(tex_id, tex_x, tex_y);
    return color;
}

static void init_tables(const Window *window, const GameState *g_state, const Vec2f cam_plane)
{
    if (slices == NULL)
    {
        slices = malloc(sizeof(*slices)* (size_t)window->width); // TODO Arena?

        if (slices == NULL)
        {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, \
                "%s: Failed to allocate memory for wall slices tables", __func__);
            return;
        }
    }

    for (int x = 0; x < window->width; x++) 
    {
        store_wall_hit(window, g_state, cam_plane, x);
    }  

    if (floor_distances == NULL)
    {
        floor_distances = malloc(sizeof(*slices)*window->height); // TODO Arena?

        if (slices == NULL)
        {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, \
                "%s: Failed to allocate memory for floor distances table", __func__);
            return;
        }

        // TODO change when resizing
        for (int y = 0; y < window->height; y++)
        {
            float vert_pos = window->height / 2.0f;
            int low_point = y - vert_pos;
            float floor_distance = vert_pos / low_point;

            floor_distances[y] = floor_distance;
        }
    } 
}

static void draw_entities(Window *window, const GameState *g_state, Vec2f cam_plane)
{
    Vec2f player_dir = g_state->player->direction;
    Vec2f player_pos = g_state->player->position;

    for (int i = 0; i < g_state->entities_count; i++)
    {
        Vec2f diff = vec2f_subtract(player_pos, g_state->entities[i].position);
        
        entity_distances[i] = vec2f_length_squared(diff);

        // Init order
        entity_order[i] = i;
    }

    // Sort entity order by distance to player
    for (int i = 0; i < g_state->entities_count-1; i++)
    {
        bool swapped = false;
        for (int j = 0; j < g_state->entities_count-i-1; j++)
        {
            int k = entity_order[j];
            if (entity_distances[k] < entity_distances[k+1])
            {
                entity_order[j] = entity_order[j+1];
                entity_order[j+1] = k;
                swapped = true;
            }
        }

        if (!swapped) break;
    }

    for (int i = 0; i < g_state->entities_count; i++)
    {
        // Get projected transform of sprites
        Vec2f sprite_pos_rel = vec2f_subtract(g_state->entities[i].position, player_pos);
        float inv_det = 1.0f / 
            (cam_plane.x * player_dir.y - player_dir.x * cam_plane.y);
        
        Vec2f sprite_transform = 
        {
            inv_det * (player_dir.y * sprite_pos_rel.x - player_dir.x * sprite_pos_rel.y),
            inv_det * (-cam_plane.y * sprite_pos_rel.x + cam_plane.x * sprite_pos_rel.y)
        };

        int sprite_screen_x = (int)((window->width / 2.0f) * (1 + sprite_transform.x / sprite_transform.y));
        int sprite_screen_width = abs((int)(window->height / sprite_transform.y));
        int sprite_screen_height = abs((int)(window->height / sprite_transform.y));
        int half_sprite_width = sprite_screen_width / 2;
        int half_sprite_height = sprite_screen_height / 2;

        Vec2i draw_start_px = 
        {
            -half_sprite_width + sprite_screen_x,
            -half_sprite_height + window->height / 2
        };

        if (draw_start_px.x < 0) draw_start_px.x = 0;
        if (draw_start_px.y < 0) draw_start_px.y = 0;

        Vec2i draw_end_px = 
        {
            half_sprite_width + sprite_screen_x,
            half_sprite_height + window->height / 2
        };

        if (draw_end_px.x >= window->width) draw_end_px.x = window->width - 1;
        if (draw_end_px.y >= window->height) draw_end_px.y = window->height - 1;

        // Draw
        int tex_width, tex_height;
        TextureId tex_id = g_state->entities[i].texture_id;
        getTextureDimensions(tex_id, &tex_width, &tex_height);
        for (int y = draw_start_px.y; y < draw_end_px.x; y++)
        {
            // Avoid float
            int d = y * 256 - window->height * 128 + sprite_screen_height * 128;
            Vec2i tex_sample_px;
            tex_sample_px.y = ((d * tex_height) / sprite_screen_height) / 256;

            for (int x = draw_start_px.x; x < draw_end_px.x; x++)
            {
                tex_sample_px.x = (int)(256 * (x  - (-half_sprite_width + sprite_screen_x)) 
                    * tex_width / sprite_screen_width) / 256;

                if (sprite_transform.y <= 0 || x <= 0 || x >= window->width 
                        || sprite_transform.y >= slices[x].perp_distance)
                {
                    continue;
                }

                // TODO fix
                if (tex_sample_px.x >= tex_width || tex_sample_px.y >= tex_height
                    || tex_sample_px.x < 0 || tex_sample_px.y < 0 
                    || x >= window->width || y >= window->height 
                    || x < 0 || y < 0)
                {
                    // SDL_Log("%i, %i", tex_sample_px.x, tex_sample_px.y);
                    // SDL_Log("%i, %i", tex_width, tex_height);
                    continue;
                }

                ARGB32 color = getTexturePixel(tex_id, tex_sample_px.x, tex_sample_px.y);
                if (color & 0x00FFFFFF) putPixel(window, color, x, y);
            }
        }
    }
}