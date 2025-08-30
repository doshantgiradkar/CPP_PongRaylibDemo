#include "raylib.h" // Your game logic can use Raylib functions freely
#include <cstdlib>
#define NAME "First Raylib Project"

int main() {
	const int WIDTH {600};
	const int HEIGHT {400};
	const int FPS {60};
	InitWindow(WIDTH, HEIGHT, NAME);
	SetTargetFPS(FPS);

	int posX {WIDTH/2};
	int posY {HEIGHT/2};
	int speed {2};

	// Game loop
	while (!WindowShouldClose()) {

		posY += speed * (IsKeyDown(KEY_S) - IsKeyDown(KEY_W));
		posX += speed * (IsKeyDown(KEY_D) - IsKeyDown(KEY_A));

		BeginDrawing();
		ClearBackground(GRAY);
		DrawCircle(posX, posY, 12, (Color){52, 219, 235, 255});
		EndDrawing();
	}

	CloseWindow();
	return EXIT_SUCCESS;
}
