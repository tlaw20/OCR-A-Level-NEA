#include "raylib.h"
#include <cmath>

int main() {


    const float gameWidth  = 1920.0f;
    const float gameHeight = 1080.0f;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 720, "Main Game");
    SetTargetFPS(30);

    ToggleBorderlessWindowed();

    ChangeDirectory(GetApplicationDirectory());
    Texture2D sprite = LoadTexture("assets/player.png");
    Texture2D background = LoadTexture("assets/background.png");

    SetTextureFilter(sprite, TEXTURE_FILTER_POINT);
    const bool backgroundLoaded = (background.id != 0);
    const bool spriteLoaded = (sprite.id != 0);

    const float scale = 1.0f;
    const float playerWidth  = spriteLoaded ? sprite.width  * scale : 50.0f;
    const float playerHeight = spriteLoaded ? sprite.height * scale : 50.0f;

    const float bandEdges[] = { 0.0f, 486.0f, 810.0f, 885.0f, 971.0f, 1080.0f };
    const int walkBand = 3;

    const float feetY = (bandEdges[walkBand - 1] + bandEdges[walkBand]) / 2.0f;

    Rectangle player = {
        gameWidth  / 2.0f - playerWidth  / 2.0f,   // x
        feetY - playerHeight,
        playerWidth,
        playerHeight
    };

    const float speed = 300.0f;
    bool facingRight = true; 

    while (!WindowShouldClose()) { 

//        const int screenWidth  = GetScreenWidth();
//        const int screenHeight = GetScreenHeight();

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
        if (player.x + player.width  > gameWidth)  player.x = gameWidth  - player.width;
        if (player.y + player.height > gameHeight) player.y = gameHeight - player.height; player.y = screenHeight - player.height;

        const float windowWidth  = (float)GetScreenWidth();
        const float windowHeight = (float)GetScreenHeight();
        const float scaleToWindow = std::fmin(windowWidth / gameWidth, windowHeight / gameHeight);

        Camera2D camera = {};
        camera.zoom   = scaleToWindow;
        camera.offset = Vector2{ (windowWidth  - gameWidth  * scaleToWindow) / 2.0f,    // centre the game
                                 (windowHeight - gameHeight * scaleToWindow) / 2.0f };  // in the window
        camera.target = Vector2{ 0.0f, 0.0f };

        BeginDrawing();
            ClearBackground(BLACK);   // shows as black bars if the window's shape differs from the game's

            BeginMode2D(camera);      // everything drawn until EndMode2D is scaled to fit the window

            // 1) Background first, so everything after it is drawn on top.
            //    It is stretched to fill the whole window, whatever size the picture is.
            if (backgroundLoaded) {
                Rectangle bgSource = { 0.0f, 0.0f, (float)background.width, (float)background.height };
                Rectangle bgDest   = { 0.0f, 0.0f, gameWidth, gameHeight };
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

            EndMode2D();
        EndDrawing();
    }

    // ---------- Cleanup: free the pictures' memory ----------
    UnloadTexture(background);
    UnloadTexture(sprite);
    CloseWindow();
    return 0;
}
