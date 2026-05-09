#include "board.h"

Board::Board(int width, int height)
    : width(width), height(height), score(0), level(1),
      state(GameState::RUNNING), ticksPerLevel(5) {
    food.spawn(width, height, {});
}

void Board::update(Snake& snake) {
    if (state != GameState::RUNNING) return;

    snake.move();

    if (snake.checkBoundaryCollision(width, height) || snake.checkSelfCollision()) {
        state = GameState::GAME_OVER;
        return;
    }

    Point head = snake.getHead();
    if (food.isAt(head.x, head.y)) {
        snake.grow();
        score += 10 * level;
        food.spawn(width, height, snake.getBody());
        checkLevelUp();
    }
}

void Board::reset(Snake& snake) {
    score = 0;
    level = 1;
    state = GameState::RUNNING;
    snake.reset(width / 2, height / 2);
    food.spawn(width, height, snake.getBody());
}

void Board::togglePause() {
    if (state == GameState::RUNNING) state = GameState::PAUSED;
    else if (state == GameState::PAUSED) state = GameState::RUNNING;
}

void Board::checkLevelUp() {
    int newLevel = score / (ticksPerLevel * 10) + 1;
    if (newLevel > level) level = newLevel;
}

int Board::getWidth() const { return width; }
int Board::getHeight() const { return height; }
int Board::getScore() const { return score; }
int Board::getLevel() const { return level; }
GameState Board::getState() const { return state; }
const Food& Board::getFood() const { return food; }
