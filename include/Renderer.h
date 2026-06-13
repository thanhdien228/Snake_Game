#pragma once

#include <chrono>
#include <deque>
#include <iostream>
#include <string>
#include "Snake.h"

class Renderer {
public:
    void clearScreen() const;
    void moveCursor(int x, int y) const;
    void drawBorder(int width, int height) const;
    void drawSnake(const std::deque<Point>& segments) const;
    void drawFood(const Point& food) const;
    void drawStatus(int score, int highScore, int level, bool isPaused, bool isGameOver) const;
    void drawMessage(int width, int height, const std::string& text) const;
};

inline void Renderer::clearScreen() const {
    std::cout << "\x1B[2J\x1B[H";
    std::cout.flush();
}

inline void Renderer::moveCursor(int x, int y) const {
    std::cout << "\x1B[" << (y + 1) << ";" << (x + 1) << "H";
}

inline void Renderer::drawBorder(int width, int height) const {
    std::string top(width, '#');
    moveCursor(0, 3);
    std::cout << top << '\n';
    for (int y = 1; y < height - 1; ++y) {
        std::cout << '#';
        for (int x = 1; x < width - 1; ++x) {
            std::cout << ' ';
        }
        std::cout << "#\n";
    }
    std::cout << top << '\n';
}

inline void Renderer::drawSnake(const std::deque<Point>& segments) const {
    for (std::size_t i = 0; i < segments.size(); ++i) {
        const auto& segment = segments[i];
        moveCursor(segment.x, segment.y + 3);
        std::cout << (i == 0 ? 'O' : 'o');
    }
}

inline void Renderer::drawFood(const Point& food) const {
    moveCursor(food.x, food.y + 3);
    std::cout << '*';
}

inline void Renderer::drawStatus(int score, int highScore, int level, bool isPaused, bool isGameOver) const {
    moveCursor(0, 0);
    std::cout << "Score: " << score << "  High score: " << highScore << "  Level: " << level << '\n';
    std::cout << "Controls: WASD/Arrow keys to move, P pause, R restart, Q quit" << '\n';
    std::cout << std::string(60, ' ');
    if (isGameOver) {
        moveCursor(0, 2);
        std::cout << "GAME OVER";
    } else if (isPaused) {
        moveCursor(0, 2);
        std::cout << "PAUSED";
    }
    std::cout.flush();
}

inline void Renderer::drawMessage(int width, int height, const std::string& text) const {
    int centerX = (width - static_cast<int>(text.size())) / 2;
    int centerY = 3 + height / 2;
    moveCursor(centerX, centerY);
    std::cout << text;
    std::cout.flush();
}
