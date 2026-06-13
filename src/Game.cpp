#include "Game.h"

#include <algorithm>
#include <fstream>
#include <random>

static constexpr int kBaseSpeedMs = 120;
static constexpr int kSpeedStepMs = 10;
static constexpr int kFoodPerLevel = 5;
static constexpr int kScorePerFood = 100;
static constexpr const char* kHighScoreFile = "highscore.txt";

Game::Game(int width, int height)
    : width_(width),
      height_(height),
      score_(0),
      highScore_(0),
      level_(1),
      speedMs_(kBaseSpeedMs),
      state_(GameState::Ready),
      snake_(Point{width / 2, height / 2}),
      food_(Point{0, 0}) {
    loadHighScore();
    placeFood();
}

void Game::run() {
    initialize();
    while (true) {
        processInput();
        if (state_ == GameState::Running) {
            auto now = std::chrono::steady_clock::now();
            if (now - lastTick_ >= std::chrono::milliseconds(speedMs_)) {
                update();
                lastTick_ = now;
            }
        }
        render();
    }
}

void Game::initialize() {
    input_.enterRawMode();
    renderer_.clearScreen();
    lastTick_ = std::chrono::steady_clock::now();
    state_ = GameState::Running;
}

void Game::processInput() {
    auto key = input_.readKey();
    switch (key) {
        case Input::Key::ArrowUp:
        case Input::Key::CharW:
            snake_.setDirection(Direction::Up);
            break;
        case Input::Key::ArrowDown:
        case Input::Key::CharS:
            snake_.setDirection(Direction::Down);
            break;
        case Input::Key::ArrowLeft:
        case Input::Key::CharA:
            snake_.setDirection(Direction::Left);
            break;
        case Input::Key::ArrowRight:
        case Input::Key::CharD:
            snake_.setDirection(Direction::Right);
            break;
        case Input::Key::CharP:
            if (state_ == GameState::Running) {
                state_ = GameState::Paused;
            } else if (state_ == GameState::Paused) {
                state_ = GameState::Running;
            }
            break;
        case Input::Key::CharR:
            reset();
            break;
        case Input::Key::CharQ:
            input_.exitRawMode();
            renderer_.clearScreen();
            renderer_.moveCursor(0, 0);
            std::exit(0);
            break;
        default:
            break;
    }
}

void Game::update() {
    auto nextHead = snake_.nextHeadPosition();

    if (collidesWithBorder(nextHead) || collidesWithSnake(nextHead)) {
        state_ = GameState::GameOver;
        saveHighScore();
        return;
    }

    const bool ateFood = nextHead == food_.position;
    snake_.move(ateFood);
    if (ateFood) {
        score_ += kScorePerFood;
        if (score_ > highScore_) {
            highScore_ = score_;
        }

        level_ = score_ / (kFoodPerLevel * kScorePerFood) + 1;
        speedMs_ = std::max(50, kBaseSpeedMs - (level_ - 1) * kSpeedStepMs);
        placeFood();
    }
}

void Game::render() {
    renderer_.clearScreen();
    renderer_.drawBorder(width_, height_);
    renderer_.drawFood(food_.position);
    renderer_.drawSnake(snake_.segments());
    renderer_.drawStatus(score_, highScore_, level_, state_ == GameState::Paused, state_ == GameState::GameOver);

    if (state_ == GameState::Paused) {
        renderer_.drawMessage(width_, height_, "PAUSE - P to resume, Q to quit");
    } else if (state_ == GameState::GameOver) {
        renderer_.drawMessage(width_, height_, "GAME OVER - R to restart, Q to quit");
    }
}

void Game::placeFood() {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> xDist(1, width_ - 2);
    std::uniform_int_distribution<int> yDist(1, height_ - 2);

    Point candidate;
    do {
        candidate.x = xDist(rng);
        candidate.y = yDist(rng);
    } while (collidesWithSnake(candidate));

    food_.position = candidate;
}

void Game::reset() {
    score_ = 0;
    level_ = 1;
    speedMs_ = kBaseSpeedMs;
    snake_.reset(Point{width_ / 2, height_ / 2});
    placeFood();
    state_ = GameState::Running;
    lastTick_ = std::chrono::steady_clock::now();
}

void Game::saveHighScore() const {
    std::ofstream out(kHighScoreFile);
    if (out) {
        out << highScore_ << '\n';
    }
}

void Game::loadHighScore() {
    std::ifstream in(kHighScoreFile);
    if (in) {
        in >> highScore_;
    }
}

bool Game::collidesWithBorder(const Point& pos) const {
    return pos.x <= 0 || pos.x >= width_ - 1 || pos.y <= 0 || pos.y >= height_ - 1;
}

bool Game::collidesWithSnake(const Point& pos) const {
    return std::any_of(snake_.segments().begin(), snake_.segments().end(),
                       [&](const Point& segment) { return segment == pos; });
}
