#include "raylib.h"
#include <cmath>

int main() {

    InitWindow(1280, 720, "Main Game");
    SetTargetFPS(30);

    ToggleBorderlessWindowed();
    const int monitor = GetCurrentMonitor();
    const int monitorWidth = GetMonitorWidth(monitor);
    const int monitorHeight = GetMonitorHeight(monitor);

    ChangeDirectory(GetApplicationDirectory());
    Texture2D sprite = LoadTexture("assets/player.png");
    Texture2D background = LoadTexture("assets/background.png");

    SetTextureFilter(sprite, TEXTURE_FILTER_POINT);
    const bool backgroundLoaded = (background.id != 0);
    const bool spriteLoaded = (sprite.id != 0);

    const float scale = 1.0f;
    const float playerWidth  = spriteLoaded ? sprite.width  * scale : 50.0f;
    const float playerHeight = spriteLoaded ? sprite.height * scale : 50.0f;

    Rectangle player = {
        monitorWidth  / 2.0f - playerWidth  / 2.0f,   // x
        monitorHeight / 2.0f - playerHeight / 2.0f,   // y
        playerWidth,
        playerHeight
    };

    const float speed = 300.0f;
    bool facingRight = true; 

    while (!WindowShouldClose()) { 

        const int screenWidth  = GetScreenWidth();
        const int screenHeight = GetScreenHeight();

        if (IsKeyPressed(KEY_F11)) ToggleBorderlessWindowed();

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

            // 1) Background first, so everything after it is drawn on top.
            //    It is stretched to fill the whole window, whatever size the picture is.
            if (backgroundLoaded) {
                Rectangle bgSource = { 0.0f, 0.0f, (float)background.width, (float)background.height };
                Rectangle bgDest   = { 0.0f, 0.0f, (float)screenWidth, (float)screenHeight };
                DrawTexturePro(background, bgSource, bgDest, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
            } else {
                DrawText("Could not load assets/back.png", 10, 10, 20, RED);
            }

            // 2) Then the player sprite, drawn where the player currently is
            if (spriteLoaded) {
                // A negative width flips the picture so it faces left
                Rectangle source = {
                    0.0f, 0.0f,
                    facingRight ? (float)sprite.width : -(float)sprite.width,
                    (float)sprite.height
                };
                DrawTexturePro(sprite, source, player, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
            } else {
                // Fallback so you can see something is wrong: a blue box and a message
                DrawRectangleRec(player, BLUE);
                DrawText("Could not load assets/sprite.png", 10, 40, 20, RED);
            }
        EndDrawing();
    }

    // ---------- Cleanup: free the pictures' memory ----------
    UnloadTexture(background);
    UnloadTexture(sprite);
    CloseWindow();
    return 0;
}
