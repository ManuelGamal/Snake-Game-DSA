# Snake Game — C++

Terminal Snake game using ncurses. Demonstrates deque-based snake body, 2D grid board, input queue, and hash-set food spawning.

## Requirements

- C++17 compiler (g++ / clang++)
- ncurses library

## Build & Run

```bash
g++ -std=c++17 -Iinclude src/main.cpp src/snake.cpp src/board.cpp src/food.cpp src/renderer.cpp src/input.cpp -lncurses -o snake
./snake
```

## Run Tests

```bash
g++ -std=c++17 -Iinclude tests/tests.cpp src/snake.cpp src/board.cpp src/food.cpp -o tests && ./tests
```

## Controls

| Key | Action |
|-----|--------|
| Arrow keys / WASD | Move |
| P | Pause |
| R | Restart |
| Q | Quit |

## Architecture

| Module | Data Structure | Complexity |
|--------|---------------|------------|
| Snake body | `std::deque<Point>` | O(1) head insert/tail delete |
| Board grid | Logical 2D bounds | O(1) boundary check |
| Food spawn | `unordered_set` of occupied cells | O(n) occupied lookup |
| Input buffer | `std::queue<Command>` | O(1) enqueue/dequeue |

## Team

- **Engineer 1** — Snake logic (`snake.h/cpp`)
- **Engineer 2** — Board, food, scoring (`board.h/cpp`, `food.h/cpp`)
- **Engineer 3** — Rendering & input (`renderer.h/cpp`, `input.h/cpp`)
- **Engineer 4** — Integration, tests, docs (`main.cpp`, `tests.cpp`, `README.md`)

## AI Usage Declaration

AI assistance was used to scaffold boilerplate class structure and suggest data structure choices. All logic was reviewed, modified, and validated by the team.
