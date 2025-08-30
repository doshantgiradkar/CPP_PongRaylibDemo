#include "raylib.h" // Your game logic can use Raylib functions freely
#include <cstdlib>
#define NAME "The Pong"


const int WIDTH {800};
const int HEIGHT {450};
const int FPS {60};
const int speed {5};

class Paddle {
	float x, y, width, height;
public:
	Paddle(float x) :x{x}, y{(HEIGHT-96) / 2.0},  width{12}, height{96} {}

	void draw() {
		DrawRectangle(x, y, width, height, WHITE);
	}

	void updatePos() {
		// READ
		y += speed * (IsKeyDown(KEY_DOWN) - IsKeyDown(KEY_UP));

		// UPDATE
		if (y >= HEIGHT - height - 8) {
			y = HEIGHT - height - 8;
		} else if (y <= 8) {
			y = 8;
		}
	}

	void updateCpuPos(int y) {
		if (y > this->y) this->y += speed;
		if (y < this->y) this->y -= speed;

		// UPDATE
		if (this->y >= HEIGHT - height - 8) {
			this->y = HEIGHT - height - 8;
		} else if (this->y <= 8) {
			this->y = 8;
		}
	}

	float getX() { return x; }
	float getY() { return y; }
	float getHeight() { return height; }
	float getWidth() { return width; }
};

class Ball {
	float x, y, speedX, speedY;
	int radius;
public:
	Ball() : x{WIDTH/2.0}, y{HEIGHT/2.0}, speedX{5}, speedY{-5}, radius(12) {}

	void draw() {
		DrawCircle(x, y, radius, WHITE);
	}

	Vector2 getPos() {
		return Vector2{x, y};
	}

	void updatePos(Paddle p, Paddle e) {
		if (y + radius >= HEIGHT || y - radius <= 0) speedY *= -1;
		if (x + radius >= WIDTH || x - radius <= 0) speedX *= -1;
		x += speedX;
		y += speedY;
		if(CheckCollisionCircleRec(getPos(), radius, Rectangle{p.getX(), p.getY(), p.getWidth(), p.getHeight()}) || CheckCollisionCircleRec(getPos(), radius, Rectangle{e.getX(), e.getY(), e.getWidth(), e.getHeight()}))
			speedX *= -1;
	}

	int getRad() {
		return radius;
	}
};

int main() {
	InitWindow(WIDTH, HEIGHT, NAME);
	SetTargetFPS(FPS);

	Ball ball{};
	Paddle player{WIDTH - 20};
	Paddle enemy{8};

	// Game loop
	while (!WindowShouldClose()) {
		BeginDrawing();
	 
		// UPDATE
		ball.updatePos(player, enemy);
		player.updatePos();
		enemy.updateCpuPos(ball.getPos().y);

		// DRAW
		ClearBackground(BLACK);
		DrawLine(WIDTH / 2, 0, WIDTH/2, HEIGHT, GRAY);
		ball.draw();
		player.draw();
		enemy.draw();
		EndDrawing();
	}

	CloseWindow();
	return EXIT_SUCCESS;
}
