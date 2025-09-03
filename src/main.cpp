#include <raylib.h> // Your game logic can use Raylib functions freely
#include <cstdlib>
#include <string>

#define NAME "My second raylib... game... i guess..."
#define WIDTH 800
#define HEIGHT 450

class Ball {
public:
    float x , y;
    int speed_x, speed_y;
    int radius;

    Ball() : x{static_cast<float>(WIDTH)/2}, y{static_cast<float>(HEIGHT)/2}, speed_x{5}, speed_y{5}, radius{12} {}

    void Draw() {
        DrawCircle(x, y, radius, WHITE);
    }

    Vector2 getPos() {
        return {x, y};
    }

    void update() {
        x += speed_x;
        y += speed_y;

        if(y + radius >= HEIGHT || y - radius <= 0) {
            speed_y *= -1;
        }
    }

    void reset() {
        x = WIDTH/2;
        y = HEIGHT/2;
    }
};

class Paddle {
public:
    float x, y;
    float width, height;
    int score{};

    Paddle() : x{0}, y{0}, width{20}, height{96}, score{0} {}



    void setPos(int posX, int posY) {
        x = posX;
        y = posY;
    }

    void Draw() { DrawRectangle(x, y, width, height, WHITE); }

    void update() {
        y += 10 * (IsKeyDown(KEY_DOWN) - IsKeyDown(KEY_UP));
        if(y > HEIGHT - height - 8) {
            y = HEIGHT - height - 8;
        } else if(y <= 8) {
            y = 8;
        }

    }

    void increment() {
        score++;
    }

    void updateEnemy(int ballY) {
        y = ballY;
        if(y > HEIGHT - height - 8) {
            y = HEIGHT - height - 8;
        } else if(y <= 8) {
            y = 8;
        }
    }
};

int main() {
    const int FPS {60};
    InitWindow(WIDTH, HEIGHT, NAME);
    SetTargetFPS(FPS);

    Ball ball{};
    Paddle player{};
    Paddle enemy{};
    player.setPos(WIDTH - player.width - 8, (HEIGHT - player.height) / 2);
    enemy.setPos(8, (HEIGHT - enemy.height) / 2);

    // Game loop
    while (!WindowShouldClose()) {
        BeginDrawing();
        
        if(ball.x >= WIDTH) {
            ball.reset();
            enemy.increment();
        } 
        else if(ball.x <= 0) {
            ball.reset();
            player.increment();
        }

        // Input Read
        player.update();
        ball.update();
        enemy.updateEnemy(ball.y);
        // Checking Collision
        if(CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{player.x, player.y, player.width, player.height})
            || CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{enemy.x, enemy.y, enemy.width, enemy.height})) {
            ball.speed_x *= -1;
        }

        // Draw
        ClearBackground(BLACK);
        
        DrawText(TextFormat("%d", enemy.score), 0.25 * WIDTH, 20, 25, LIGHTGRAY);
        DrawText(TextFormat("%d", player.score), 0.75 * WIDTH, 20, 25, LIGHTGRAY);
        DrawLine((WIDTH + (WIDTH % 2)) / 2, 0, (WIDTH + (WIDTH % 2)) / 2, HEIGHT, GRAY);
        ball.Draw();
        enemy.Draw();
        player.Draw();
        EndDrawing();
    }

    CloseWindow();
    return EXIT_SUCCESS;
}