#include "snake.h"
#include "board.h"
#include "renderer.h"
#include "input.h"
#include <ncurses.h>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <ctime>

int main() {
    srand((unsigned)time(nullptr));

    const int W = 40, H = 20;
    Snake snake(W / 2, H / 2);
    Board board(W, H);
    Renderer renderer(W, H);
    Input input;

    bool started = false;
    renderer.drawStartScreen();

    while (true) {
        input.poll();
        Command cmd = input.nextCommand();

        if (!started) {
            if (cmd == Command::QUIT) break;
            if (cmd != Command::NONE && cmd != Command::PAUSE && cmd != Command::RESTART) started = true;
            else { std::this_thread::sleep_for(std::chrono::milliseconds(16)); continue; }
        }

        if (cmd == Command::QUIT) break;

        GameState state = board.getState();

        if (state == GameState::GAME_OVER) {
            renderer.drawGameOver(board.getScore(), board.getLevel());
            if (cmd == Command::RESTART) { board.reset(snake); started = false; renderer.drawStartScreen(); }
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue;
        }

        if (cmd == Command::PAUSE) board.togglePause();
        if (cmd == Command::RESTART) { board.reset(snake); }

        if (state == GameState::PAUSED) {
            renderer.drawGame(board, snake);
            renderer.drawPaused();
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            continue;
        }

        Direction d = snake.getDirection();
        if (cmd == Command::UP)    d = Direction::UP;
        if (cmd == Command::DOWN)  d = Direction::DOWN;
        if (cmd == Command::LEFT)  d = Direction::LEFT;
        if (cmd == Command::RIGHT) d = Direction::RIGHT;
        snake.setDirection(d);

        board.update(snake);
        renderer.drawGame(board, snake);

        int delay = std::max(50, 200 - (board.getLevel() - 1) * 20);
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
    }

    return 0;
}
