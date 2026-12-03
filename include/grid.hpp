// ============================================================
// GRID.HPP : Grid declarations
// Stores the player walls and permanent walls between adjacent cells. A wall blocks an EDGE, not a whole square.
// Comments explain what the code does without changing gameplay.
// ============================================================

#pragma once
#include <SFML/Graphics.hpp>
#include "game_parameters.hpp"
struct Cell { int x; int y; };
class Grid {
public:
    Grid();

// Clear the previous level walls so a new board starts empty.
    void reset();

// Return true only if the cell coordinates are within the grid.
    bool inside(Cell cell) const;

// Convert a grid cell into the pixel coordinates of its centre.
    sf::Vector2f center(Cell cell) const;

// Return true if an edge is blocked by a player or permanent wall.
    bool blocked(Cell from, Cell to) const;
    // Returns 1 when a wall is placed, -1 when removed, 0 when unchanged.

// Find the grid edge nearest the mouse click. Add or remove a wall if the rules allow it.
    int click_edge(sf::Vector2f mouse, Cell portal, int active_walls, int maximum_walls);

// Place a permanent obstacle that the player cannot remove.
    void add_fixed_wall(Cell a, Cell b);

// Draw the object or scene onto the SFML window.
    void render(sf::RenderWindow& window) const;
private:
    bool vertical[Parameters::rows][Parameters::columns - 1];
    bool horizontal[Parameters::rows - 1][Parameters::columns];
    bool fixed_vertical[Parameters::rows][Parameters::columns - 1];
    bool fixed_horizontal[Parameters::rows - 1][Parameters::columns];
};
