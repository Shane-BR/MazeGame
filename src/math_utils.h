#ifndef MG_MATH_UTILS_H
#define MG_MATH_UTILS_H

#include <math.h>
#include <stdbool.h>
#define PI 3.14159265358979323846
#define DEG2RAD(x) ((x)*(PI/180.0))
#define RAD2DEG(x) ((x)*(180.0/PI))

typedef struct 
{
    float x, y;
} Vec2f;

typedef struct 
{
    int x, y;
} Vec2i;

static inline void vec2f_scale (Vec2f *vec, float scalar)
{
    vec->x *= scalar; 
    vec->y *= scalar; 
}

static inline Vec2f vec2f_negate (Vec2f vec)
{
    Vec2f result;
    result.x = -vec.x; 
    result.y = -vec.y;
    return result; 
}

static inline Vec2i vec2i_negate (Vec2f vec)
{
    Vec2i result;
    result.x = -vec.x; 
    result.y = -vec.y;
    return result; 
}

static inline Vec2f vec2f_add(Vec2f a, Vec2f b)
{
    Vec2f result;
    result.x = a.x + b.x; 
    result.y = a.y + b.y; 
    return result;
}

static inline Vec2i vec2i_add(Vec2i a, Vec2i b)
{
    Vec2i result;
    result.x = a.x + b.x; 
    result.y = a.y + b.y; 
    return result;
}

static inline Vec2f vec2f_subtract(Vec2f a, Vec2f b)
{
    Vec2f result;
    result.x = a.x - b.x; 
    result.y = a.y - b.y; 
    return result;
}

static inline Vec2i vec2i_subtract(Vec2i a, Vec2i b)
{
    Vec2i result;
    result.x = a.x - b.x; 
    result.y = a.y - b.y; 
    return result;
}

static inline float vec2f_dot(Vec2f a, Vec2f b)
{
    return a.x * b.x + a.y * b.y;
}

static inline float vec2f_length_squared(Vec2f a)
{
    return vec2f_dot(a, a);
}

static inline float vec2f_length(Vec2f a)
{
    return sqrt(vec2f_length_squared(a));
}

// min <= val <= max
static inline bool in_closed_interval(int min, int max, int val)
{
    return val >= min && val <= max;
}

#endif