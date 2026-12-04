#define USE_OOP
#define MOON_ENGINE_IMPLEMENTATION
#include "Moon_Engine.h"

Entity player;
Entity wall;
Texture2D sprite;

TextureAtlas atlas;

Vector2 old_pos = {0.0f, 0.0f};

void ME_Start()
{
    sprite = LoadTexture("src/sprite 1.png");
    player.texture = sprite;
    player.position_and_size = (Rectangle){400.0f, 400.0f, 32.0f, 32.0f};
    
    wall.texture = sprite;
    wall.position_and_size = (Rectangle){200.0f, 100.0f, 256.0f, 32.0f};

    atlas.texture = LoadTexture("src/sprite 2.png");
    atlas.frame_pos_x = 0;
    //atlas.frame_pos_y = 0;
    atlas.frame_size_x = 32;
    //atlas.frame_size_y = 32;
    atlas.frames = 0;
}

void ME_Render(void)
{
    Sprite2D(player.texture, (Vector2){player.position_and_size.x, player.position_and_size.y}, (Vector2){player.position_and_size.width, player.position_and_size.height}, 0.0f, false, false);
    Sprite2D(wall.texture, (Vector2){wall.position_and_size.x, wall.position_and_size.y}, (Vector2){wall.position_and_size.width, wall.position_and_size.height}, 0.0f, false, false);
    
}

void ME_FixedUpdate()
{
    if (Collision2D(&player.position_and_size, &wall.position_and_size))
    {    
        player.position_and_size.x = old_pos.x;
        player.position_and_size.y = old_pos.y;
        
    }

    old_pos = (Vector2){player.position_and_size.x, player.position_and_size.y};
}

void ME_Update()
{
    static float timer = 0.0f;
    static int frame = 0;
    atlas.frames = frame;
    AnimatedSprite2D(&atlas.texture, &frame, &timer, 4, 1.0f, (Vector2){atlas.frame_pos_x, atlas.frame_pos_y}, (Vector2){atlas.frame_size_x, atlas.frame_size_y});
    float dt = GetFrameTime();
    if (IsKeyDown(KEY_A))
    {
        player.position_and_size.x -= 500.0f * dt;
    }
    if (IsKeyDown(KEY_D))
    {
        player.position_and_size.x += 500.0f * dt;
    }
    if (IsKeyDown(KEY_W))
    {
        player.position_and_size.y-= 500.0f * dt;
    }
    if (IsKeyDown(KEY_S))
    {
        player.position_and_size.y += 500.0f * dt;
    }
    
    
    
    

    
    
    
}

int main(void)
{
    ME_CreateWindow(800, 600, "game");
    return 0;
}
