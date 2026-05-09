#pragma once
#include "board.h"
#include "snake.h"

class Renderer {
public:
    Renderer(int width, int height);
    ~Renderer();
    void drawGame(const Board& board, const Snake& snake);
    void drawStartScreen();
    void drawGameOver(int score, int level);
    void drawPaused();

private:
    int width, height;
    void drawBorder();
    void drawHUD(int score, int level);
};
