
#include "../core/IGame.h"
#include "raylib.h" // Your game logic can use Raylib functions freely
#include <cstdlib>
#define NAME "Rayl_Game"

class RaylGame : public IGame {
private:
    // Game-specific variables
    Texture2D playerTexture;
    Vector2 playerPosition;
    float playerSpeed;

public:
	const int WIN_WIDTH = 800;
	const int WIN_HEIGHT = 450;
    void Init() override {
        // Load textures, sounds, initialize player state
        playerTexture = LoadTexture("assets/player.png");
        playerPosition = { 100, 100 };
        playerSpeed = 200.0f;
    }

    void Update(float deltaTime) override {
        // Handle input and update game state
        if (IsKeyDown(KEY_RIGHT)) {
            playerPosition.x += playerSpeed * deltaTime;
        }
        // ... and so on for other inputs and game rules
    }

    void Render() override {
        // All drawing code goes here
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTextureV(playerTexture, playerPosition, WHITE);
        DrawText("My Awesome Game!", 10, 10, 20, BLACK);
        EndDrawing();
    }

    void Shutdown() override {
        // Unload all assets
        UnloadTexture(playerTexture);
    }
};

int main() {
	RaylGame* game = new RaylGame;
	InitWindow(game->WIN_WIDTH, game->WIN_HEIGHT, NAME);
	while (!WindowShouldClose()) {
		game->Render();
	}
	CloseWindow();
	return EXIT_SUCCESS;
}
