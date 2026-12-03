# Ghost Trap: Strategy Challenge (5 levels)

Beginner-friendly C++14 / SFML 2 project using the same separate header/source structure as Tile Maze and Space Invaders.

## Install
1. Extract the ZIP.
2. Copy `lib/SFML` from your **currently working Ghost Trap** project into this project's `ghost_trap/lib/SFML` folder.
3. Open `ghost_trap` using Visual Studio 2022: File > Open > Folder.
4. Wait for CMake to configure, select Build > Build All, then press Ctrl+F5.

The CMakeLists.txt retains the automatic SFML DLL copying fix.

## Gameplay
- Protect the portal: **you cannot place walls directly next to it**.
- Blue edges are your walls. Click an empty internal edge to place a wall; click a blue wall to remove it.
- Grey edges are permanent obstacles and cannot be removed.
- Only a limited number of blue walls may be active at once.
- Every new wall makes the ghost move one step immediately, and the ghost also moves on a timer.
- The ghost always chooses a shortest available path using breadth-first search.
- Trap the ghost so it has no path to the portal before it reaches the portal.
- Five levels have different starting positions, obstacles, limits, and speeds.

## Controls
- Left click an internal edge: place or remove a wall.
- P: pause or resume.
- R: restart the current level.
- N: next level after winning.
- Escape: exit.

## Project layout
- `include/`: C++ headers.
- `src/`: C++ source files.
- `main.cpp`: entry point.
- `assets/`: text resource and license.
- `lib/`: place your existing SFML library here.

The project source was reviewed but not compiled on Windows in this environment.


## Beginner-friendly code comments

Every source and header file includes a description of its purpose.
Important functions also have plain-English comments explaining their jobs.
The gameplay logic has been preserved from the Strategy Challenge version.
The outdated `wall.cpp` implementation has been corrected: wall placement
is handled by `Grid::click_edge`, so `wall.cpp` only includes its header.

To read the code in a helpful order, open:
1. `include/game_parameters.hpp` for the settings.
2. `main.cpp` to see where the program starts.
3. `include/game_system.hpp` and `src/game_system.cpp` for the game loop.
4. `include/grid.hpp` and `src/grid.cpp` for walls and the board.
5. `src/pathfinding.cpp` for the ghost's shortest-path logic.
6. `src/scenes.cpp` for levels, mouse input and win/lose rules.


## Sound effects
This edition includes six original WAV sound effects in `assets/sounds/`:
- `place_wall.wav` when you place a blue wall.
- `remove_wall.wav` when you remove a blue wall.
- `ghost_move.wav` when the ghost advances.
- `win.wav` when the ghost is trapped.
- `lose.wav` when the ghost reaches the portal.
- `button.wav` for pause, restart and next level.

Press **M** to turn sound on or off. Sound playback is handled in `src/scenes.cpp`.
CMake links `sfml-audio` and copies the `assets` folder beside the executable.
SFML audio may require additional runtime DLLs, which the existing CMake runtime
copy step attempts to include. Keep your working SFML 2 library in `lib/SFML`.
