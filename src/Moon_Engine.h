#ifndef MOON_ENGINE_H
#define MOON_ENGINE_H

#include <stdio.h>
#include "raylib.h"
#include <stdint.h>
#include <stdbool.h>

void ME_CreateWindow(int size_x, int size_y, const char *title); // Createing Window
void ME_Render(void); // Draws the current frame
void ME_Update(void); // In Every Frame
void ME_FixedUpdate(void);
void ME_Start(void); // Called once
Camera2D InitCamera(const Vector2 target, const float zoom); // Adds Camera2D

#define USE_ECS
#define USE_OOP

#ifdef MOON_ENGINE_IMPLEMENTATION

#if defined(USE_ECS)

#elif defined(USE_OOP)
    void Sprite2D(const Texture2D texture, const Vector2 position, const Vector2 size, const float rotation, const bool flip_h, const bool flip_v);
    void AnimatedSprite2D(const Texture2D *atlas, int *frame, float *timer, const float duration, const int max_frames, const Vector2 position, const Vector2 size);
#else
    #error "Define USE_ECS or USE_OOP before including Moon_Engine.h"
#endif

void ME_CreateWindow(const int size_x, const int size_y, const char *title)
{
    InitWindow(size_x, size_y, title);
    SetTargetFPS(60);

    ME_Start();

    float accumulator = 0.0f;
    const float fixed_step = 0.02f;
    while (!WindowShouldClose())
    {
        accumulator += GetFrameTime();
        while (accumulator >= fixed_step)
        {
            accumulator -= fixed_step;
            ME_FixedUpdate();
        }
    
        ME_Update();
    
        BeginDrawing();
            ClearBackground(BLACK);
            ME_Render();
        EndDrawing();
    }

    CloseWindow();
}

Camera2D InitCamera(const Vector2 target, const float zoom)
{
    Camera2D camera = {0};
    camera.target = target;
    camera.offset = (Vector2){
        GetScreenWidth() * 0.5f,
        GetScreenHeight() * 0.5f
    };
    camera.rotation = 0.0f;
    camera.zoom = (zoom > 0.01f) ? zoom : 1.0f;
    return camera;
}

void Sprite2D(const Texture2D texture, const Vector2 position, const Vector2 size, const float rotation, const bool flip_h, const bool flip_v) // Object with texture
{
    Rectangle source = {
        0.0f,
        0.0f,
        (float)texture.width,
        (float)texture.height
    };
    if (flip_h) source.width  = -source.width;
    if (flip_v) source.height = -source.height;
    Rectangle dest = {
        position.x,
        position.y,
        size.x,
        size.y
    };
    DrawTexturePro(texture, source, dest, (Vector2){0.0f, 0.0f}, rotation, WHITE);
}

/* How To Use AnimatedSprite2D
   AnimatedSprite2D function use in void Render()
   Create 2 Variables
   1. int animation_frame = 0;
   2. float animation_timer = 0.0f;
   DO NOT TYPE THIS VARIABLES IN ANY FUNCTION MAKE IT GLOBAL

   Create TextureAltas
   TextureAtlas also make it global DO NOT PUT THIS IN ANY FUNCTION
   TextureAtlas atlas;

   1. Init TextureAtlas position & size in void Start() function
   2. In void Update() type: atlas.frames = animation_frame the int variable
   3. Parameters
   @param const Texture2D *atlas in this type: &atlas.texture
   @param int *frame in this type: &animation_frame
   @param float *timer in this type: &animation_timer
   @param const float duration in this type: your next frame time
   @param const int max_frames in this type: your max frames in animation
   @param const Vector2 position in this type: your AnimatedSprite2D position
   @param const Vector2 size in this type: your AnimatedSprite2D size
*/
void AnimatedSprite2D(const Texture2D *atlas, int *frame, float *timer, const float duration, const int max_frames, const Vector2 position, const Vector2 size)
{
    if (atlas == NULL || frame == NULL || timer == NULL) return;
    if (size.x <= 0.0f || size.y <= 0.0f) return;
    if (atlas->width <= 0 || atlas->height <= 0) return;

    uint16_t cols = atlas->width / size.x;
    uint16_t rows = atlas->height / size.y;
    if (cols <= 0 || rows <= 0) return;

    int total_frames = (max_frames > 0) ? max_frames : (cols * rows);

    if (duration > 0.0f)
    {
        *timer += GetFrameTime();
        while (*timer >= duration)
        {
            *timer -= duration;
            (*frame)++;
            printf("%d\n", *frame);
        }
    }

    if (*frame >= total_frames || *frame < 0)
    {
        *frame = 0;
    }

    int safe_frame = *frame % (cols * rows);
    int col = safe_frame % cols;
    int row = safe_frame / cols;

    Rectangle source = {
        .x = col * size.x,
        .y = row * size.y,
        .width = size.x,
        .height = size.y
    };

    Rectangle dest = {
        .x = position.x,
        .y = position.y,
        .width = size.x,
        .height = size.y
    };

    DrawTexturePro(*atlas, source, dest, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
}

void AddGravity(Rectangle *body, float *velocity_y, const float gravity, const float max_fall_speed, float dt)
{
    *velocity_y += gravity * dt;
    if (max_fall_speed > 0.0f && *velocity_y > max_fall_speed)
    {
        *velocity_y = max_fall_speed;
    }
    body->y += *velocity_y * dt;
}

// ====================================================================================================
// COLLISIONS
// ====================================================================================================

bool AABBCollision2D(const Rectangle *entity_a, const Rectangle *entity_b)
{
    return entity_a->x < entity_b->x + entity_b->width
    && entity_a->x + entity_a->width > entity_b->x
    && entity_a->y < entity_b->y + entity_b->height
    && entity_a->y + entity_a->height > entity_b->y;
}

// ====================================================================================================
// AREAS
// ====================================================================================================

bool Area2D(const Rectangle *entity_a, const Rectangle *entity_b)
{
    return entity_a->x < entity_b->x + entity_b->width
    && entity_a->x + entity_a->width > entity_b->x
    && entity_a->y < entity_b->y + entity_b->height
    && entity_a->y + entity_a->height > entity_b->y;
    
}

typedef struct
{
    Texture2D texture;
    Rectangle position_and_size;
    float rotation;
    bool flip_h;
    bool flip_v;
    bool active;

} Entity;

typedef struct
{
    Texture2D texture;
    uint16_t frame_pos_x;
    uint16_t frame_pos_y;
    uint16_t frame_size_x;
    uint16_t frame_size_y;
    uint16_t frames;

} TextureAtlas;


#endif
#endif
