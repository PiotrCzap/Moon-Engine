#define USE_OOP
#define MOON_ENGINE_IMPLEMENTATION
#include "Moon_Engine.h"

Entity player;
Entity wall;
Texture2D sprite;

Vector2 old_pos = {0.0f, 0.0f};

void ME_Start()
{
    sprite = LoadTexture("src/sprite 1.png");
    player.texture = sprite;
    player.position_and_size = (Rectangle){400.0f, 400.0f, 32.0f, 32.0f};
    
    wall.texture = sprite;
    wall.position_and_size = (Rectangle){0.0f, 0.0f, 64.0f, 64.0f};
}

void ME_Render(void)
{
    Sprite2D(player.texture, (Vector2){player.position_and_size.x, player.position_and_size.y}, (Vector2){player.position_and_size.height, player.position_and_size.width}, 0.0f, false, false);
    Sprite2D(wall.texture, (Vector2){wall.position_and_size.x, wall.position_and_size.y}, (Vector2){wall.position_and_size.height, wall.position_and_size.width}, 0.0f, false, false);
}



void ME_Update()
{
    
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
    
    if (Collision2D(&player.position_and_size, &wall.position_and_size))
    {    
        player.position_and_size.x = old_pos.x;
        player.position_and_size.y = old_pos.y;
        
    }

    old_pos = (Vector2){player.position_and_size.x, player.position_and_size.y};
    
    
    
}

int main(void)
{
    ME_CreateWindow(800, 600, "game");
    return 0;
}
