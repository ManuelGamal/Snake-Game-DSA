#include "snake.h"
#include <algorithm>

Snake::Snake(int startX, int startY) : dir(Direction::RIGHT), growing(false) {
    body.push_back({startX, startY});
    body.push_back({startX - 1, startY});
    body.push_back({startX - 2, startY});
}

void Snake::move() {
    Point head = getHead();
    Point next = head;
    switch (dir) {
        case Direction::UP:    next.y--; break;
        case Direction::DOWN:  next.y++; break;
        case Direction::LEFT:  next.x--; break;
        case Direction::RIGHT: next.x++; break;
    }
    body.push_front(next);
    if (!growing) body.pop_back();
    else growing = false;
}

void Snake::grow() { growing = true; }

void Snake::setDirection(Direction d) {
    if ((dir == Direction::UP    && d == Direction::DOWN)  ||
        (dir == Direction::DOWN  && d == Direction::UP)    ||
        (dir == Direction::LEFT  && d == Direction::RIGHT) ||
        (dir == Direction::RIGHT && d == Direction::LEFT)) return;
    dir = d;
}

Direction Snake::getDirection() const { return dir; }
Point Snake::getHead() const { return body.front(); }
const std::deque<Point>& Snake::getBody() const { return body; }
int Snake::getLength() const { return (int)body.size(); }

bool Snake::checkSelfCollision() const {
    const Point& h = body.front();
    for (size_t i = 1; i < body.size(); i++)
        if (body[i].x == h.x && body[i].y == h.y) return true;
    return false;
}

bool Snake::checkBoundaryCollision(int width, int height) const {
    const Point& h = body.front();
    return h.x < 0 || h.x >= width || h.y < 0 || h.y >= height;
}

void Snake::reset(int startX, int startY) {
    body.clear();
    dir = Direction::RIGHT;
    growing = false;
    body.push_back({startX, startY});
    body.push_back({startX - 1, startY});
    body.push_back({startX - 2, startY});
}
