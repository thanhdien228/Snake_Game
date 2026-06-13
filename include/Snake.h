#pragma once

#include <deque>

enum class Direction { Up, Down, Left, Right };

struct Point {
    int x;
    int y;
};

inline bool operator==(const Point& a, const Point& b) {
    return a.x == b.x && a.y == b.y;
}

class Snake {
public:
    explicit Snake(Point start)
        : segments_{start},
          direction_(Direction::Right) {}

    void reset(Point start) {
        segments_.clear();
        segments_.push_back(start);
        direction_ = Direction::Right;
    }

    void setDirection(Direction direction) {
        if (canTurn(direction)) {
            direction_ = direction;
        }
    }

    Direction direction() const {
        return direction_;
    }

    Point nextHeadPosition() const {
        Point next = segments_.front();
        switch (direction_) {
            case Direction::Up:    next.y -= 1; break;
            case Direction::Down:  next.y += 1; break;
            case Direction::Left:  next.x -= 1; break;
            case Direction::Right: next.x += 1; break;
        }
        return next;
    }

    void move(bool grow) {
        const Point next = nextHeadPosition();
        segments_.push_front(next);
        if (!grow) {
            segments_.pop_back();
        }
    }

    const std::deque<Point>& segments() const {
        return segments_;
    }

private:
    std::deque<Point> segments_;
    Direction direction_;

    bool canTurn(Direction newDirection) const {
        if (direction_ == Direction::Up && newDirection == Direction::Down) return false;
        if (direction_ == Direction::Down && newDirection == Direction::Up) return false;
        if (direction_ == Direction::Left && newDirection == Direction::Right) return false;
        if (direction_ == Direction::Right && newDirection == Direction::Left) return false;
        return direction_ != newDirection;
    }
};
