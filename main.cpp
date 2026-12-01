#include "raylib.h"
#include <cmath>

int main() {
    const int screenWidth  = 1920;
    const int screenHeight = 1080;

    InitWindow(screenWidth, screenHeight, "Main Game");
    SetTargetFPS(30);

    ChangeDirectory(GetApplicationDirectory());
    Texture2D sprite = LoadTexture("assets/player.png");

    SetTextureFilter(sprite, TEXTURE_FILTER_POINT);
    const bool spriteLoaded = (sprite.id != 0);

    const float scale = 1.0f;
    const float playerWidth  = spriteLoaded ? sprite.width  * scale : 50.0f;
    const float playerHeight = spriteLoaded ? sprite.height * scale : 50.0f;

    Rectangle player = {
        screenWidth  / 2.0f - playerWidth  / 2.0f,   // x
        screenHeight / 2.0f - playerHeight / 2.0f,   // y
        playerWidth,
        playerHeight
    };

    const float speed = 300.0f;
    bool facingRight = true; 

    while (!WindowShouldClose()) { 
        float dt = GetFrameTime();

        float moveX = 0.0f;
        if (IsKeyDown(KEY_A)) moveX -= 1.0f;
        if (IsKeyDown(KEY_D)) moveX += 1.0f;

        if (moveX > 0.0f) facingRight = true;
        if (moveX < 0.0f) facingRight = false;

        player.x += moveX * speed * dt;

        if (player.x < 0) player.x = 0;
        if (player.y < 0) player.y = 0;
        if (player.x + player.width  > screenWidth)  player.x = screenWidth  - player.width;
        if (player.y + player.height > screenHeight) player.y = screenHeight - player.height;

         BeginDrawing();
            ClearBackground(RAYWHITE);

            if (spriteLoaded) {
                Rectangle source = {
                    0.0f, 0.0f,
                    facingRight ? (float)sprite.width : -(float)sprite.width,
                    (float)sprite.height
                };
                // Draw that picture so it fills the player's rectangle
                DrawTexturePro(sprite, source, player, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
            } else {
                // Fallback so you can see something is wrong: a blue box and a message
                DrawRectangleRec(player, BLUE);
                DrawText("Could not load assets/player.png", 10, 40, 20, RED);
            }

        EndDrawing();
    }

    UnloadTexture(sprite);   // free the picture's memory
    CloseWindow();
    return 0;
}
