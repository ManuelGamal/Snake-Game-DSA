#include "input.h"
#include <ncurses.h>

void Input::poll() {
    int ch = getch();
    Command cmd = Command::NONE;
    switch (ch) {
        case KEY_UP:    case 'w': case 'W': cmd = Command::UP;      break;
        case KEY_DOWN:  case 's': case 'S': cmd = Command::DOWN;    break;
        case KEY_LEFT:  case 'a': case 'A': cmd = Command::LEFT;    break;
        case KEY_RIGHT: case 'd': case 'D': cmd = Command::RIGHT;   break;
        case 'p': case 'P':                 cmd = Command::PAUSE;   break;
        case 'q': case 'Q':                 cmd = Command::QUIT;    break;
        case 'r': case 'R':                 cmd = Command::RESTART; break;
        default: return;
    }
    if (commands.size() < 4) commands.push(cmd);
}

Command Input::nextCommand() {
    if (commands.empty()) return Command::NONE;
    Command c = commands.front();
    commands.pop();
    return c;
}

bool Input::hasCommand() const { return !commands.empty(); }
