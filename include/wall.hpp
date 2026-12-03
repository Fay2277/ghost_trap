// ============================================================
// WALL.HPP : Wall compatibility header
// Wall placement is performed directly by Grid::click_edge in this version.
// Comments explain what the code does without changing gameplay.
// ============================================================

#pragma once
#include <SFML/Graphics.hpp>
#include "grid.hpp"
class Wall {
public:
 static bool place(Grid& grid,sf::Vector2f mouse);
};
