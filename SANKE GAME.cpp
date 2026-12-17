#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <ctime>

using namespace std;

// Game settings
const int WIDTH = 40;
const int HEIGHT = 20;
const int SPEED = 100;          // lower = faster

// Directions
enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };

struct Point {
    int x, y;
};

class SnakeGame {
private:
    bool gameOver;
    Direction dir;
    Point food;
    vector<Point> snake;
    int score;

    void Setup() {
        gameOver = false;
        dir = STOP;
        score = 0;

        // Start snake in the middle
        snake.clear();
        snake.push_back({WIDTH / 2, HEIGHT / 2});

        SpawnFood();
    }

    void SpawnFood() {
        food.x = rand() % WIDTH;
        food.y = rand() % HEIGHT;

        // Make sure food doesn't spawn on the snake
        for (auto& s : snake) {
            if (s.x == food.x && s.y == food.y) {
                SpawnFood();
                return;
            }
        }
    }

    void Draw() {
        // Move cursor to top-left instead of clearing (less flicker)
        COORD cursor = {0, 0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursor);

        // Top wall
        for (int i = 0; i < WIDTH + 2; i++) cout << "#";
        cout << endl;

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (x == 0) cout << "#";

                bool printed = false;

                // Draw snake head
                if (x == snake[0].x && y == snake[0].y) {
                    cout << "O";
                    printed = true;
                }
                // Draw snake body
                else {
                    for (size_t i = 1; i < snake.size(); i++) {
                        if (x == snake[i].x && y == snake[i].y) {
                            cout << "o";
                            printed = true;
                            break;
                        }
                    }
                }

                // Draw food
                if (!printed && x == food.x && y == food.y) {
                    cout << "*";
                    printed = true;
                }

                if (!printed) cout << " ";

                if (x == WIDTH - 1) cout << "#";
            }
            cout << endl;
        }

        // Bottom wall
        for (int i = 0; i < WIDTH + 2; i++) cout << "#";
        cout << endl;

        cout << "Score: " << score << endl;
        cout << "Controls: W A S D  |  X = Quit" << endl;
    }

    void Input() {
        if (_kbhit()) {
            switch (_getch()) {
                case 'a': case 'A':
                    if (dir != RIGHT) dir = LEFT;
                    break;
                case 'd': case 'D':
                    if (dir != LEFT) dir = RIGHT;
                    break;
                case 'w': case 'W':
                    if (dir != DOWN) dir = UP;
                    break;
                case 's': case 'S':
                    if (dir != UP) dir = DOWN;
                    break;
                case 'x': case 'X':
                    gameOver = true;
                    break;
            }
        }
    }

    void Logic() {
        if (dir == STOP) return;

        // Move body
        for (int i = snake.size() - 1; i > 0; i--) {
            snake[i] = snake[i - 1];
        }

        // Move head
        switch (dir) {
            case LEFT:  snake[0].x--; break;
            case RIGHT: snake[0].x++; break;
            case UP:    snake[0].y--; break;
            case DOWN:  snake[0].y++; break;
            default: break;
        }

        // Wall collision
        if (snake[0].x < 0 || snake[0].x >= WIDTH ||
            snake[0].y < 0 || snake[0].y >= HEIGHT) {
            gameOver = true;
        }

        // Self collision
        for (size_t i = 1; i < snake.size(); i++) {
            if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
                gameOver = true;
            }
        }

        // Eat food
        if (snake[0].x == food.x && snake[0].y == food.y) {
            score += 10;
            // Grow snake
            snake.push_back({-1, -1});   // temporary, will be corrected next frame
            SpawnFood();
        }
    }

public:
    void Run() {
        srand(time(0));
        Setup();

        // Hide blinking cursor
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
        cursorInfo.bVisible = false;
        SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);

        while (!gameOver) {
            Draw();
            Input();
            Logic();
            Sleep(SPEED);
        }

        // Show cursor again
        cursorInfo.bVisible = true;
        SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);

        system("cls");
        cout << "========================" << endl;
        cout << "      GAME OVER!" << endl;
        cout << "   Final Score: " << score << endl;
        cout << "========================" << endl;
    }
};

int main() {
    SnakeGame game;
    game.Run();
    return 0;
}