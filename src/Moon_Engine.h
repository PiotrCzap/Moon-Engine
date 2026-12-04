#ifndef MOON_ENGINE_H
#define MOON_ENGINE_H

#include <stdio.h>
#include "raylib.h"
#include <stdint.h>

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
    void Sprite2D(const Texture2D texture, const Vector2 position, const Vector2 size, const float rotation, const bool flip_h, const bool flip_v)
    void AnimatedSprite2D(const Texture2D *atlas, int *frame, float *timer, const float duration, const int max_frames, const Vector2 position, const Vector2 size);
#else
    #error "Define USE_ECS or USE_OOP before including Moon_Engine.h"
#endif

void ME_CreateWindow(const int size_x, const int size_y, const char *title)
{
    InitWindow(size_x, size_y, title);
    SetTargetFPS(60);

    ME_Start();

    while (!WindowShouldClose())
    {
        float time = 0.0f;
        time += GetFrameTime();
        while (time > 0.02)
        {
            time -= GetFrameTime();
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

void AnimatedSprite2D(const Texture2D *atlas, int *frame, float *timer, const float duration, const int max_frames, const Vector2 position, const Vector2 size)
{

    *timer += GetFrameTime();

    while (*timer >= duration)
    {
        *timer -= duration;
        *frame += 1;
        printf("%f\n", *frame);
    }
    
    if (*frame >= max_frames)
    {
        *frame = 0;
        Sprite2D(*atlas, position, size, 0.0f, false, false);
    }
}

bool Collision2D(const Rectangle *entity_a, const Rectangle *entity_b)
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
