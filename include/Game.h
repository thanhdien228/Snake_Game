#pragma once

#include <chrono>
#include <deque>
#include <string>

#include "Food.h"
#include "Input.h"
#include "Renderer.h"
#include "Snake.h"

class Game {
public:
    Game(int width, int height);
    void run();

private:
    enum class GameState { Ready, Running, Paused, GameOver };

    void initialize();
    void update();
    void processInput();
    void render();
    void placeFood();
    void reset();
    void saveHighScore() const;
    void loadHighScore();
    bool collidesWithBorder(const Point& pos) const;
    bool collidesWithSnake(const Point& pos) const;

    int width_;
    int height_;
    int score_;
    int highScore_;
    int level_;
    int speedMs_;
    GameState state_;
    Snake snake_;
    Food food_;
    Input input_;
    Renderer renderer_;
    std::chrono::steady_clock::time_point lastTick_;
};
