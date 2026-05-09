#pragma once
#include "snake.h"
#include <queue>

enum class Command { NONE, UP, DOWN, LEFT, RIGHT, PAUSE, QUIT, RESTART };

class Input {
public:
    void poll();
    Command nextCommand();
    bool hasCommand() const;

private:
    std::queue<Command> commands;
};
