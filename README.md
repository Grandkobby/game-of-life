# Game of Life

Conway's Game of Life, written in C++ with SFML 3.

## Controls
- Left click a cell to toggle it
- Start, Stop and Reset buttons run, pause and clear the grid

## Build (Windows, MSYS2 UCRT64)
Download SFML 3 and put its `include` and `lib` folders in `sfml/`. Then run:

```
g++ -Isfml/include -Lsfml/lib src/*.cpp -lsfml-graphics -lsfml-window -lsfml-system -o main.exe
```

Copy the SFML DLLs from SFML's `bin` folder next to `main.exe`, then run it from the project root.