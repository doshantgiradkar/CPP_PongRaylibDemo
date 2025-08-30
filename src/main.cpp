#include <raylib.h> // Your game logic can use Raylib functions freely
#include <cstdlib>

#define NAME "My first raylib... game... i guess..."
#define WIDTH 800
#define HEIGHT 800
#define FPS 60

int main() {

	InitWindow(WIDTH, HEIGHT, NAME);
	SetTargetFPS(FPS);

	int posX {WIDTH/2};
	int posY {HEIGHT/2};
	int RADIUS {20};
	while (!WindowShouldClose()) {
		int tempX_A {WIDTH + posX};
		int tempX_D {posX - WIDTH};
		int tempY_W {HEIGHT + posY};
		int tempY_S {posY - HEIGHT};
		
		// 1. Event Handling
		if(IsKeyDown(KEY_D)) {
			if(posX >= WIDTH + RADIUS) posX = tempX_D;
			posX += 3;
		}
		if(IsKeyDown(KEY_A)) {
			if(posX <= -RADIUS) posX = tempX_A;
			posX -= 3;
		}
		if(IsKeyDown(KEY_W)) {
			if(posY <= -RADIUS) posY = tempY_W;
			posY -= 3;
		}
		if(IsKeyDown(KEY_S)) {
			if(posY >= HEIGHT + RADIUS) posY = tempY_S;
			posY += 3;
		}

		// 3. Drawing
		BeginDrawing();
			ClearBackground(GRAY);

			if(posX <= RADIUS) 
				if(posY <= RADIUS) DrawCircle(tempX_A, tempY_W, RADIUS,{255,255,255,255});
				else if(posY >= HEIGHT - RADIUS) DrawCircle(tempX_A, tempY_S, RADIUS,{255,255,255,255});
				else DrawCircle(tempX_A, posY, RADIUS,{255,255,255,255});

			else if(posX >= WIDTH - RADIUS)
				if(posY <= RADIUS) DrawCircle(tempX_D, tempY_W, RADIUS,{255,255,255,255});
				else if(posY >= HEIGHT - RADIUS) DrawCircle(tempX_D, tempY_S, RADIUS,{255,255,255,255});
				else DrawCircle(tempX_D, posY, RADIUS,{255,255,255,255});

			else if (posY <= RADIUS) DrawCircle(posX, tempY_W, RADIUS,{255,255,255,255});
			else if(posY >= HEIGHT - RADIUS) DrawCircle(posX, tempY_S, RADIUS,{255,255,255,255});

			DrawCircle(posX, posY, RADIUS, {255,255,255,255});	
		EndDrawing();
	}

	CloseWindow();
	
	return EXIT_SUCCESS;
}