// ============================================================
// PATHFINDING.HPP : Pathfinding declarations
// Provides the shortest path from the ghost to the portal.
// Comments explain what the code does without changing gameplay.
// ============================================================

#pragma once
#include "grid.hpp"
#include <vector>
class Pathfinding {
public:
 static std::vector<Cell> shortest_path(const Grid& grid,Cell start,Cell finish);
};
