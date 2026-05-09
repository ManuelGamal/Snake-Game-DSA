#include "renderer.h"
#include <ncurses.h>
#include <string>

Renderer::Renderer(int width, int height) : width(width), height(height) {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_GREEN,  COLOR_BLACK);
        init_pair(2, COLOR_RED,    COLOR_BLACK);
        init_pair(3, COLOR_YELLOW, COLOR_BLACK);
        init_pair(4, COLOR_CYAN,   COLOR_BLACK);
        init_pair(5, COLOR_WHITE,  COLOR_BLACK);
    }
}

Renderer::~Renderer() { endwin(); }

void Renderer::drawBorder() {
    attron(COLOR_PAIR(5));
    for (int x = 0; x <= width + 1; x++) {
        mvaddch(0, x, '#');
        mvaddch(height + 1, x, '#');
    }
    for (int y = 0; y <= height + 1; y++) {
        mvaddch(y, 0, '#');
        mvaddch(y, width + 1, '#');
    }
    attroff(COLOR_PAIR(5));
}

void Renderer::drawHUD(int score, int level) {
    attron(COLOR_PAIR(3));
    mvprintw(height + 2, 1, "Score: %-6d  Level: %d  [P]ause [R]estart [Q]uit", score, level);
    attroff(COLOR_PAIR(3));
}

void Renderer::drawGame(const Board& board, const Snake& snake) {
    clear();
    drawBorder();

    attron(COLOR_PAIR(2));
    Point food = board.getFood().getPosition();
    mvaddch(food.y + 1, food.x + 1, '@');
    attroff(COLOR_PAIR(2));

    const auto& body = snake.getBody();
    for (size_t i = 0; i < body.size(); i++) {
        attron(COLOR_PAIR(i == 0 ? 4 : 1));
        mvaddch(body[i].y + 1, body[i].x + 1, i == 0 ? 'O' : 'o');
        attroff(COLOR_PAIR(i == 0 ? 4 : 1));
    }

    drawHUD(board.getScore(), board.getLevel());
    refresh();
}

void Renderer::drawStartScreen() {
    clear();
    int cy = height / 2;
    attron(COLOR_PAIR(4));
    mvprintw(cy - 1, width / 2 - 5, "SNAKE GAME");
    attroff(COLOR_PAIR(4));
    attron(COLOR_PAIR(3));
    mvprintw(cy + 1, width / 2 - 10, "Press any arrow key to start");
    attroff(COLOR_PAIR(3));
    refresh();
}

void Renderer::drawGameOver(int score, int level) {
    attron(COLOR_PAIR(2));
    mvprintw(height / 2,     width / 2 - 5, "GAME OVER");
    attroff(COLOR_PAIR(2));
    attron(COLOR_PAIR(3));
    mvprintw(height / 2 + 1, width / 2 - 8, "Score: %d  Level: %d", score, level);
    mvprintw(height / 2 + 2, width / 2 - 8, "[R] Restart  [Q] Quit");
    attroff(COLOR_PAIR(3));
    refresh();
}

void Renderer::drawPaused() {
    attron(COLOR_PAIR(4));
    mvprintw(height / 2, width / 2 - 4, "-- PAUSED --");
    attroff(COLOR_PAIR(4));
    refresh();
}
