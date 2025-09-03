#include "raylib.h" // Your game logic can use Raylib functions freely
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#define NAME "The Pong"


const int WIDTH {800};
const int HEIGHT {450};
const int FPS {60};
const int speed {5};

class Paddle {
	float x, y, width, height;
	int score;
public:
	Paddle(float x) :x{x}, y{(HEIGHT-96) / 2.0f},  width{12.0f}, height{96.0f}, score{0} {}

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
	void incScore() {score++;}
	int getScore() { return score; }
};


class Ball {
	float x, y, speedX, speedY;
	int radius;
public:
	Ball() : x{WIDTH/2.0f}, y{HEIGHT/2.0f}, speedX{5.0f}, speedY{-5.0f}, radius(12) {}

	void draw() {
		DrawCircle(x, y, radius, WHITE);
	}

	Vector2 getPos() {
		return Vector2{x, y};
	}

	void updatePos(Paddle playerObj, Paddle enemyObj) {
		if (y + radius >= HEIGHT || y - radius <= 0) speedY *= -1;
		x += speedX;
		y += speedY;
		if (CheckCollisionCircleRec(getPos(), radius, Rectangle{enemyObj.getX(), enemyObj.getY(), enemyObj.getWidth(), enemyObj.getHeight()})) speedX *= -1;
		else if(CheckCollisionCircleRec(getPos(), radius, Rectangle{playerObj.getX(), playerObj.getY(), playerObj.getWidth(), playerObj.getHeight()})) speedX *= -1;
	}

	int getRad() { return radius; }
	void reset() {
		y = HEIGHT / 2.0f;
		x = WIDTH / 2.0f;
		this->draw();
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
		enemy.updateCpuPos(ball.getPos().y);
		player.updatePos();
		Vector2 ballPos = ball.getPos();
		if (ballPos.x >= WIDTH) {
			ball.reset();
			enemy.incScore();
		}
		else if (ballPos.x <= 0) {
			ball.reset();
			player.incScore();
		}
		// DRAW
		ClearBackground(BLACK);
		DrawText(TextFormat("%d", player.getScore()), WIDTH-(MeasureText(TextFormat("%d", player.getScore()), 24) + 8), 8, 24, WHITE);
		DrawText(TextFormat("%d", enemy.getScore()), 8, 8, 24, WHITE);
		DrawLine(WIDTH / 2, 0, WIDTH/2, HEIGHT, GRAY);
		ball.draw();
		player.draw();
		enemy.draw();
		EndDrawing();
	}

	CloseWindow();
	return EXIT_SUCCESS;
}
