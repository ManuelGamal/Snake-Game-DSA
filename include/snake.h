#pragma once
#include <deque>
#include <utility>

enum class Direction { UP, DOWN, LEFT, RIGHT };

struct Point { int x, y; };

class Snake {
public:
    Snake(int startX, int startY);
    void move();
    void grow();
    void setDirection(Direction d);
    Direction getDirection() const;
    Point getHead() const;
    const std::deque<Point>& getBody() const;
    bool checkSelfCollision() const;
    bool checkBoundaryCollision(int width, int height) const;
    int getLength() const;
    void reset(int startX, int startY);

private:
    std::deque<Point> body;
    Direction dir;
    bool growing;
};
