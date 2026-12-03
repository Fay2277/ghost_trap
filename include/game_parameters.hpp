// ============================================================
// GAME_PARAMETERS.HPP : Game settings
// Defines the size of the window, the grid and the number of levels. Change these values to adjust the game layout.
// Comments explain what the code does without changing gameplay.
// ============================================================

#pragma once
struct Parameters {
    static const unsigned int game_width = 650;
    static const unsigned int game_height = 650;
    static const int columns = 6;
    static const int rows = 5;
    static const int total_levels = 10;
    static constexpr float cell_size = 76.0f;
    static constexpr float grid_x = 97.0f;
    static constexpr float grid_y = 155.0f;
};
