// ============================================================
// GRID.CPP : Grid rules and drawing
// Checks movement across edges, handles clicks on edges, protects the portal and draws the board.
// Comments explain what the code does without changing gameplay.
// ============================================================

#include "grid.hpp"
#include <cmath>
#include <algorithm>

Grid::Grid() { reset(); }


// Clear the previous level walls so a new board starts empty.
void Grid::reset() {
    for (int y = 0; y < Parameters::rows; y++) {
        for (int x = 0; x < Parameters::columns - 1; x++) {
            vertical[y][x] = false;
            fixed_vertical[y][x] = false;
        }
    }
    for (int y = 0; y < Parameters::rows - 1; y++) {
        for (int x = 0; x < Parameters::columns; x++) {
            horizontal[y][x] = false;
            fixed_horizontal[y][x] = false;
        }
    }
}


// Return true only if the cell coordinates are within the grid.
bool Grid::inside(Cell c) const {
    return c.x >= 0 && c.y >= 0 && c.x < Parameters::columns && c.y < Parameters::rows;
}


// Convert a grid cell into the pixel coordinates of its centre.
sf::Vector2f Grid::center(Cell c) const {
    return sf::Vector2f(Parameters::grid_x + (c.x + 0.5f) * Parameters::cell_size,
                        Parameters::grid_y + (c.y + 0.5f) * Parameters::cell_size);
}


// Return true if an edge is blocked by a player or permanent wall.
bool Grid::blocked(Cell a, Cell b) const {
    if (!inside(a) || !inside(b)) return true;
    if (b.x == a.x + 1 && b.y == a.y) return vertical[a.y][a.x] || fixed_vertical[a.y][a.x];
    if (b.x == a.x - 1 && b.y == a.y) return vertical[a.y][b.x] || fixed_vertical[a.y][b.x];
    if (b.y == a.y + 1 && b.x == a.x) return horizontal[a.y][a.x] || fixed_horizontal[a.y][a.x];
    if (b.y == a.y - 1 && b.x == a.x) return horizontal[b.y][a.x] || fixed_horizontal[b.y][a.x];
    return true;
}


// Place a permanent obstacle that the player cannot remove.
void Grid::add_fixed_wall(Cell a, Cell b) {
    if (!inside(a) || !inside(b)) return;
    if (b.x == a.x + 1 && b.y == a.y) fixed_vertical[a.y][a.x] = true;
    if (b.x == a.x - 1 && b.y == a.y) fixed_vertical[a.y][b.x] = true;
    if (b.y == a.y + 1 && b.x == a.x) fixed_horizontal[a.y][a.x] = true;
    if (b.y == a.y - 1 && b.x == a.x) fixed_horizontal[b.y][a.x] = true;
}


// Find the grid edge nearest the mouse click. Add or remove a wall if the rules allow it.
int Grid::click_edge(sf::Vector2f mouse, Cell portal, int active_walls, int maximum_walls) {
    float best = 12.0f;
    int best_x = -1;
    int best_y = -1;
    bool is_vertical = false;

    for (int y = 0; y < Parameters::rows; y++) {
        for (int x = 0; x < Parameters::columns - 1; x++) {
            float edge_x = Parameters::grid_x + (x + 1) * Parameters::cell_size;
            float top = Parameters::grid_y + y * Parameters::cell_size;
            float near_y = std::max(top, std::min(mouse.y, top + Parameters::cell_size));
            float dx = mouse.x - edge_x;
            float dy = mouse.y - near_y;
            float distance = std::sqrt(dx * dx + dy * dy);
            if (distance < best) {
                best = distance;
                best_x = x;
                best_y = y;
                is_vertical = true;
            }
        }
    }
    for (int y = 0; y < Parameters::rows - 1; y++) {
        for (int x = 0; x < Parameters::columns; x++) {
            float edge_y = Parameters::grid_y + (y + 1) * Parameters::cell_size;
            float left = Parameters::grid_x + x * Parameters::cell_size;
            float near_x = std::max(left, std::min(mouse.x, left + Parameters::cell_size));
            float dx = mouse.x - near_x;
            float dy = mouse.y - edge_y;
            float distance = std::sqrt(dx * dx + dy * dy);
            if (distance < best) {
                best = distance;
                best_x = x;
                best_y = y;
                is_vertical = false;
            }
        }
    }
    if (best_x < 0) return 0;

    // The four edges touching the portal cannot be changed.
    if (is_vertical) {
        if (portal.y == best_y && (portal.x == best_x || portal.x == best_x + 1)) return 0;
        if (fixed_vertical[best_y][best_x]) return 0;
        if (vertical[best_y][best_x]) {
            vertical[best_y][best_x] = false;
            return -1;
        }
        if (active_walls >= maximum_walls) return 0;
        vertical[best_y][best_x] = true;
    } else {
        if (portal.x == best_x && (portal.y == best_y || portal.y == best_y + 1)) return 0;
        if (fixed_horizontal[best_y][best_x]) return 0;
        if (horizontal[best_y][best_x]) {
            horizontal[best_y][best_x] = false;
            return -1;
        }
        if (active_walls >= maximum_walls) return 0;
        horizontal[best_y][best_x] = true;
    }
    return 1;
}


// Draw the object or scene onto the SFML window.
void Grid::render(sf::RenderWindow& window) const {
    sf::RectangleShape tile(sf::Vector2f(Parameters::cell_size - 2.0f, Parameters::cell_size - 2.0f));
    tile.setFillColor(sf::Color(243, 241, 238));
    for (int y = 0; y < Parameters::rows; y++) {
        for (int x = 0; x < Parameters::columns; x++) {
            tile.setPosition(Parameters::grid_x + x * Parameters::cell_size + 1.0f,
                             Parameters::grid_y + y * Parameters::cell_size + 1.0f);
            window.draw(tile);
        }
    }
    sf::RectangleShape line;
    line.setFillColor(sf::Color(20, 20, 26));
    for (int x = 0; x <= Parameters::columns; x++) {
        line.setSize(sf::Vector2f(2.0f, Parameters::rows * Parameters::cell_size + 2.0f));
        line.setPosition(Parameters::grid_x + x * Parameters::cell_size, Parameters::grid_y);
        window.draw(line);
    }
    for (int y = 0; y <= Parameters::rows; y++) {
        line.setSize(sf::Vector2f(Parameters::columns * Parameters::cell_size + 2.0f, 2.0f));
        line.setPosition(Parameters::grid_x, Parameters::grid_y + y * Parameters::cell_size);
        window.draw(line);
    }
    for (int y = 0; y < Parameters::rows; y++) {
        for (int x = 0; x < Parameters::columns - 1; x++) {
            if (!vertical[y][x] && !fixed_vertical[y][x]) continue;
            line.setFillColor(fixed_vertical[y][x] ? sf::Color(95, 97, 110) : sf::Color(60, 155, 238));
            line.setSize(sf::Vector2f(9.0f, Parameters::cell_size - 6.0f));
            line.setPosition(Parameters::grid_x + (x + 1) * Parameters::cell_size - 4.0f,
                             Parameters::grid_y + y * Parameters::cell_size + 3.0f);
            window.draw(line);
        }
    }
    for (int y = 0; y < Parameters::rows - 1; y++) {
        for (int x = 0; x < Parameters::columns; x++) {
            if (!horizontal[y][x] && !fixed_horizontal[y][x]) continue;
            line.setFillColor(fixed_horizontal[y][x] ? sf::Color(95, 97, 110) : sf::Color(60, 155, 238));
            line.setSize(sf::Vector2f(Parameters::cell_size - 6.0f, 9.0f));
            line.setPosition(Parameters::grid_x + x * Parameters::cell_size + 3.0f,
                             Parameters::grid_y + (y + 1) * Parameters::cell_size - 4.0f);
            window.draw(line);
        }
    }
}
