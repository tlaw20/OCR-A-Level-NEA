#include "raylib.h"
#include <cmath>
#include <vector>
#include "Character.h"

const float bandEdges[] = { 0.0f, 486.0f, 810.0f, 885.0f, 971.0f, 1080.0f };

float BandMiddle(int band) {
    return (bandEdges[band - 1] + bandEdges[band]) / 2.0f;
}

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

    const int walkBand = 3;

    std::vector<Character> characters;
    characters.emplace_back(sprite, gameWidth / 2.0f, BandMiddle(walkBand), 350.0f, KEY_A, KEY_D, 100.0f, "Ready",RED);
    characters.emplace_back(sprite, 1200.0f,          BandMiddle(walkBand), 350.0f, KEY_J, KEY_L, 100.0f, "Ready", BLUE);

    while (!WindowShouldClose()) {

        if (IsKeyPressed(KEY_F11)) ToggleBorderlessWindowed();

        float dt = GetFrameTime();

        for (Character& character : characters) {
            character.Update(dt, gameWidth);
        }

        const float windowWidth  = (float)GetScreenWidth();
        const float windowHeight = (float)GetScreenHeight();
        const float scaleToWindow = std::fmin(windowWidth / gameWidth, windowHeight / gameHeight);

        Camera2D camera = {};
        camera.zoom   = scaleToWindow;
        camera.offset = Vector2{ (windowWidth  - gameWidth  * scaleToWindow) / 2.0f,    
                                 (windowHeight - gameHeight * scaleToWindow) / 2.0f }; 
        camera.target = Vector2{ 0.0f, 0.0f };

        BeginDrawing();
            ClearBackground(BLACK);  
            BeginMode2D(camera);     

            if (backgroundLoaded) {
                Rectangle bgSource = { 0.0f, 0.0f, (float)background.width, (float)background.height };
                Rectangle bgDest   = { 0.0f, 0.0f, gameWidth, gameHeight };
                DrawTexturePro(background, bgSource, bgDest, Vector2{ 0.0f, 0.0f }, 0.0f, WHITE);
            } else {
                DrawText("Could not load assets/background.png", 10, 10, 20, RED);
            }


            for (const Character& character : characters) {
                character.Draw();
            }
            if (!spriteLoaded) {
                DrawText("Could not load assets/player.png", 10, 40, 20, RED);
            }

            EndMode2D();
        EndDrawing();
    }

    UnloadTexture(background);
    UnloadTexture(sprite);
    CloseWindow();
    return 0;
}