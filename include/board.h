#pragma once
#include "snake.h"
#include "food.h"
#include <vector>

enum class GameState { RUNNING, PAUSED, GAME_OVER, WIN };

class Board {
public:
    Board(int width, int height);
    void update(Snake& snake);
    void reset(Snake& snake);
    void togglePause();

    int getWidth() const;
    int getHeight() const;
    int getScore() const;
    int getLevel() const;
    GameState getState() const;
    const Food& getFood() const;

private:
    int width, height, score, level;
    GameState state;
    Food food;
    int ticksPerLevel;

    void checkLevelUp();
};
