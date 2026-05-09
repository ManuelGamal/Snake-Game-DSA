#pragma once
#include "snake.h"
#include <vector>

class Food {
public:
    Food();
    void spawn(int width, int height, const std::deque<Point>& snake);
    Point getPosition() const;
    bool isAt(int x, int y) const;

private:
    Point pos;
};
