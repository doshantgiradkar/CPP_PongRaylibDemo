
#include "raylib.h" // Your game logic can use Raylib functions freely
#include <cstdlib>
#define NAME "Rayl_Game"

int main() {
	InitWindow(600, 400, NAME);
	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(RED);
		EndDrawing();
	}
	CloseWindow();
	return EXIT_SUCCESS;
}
