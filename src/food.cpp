#include "food.h"
#include <cstdlib>
#include <unordered_set>

Food::Food() : pos({1, 1}) {}

void Food::spawn(int width, int height, const std::deque<Point>& snake) {
    std::unordered_set<int> occupied;
    for (const auto& p : snake)
        occupied.insert(p.y * width + p.x);

    int x, y;
    do {
        x = rand() % width;
        y = rand() % height;
    } while (occupied.count(y * width + x));
    pos = {x, y};
}

Point Food::getPosition() const { return pos; }
bool Food::isAt(int x, int y) const { return pos.x == x && pos.y == y; }
