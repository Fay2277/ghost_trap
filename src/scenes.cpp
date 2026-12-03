// ============================================================
// SCENES.CPP : Gameplay scene implementation
// Sets up each level, moves the ghost, checks win and lose conditions, draws the interface and processes player input.
// Comments explain what the code does without changing gameplay.
// ============================================================

#include "scenes.hpp"
#include "pathfinding.hpp"
#include "game_parameters.hpp"
#include <algorithm>
#include <string>
#include <vector>


// Find a sound file and connect it to its sound player.
// CMake copies assets beside the finished game executable.
void MazeScene::load_sound(sf::SoundBuffer& buffer, sf::Sound& sound,
    const std::string& filename) {
    std::string file = "assets/sounds/" + filename;

    // Also try parent folders when Visual Studio uses another working directory.
    if (!buffer.loadFromFile(file)) {
        if (!buffer.loadFromFile("../" + file)) {
            buffer.loadFromFile("../../" + file);
        }
    }

    // The buffer stays alive as a member of MazeScene.
    sound.setBuffer(buffer);
    sound.setVolume(55.0f);
}

// Play the sound from the beginning.
void MazeScene::play_sound(sf::Sound& sound) {
    if (!sound_enabled) return;
    sound.stop();
    sound.play();
}

// Load the game resources and begin at level one.
void MazeScene::load() {
    font_loaded = font.loadFromFile("assets/DejaVuSans.ttf");
    if (!font_loaded) font_loaded = font.loadFromFile("../assets/DejaVuSans.ttf");
    if (!font_loaded) font_loaded = font.loadFromFile("../../assets/DejaVuSans.ttf");
    load_sound(place_buffer, place_sound, "place_wall.wav");
    load_sound(remove_buffer, remove_sound, "remove_wall.wav");
    load_sound(move_buffer, move_sound, "ghost_move.wav");
    load_sound(win_buffer, win_sound, "win.wav");
    load_sound(lose_buffer, lose_sound, "lose.wav");
    load_sound(button_buffer, button_sound, "button.wav");

    in_main_menu = true;

    start_level(1);
}


// Reset gameplay values and configure the ghost, portal and obstacles for this level.
void MazeScene::start_level(int new_level) {
    level = new_level;
    grid.reset();
    timer = 0.0f;
    paused = false;
    won = false;
    lost = false;
    active_walls = 0;

    if (level == 1) {
        ghost.set_cell({ 0, 4 }, grid);
        portal.set_cell({ 5, 0 }, grid);
        max_walls = 4;
        ghost_interval = 2.4f;
        grid.add_fixed_wall({ 1, 2 }, { 2, 2 });
        grid.add_fixed_wall({ 3, 1 }, { 3, 2 });
    }
    else if (level == 2) {
        ghost.set_cell({ 0, 2 }, grid);
        portal.set_cell({ 5, 3 }, grid);
        max_walls = 4;
        ghost_interval = 2.0f;
        grid.add_fixed_wall({ 1, 1 }, { 2, 1 });
        grid.add_fixed_wall({ 2, 2 }, { 3, 2 });
        grid.add_fixed_wall({ 3, 3 }, { 3, 4 });
    }
    else if (level == 3) {
        ghost.set_cell({ 1, 4 }, grid);
        portal.set_cell({ 5, 0 }, grid);
        max_walls = 3;
        ghost_interval = 1.8f;
        grid.add_fixed_wall({ 2, 1 }, { 2, 2 });
        grid.add_fixed_wall({ 3, 2 }, { 4, 2 });
        grid.add_fixed_wall({ 1, 2 }, { 2, 2 });
    }
    else if (level == 4) {
        ghost.set_cell({ 0, 0 }, grid);
        portal.set_cell({ 5, 4 }, grid);
        max_walls = 3;
        ghost_interval = 1.5f;
        grid.add_fixed_wall({ 1, 0 }, { 1, 1 });
        grid.add_fixed_wall({ 2, 1 }, { 3, 1 });
        grid.add_fixed_wall({ 3, 2 }, { 3, 3 });
        grid.add_fixed_wall({ 4, 3 }, { 5, 3 });
    }
    else if (level == 5) {
        ghost.set_cell({ 0, 4 }, grid);
        portal.set_cell({ 5, 0 }, grid);
        max_walls = 3;
        ghost_interval = 1.25f;
        grid.add_fixed_wall({ 1, 3 }, { 2, 3 });
        grid.add_fixed_wall({ 2, 1 }, { 2, 2 });
        grid.add_fixed_wall({ 3, 2 }, { 4, 2 });
        grid.add_fixed_wall({ 4, 3 }, { 4, 4 });
        grid.add_fixed_wall({ 1, 1 }, { 1, 2 });
    }
    else if (level == 6) {
        ghost.set_cell({ 0, 2 }, grid);
        portal.set_cell({ 5, 2 }, grid);
        max_walls = 3;
        ghost_interval = 1.1f;
        grid.add_fixed_wall({ 1, 1 }, { 1, 2 });
        grid.add_fixed_wall({ 2, 3 }, { 3, 3 });
        grid.add_fixed_wall({ 3, 1 }, { 4, 1 });
    }
    else if (level == 7) {
        ghost.set_cell({ 1, 0 }, grid);
        portal.set_cell({ 4, 4 }, grid);
        max_walls = 2;
        ghost_interval = 0.95f;
        grid.add_fixed_wall({ 0, 2 }, { 1, 2 });
        grid.add_fixed_wall({ 2, 1 }, { 2, 2 });
        grid.add_fixed_wall({ 3, 3 }, { 4, 3 });
        grid.add_fixed_wall({ 4, 1 }, { 5, 1 });
    }
    else if (level == 8) {
        ghost.set_cell({ 2, 2 }, grid);
        portal.set_cell({ 5, 0 }, grid);
        max_walls = 3;
        ghost_interval = 0.8f;
        grid.add_fixed_wall({ 1, 2 }, { 1, 3 });
        grid.add_fixed_wall({ 2, 3 }, { 3, 3 });
        grid.add_fixed_wall({ 4, 2 }, { 5, 2 });
    }
    else if (level == 9) {
        ghost.set_cell({ 0, 0 }, grid);
        portal.set_cell({ 3, 2 }, grid);
        max_walls = 3;
        ghost_interval = 0.7f;
        grid.add_fixed_wall({ 1, 0 }, { 1, 1 });
        grid.add_fixed_wall({ 2, 3 }, { 2, 4 });
        grid.add_fixed_wall({ 4, 1 }, { 5, 1 });
        grid.add_fixed_wall({ 4, 3 }, { 5, 3 });
    }
    else {
        ghost.set_cell({ 0, 4 }, grid);
        portal.set_cell({ 5, 0 }, grid);
        max_walls = 2;
        ghost_interval = 0.65f;
        grid.add_fixed_wall({ 1, 2 }, { 1, 3 });
        grid.add_fixed_wall({ 2, 1 }, { 3, 1 });
        grid.add_fixed_wall({ 3, 2 }, { 3, 3 });
        grid.add_fixed_wall({ 4, 0 }, { 4, 1 });
    }



// Make Easy Mode slower and give player extra walls per level
    if (!hard_mode) {
        max_walls += 1;
    }

}


// Check whether the ghost still has a path to the portal. No path means the player wins.
void MazeScene::check_trap() {
    std::vector<Cell> path = Pathfinding::shortest_path(grid, ghost.cell(), portal.cell());
    if (path.empty() && !won) {
        won = true;
        play_sound(win_sound);
    }
}


// Ask the pathfinder for a route and move the ghost one cell along it.
void MazeScene::move_ghost() {
    if (in_main_menu || paused || won || lost) return;
    std::vector<Cell> path = Pathfinding::shortest_path(grid, ghost.cell(), portal.cell());
    if (path.empty()) {
        won = true;
        play_sound(win_sound);
        return;
    }

    if (path.size() > 1) {
        ghost.set_cell(path[1], grid);
        play_sound(move_sound);
    }

    if (ghost.cell().x == portal.cell().x && ghost.cell().y == portal.cell().y) {
        lost = true;
        play_sound(lose_sound);
    }
}


// Move the ghost manually for the second player in multiplayer mode.
void MazeScene::move_ghost_player(sf::Keyboard::Key key) {
    if (!multiplayer_mode || paused || won || lost || in_main_menu) return;

    Cell current = ghost.cell();
    Cell next = current;
    if (key == sf::Keyboard::Up) --next.y;
    else if (key == sf::Keyboard::Down) ++next.y;
    else if (key == sf::Keyboard::Left) --next.x;
    else if (key == sf::Keyboard::Right) ++next.x;
    else return;

    if (!grid.inside(next) || grid.blocked(current, next)) return;

    ghost.set_cell(next, grid);
    play_sound(move_sound);

    if (next.x == portal.cell().x && next.y == portal.cell().y) {
        lost = true;
        play_sound(lose_sound);
    }
}


// Advance the game according to the time since the previous frame.
void MazeScene::update(float dt) {
    if (!hard_mode || multiplayer_mode || in_main_menu || paused || won || lost) return;
    timer += std::min(dt, 0.1f);
    if (timer >= ghost_interval) {
        timer = 0.0f;
        move_ghost();
    }
}


// Handle player keyboard input and mouse clicks.
void MazeScene::handle_event(const sf::Event& event, sf::RenderWindow& window) {
    // Handle Main Menu input first
    if (in_main_menu) {
        if (event.type == sf::Event::KeyPressed &&
            (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Space)) {
            play_sound(button_sound);
            in_main_menu = false;
            start_level(1);
            return;
        }
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mouse = window.mapPixelToCoords(
                sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

            // PLAY EASY MODE button
            if (sf::FloatRect(205.f, 275.f, 240.f, 52.f).contains(mouse)) {
                play_sound(button_sound);
                hard_mode = false;
                multiplayer_mode = false;
                in_main_menu = false;
                start_level(1);
            }
            // PLAY HARD MODE button
            else if (sf::FloatRect(205.f, 342.f, 240.f, 52.f).contains(mouse)) {
                play_sound(button_sound);
                hard_mode = true;
                multiplayer_mode = false;
                in_main_menu = false;
                start_level(1);
            }
            // PLAY MULTIPLAYER button
            else if (sf::FloatRect(205.f, 409.f, 240.f, 52.f).contains(mouse)) {
                play_sound(button_sound);
                multiplayer_mode = true;
                hard_mode = true;
                in_main_menu = false;
                start_level(1);
            }
            // RULES button 
            else if (sf::FloatRect(205.f, 476.f, 240.f, 52.f).contains(mouse)) {
                play_sound(button_sound);
                in_rules = true;
                in_main_menu = false;
            }
            // QUIT button
            else if (sf::FloatRect(205.f, 543.f, 240.f, 52.f).contains(mouse)) {
                play_sound(button_sound);
                window.close();
            }
        }

        return;
    }

    if (in_rules) {
        if (event.type == sf::Event::KeyPressed &&
            (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Space)) {
            play_sound(button_sound);
            in_rules = false;
            in_main_menu = true;
            return;
        }
        if (event.type == sf::Event::MouseButtonPressed &&
            event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mouse = window.mapPixelToCoords(
                sf::Vector2i(event.mouseButton.x, event.mouseButton.y));

            // BACK TO MAIN MENU button
            if (sf::FloatRect(205.f, 543.f, 240.f, 52.f).contains(mouse)) {
                play_sound(button_sound);
                in_rules = false;
                in_main_menu = true;
            }
        }
        return;
    }

    if (event.type == sf::Event::KeyPressed) {
        if (multiplayer_mode) {
            move_ghost_player(event.key.code);
        }
        if (event.key.code == sf::Keyboard::M) {
            sound_enabled = !sound_enabled;
        }
        if (event.key.code == sf::Keyboard::R) {
            play_sound(button_sound);
            start_level(level);
        }
        if (event.key.code == sf::Keyboard::P && !won && !lost) {
            paused = !paused;
            play_sound(button_sound);
        }
        if (event.key.code == sf::Keyboard::N && won && level < Parameters::total_levels) {
            play_sound(button_sound);
            start_level(level + 1);
        }
    }

    if (event.type != sf::Event::MouseButtonPressed ||
        event.mouseButton.button != sf::Mouse::Left) return;

    sf::Vector2f mouse = window.mapPixelToCoords(
        sf::Vector2i(event.mouseButton.x, event.mouseButton.y));


    // Handle Pause Menu overlay buttons when paused
    if (paused && !won && !lost) {
        // RESUME button
        if (sf::FloatRect(205.f, 275.f, 240.f, 48.f).contains(mouse)) {
            play_sound(button_sound);
            paused = false;
            return;
        }
        // RESTART LEVEL button
        if (sf::FloatRect(205.f, 338.f, 240.f, 48.f).contains(mouse)) {
            play_sound(button_sound);
            start_level(level);
            return;
        }
        // MAIN MENU button
        if (sf::FloatRect(205.f, 401.f, 240.f, 48.f).contains(mouse)) {
            play_sound(button_sound);
            paused = false;
            in_main_menu = true;
            return;
        }
    }
	//PAUSE button and RESTART LEVEL button are always available in the top bar
    if (sf::FloatRect(350.f, 77.f, 112.f, 45.f).contains(mouse)) {
        if (!won && !lost) {
            paused = !paused;
            play_sound(button_sound);
        }
        return;
    }
    if (sf::FloatRect(474.f, 77.f, 136.f, 45.f).contains(mouse)) {
        play_sound(button_sound);
        start_level(level);
        return;
    }
    if (won && level < Parameters::total_levels &&
        sf::FloatRect(185.f, 386.f, 280.f, 55.f).contains(mouse)) {
        play_sound(button_sound);
        start_level(level + 1);
        return;
    }
    if (lost && sf::FloatRect(185.f, 476.f, 280.f, 52.f).contains(mouse)) {
        play_sound(button_sound);
        start_level(level);
        return;
	}
    if (paused || won || lost) return;

    int change = grid.click_edge(mouse, portal.cell(), active_walls, max_walls);
    if (change == 0) return;
    active_walls += change;

    // +1 means a new wall; -1 means a wall was removed.
    if (change == 1) {
        play_sound(place_sound);
    }
    else {
        play_sound(remove_sound);
    }

    check_trap();
    // Every wall placement advances the ghost by one step.
    // Removing a wall does not give the ghost a free step.
    if (change == 1 && !won && !multiplayer_mode) {
        move_ghost();
        timer = 0.0f;
    }
}


// Display readable text at the requested position.
void MazeScene::draw_text(sf::RenderWindow& window,
    const sf::String& message, float x, float y,
    unsigned int size, sf::Color color, bool centered) {
    if (!font_loaded) return;
    sf::Text text(message, font, size);
    text.setFillColor(color);
    if (centered) {
        sf::FloatRect bounds = text.getLocalBounds();
        text.setOrigin(bounds.left + bounds.width / 2.f, 0.f);
    }
    text.setPosition(x, y);
    window.draw(text);
}


// Draw a clickable rectangular button and its label.
void MazeScene::draw_button(sf::RenderWindow& window,
    sf::FloatRect rect, const sf::String& caption) {
    sf::RectangleShape box(sf::Vector2f(rect.width, rect.height));
    box.setPosition(rect.left, rect.top);
    box.setFillColor(sf::Color(56, 67, 91));
    box.setOutlineThickness(1.5f);
    box.setOutlineColor(sf::Color(125, 148, 183));
    window.draw(box);
    draw_text(window, caption, rect.left + rect.width / 2.f,
              rect.top + 8.f, 19, sf::Color::White, true);
}
// Draw the object or scene onto the SFML window.
void MazeScene::render(sf::RenderWindow& window) {
    // Draw Main Menu screen
    if (in_main_menu) {
        sf::RectangleShape bg(sf::Vector2f(650.f, 650.f));
        bg.setFillColor(sf::Color(14, 18, 31));
        window.draw(bg);
        draw_text(window, "GHOST TRAP", 325.f, 145.f, 48,
            sf::Color(241, 242, 250), true);
        draw_text(window, "Place walls to block the ghost from the portal",
            325.f, 215.f, 18, sf::Color(196, 210, 228), true);
        draw_button(window, sf::FloatRect(205.f, 275.f, 240.f, 52.f), "PLAY EASY MODE");
        draw_button(window, sf::FloatRect(205.f, 342.f, 240.f, 52.f), "PLAY HARD MODE");
        draw_button(window, sf::FloatRect(205.f, 409.f, 240.f, 52.f), "MULTIPLAYER");
        draw_button(window, sf::FloatRect(205.f, 476.f, 240.f, 52.f), "RULES");
        draw_button(window, sf::FloatRect(205.f, 543.f, 240.f, 52.f), "QUIT");
            
        return;
    }
    else if (in_rules) {
        sf::RectangleShape bg(sf::Vector2f(650.f, 650.f));
        bg.setFillColor(sf::Color(14, 18, 31));
        window.draw(bg);

        draw_text(window, "HOW TO PLAY", 325.f, 90.f, 38,
            sf::Color(241, 242, 250), true);

        draw_text(window, "OBJECTIVE", 325.f, 165.f, 22,
            sf::Color(119, 241, 177), true);

        draw_text(window, "Place walls to block the ghost from reaching the portal.",
            325.f, 200.f, 16, sf::Color(216, 223, 240), true);

        draw_text(window, "CONTROLS", 325.f, 260.f, 22,
            sf::Color(119, 241, 177), true);

        draw_text(window, "Left-click an open edge to place a wall.",
            325.f, 295.f, 17, sf::Color(216, 223, 240), true);

        draw_text(window, "Left-click one of your blue walls to remove it.",
            325.f, 325.f, 17, sf::Color(216, 223, 240), true);

        draw_text(window, "P: Pause or resume     R: Restart level",
            325.f, 365.f, 17, sf::Color(216, 223, 240), true);

        draw_text(window, "M: Toggle sound     Esc: Exit tutorial",
            325.f, 395.f, 17, sf::Color(216, 223, 240), true);

        draw_text(window, "MULTIPLAYER", 325.f, 445.f, 22,
            sf::Color(119, 241, 177), true);

        draw_text(window, "Player 1 places and removes walls.",
            325.f, 475.f, 16, sf::Color(216, 223, 240), true);

        draw_text(window, "Player 2 moves the ghost with the arrow keys.",
            325.f, 500.f, 16, sf::Color(216, 223, 240), true);

        draw_button(window, sf::FloatRect(205.f, 543.f, 240.f, 52.f), "BACK TO MAIN MENU");
        
		return;
    }
	//draw the game scene
    draw_text(window, "GHOST TRAP", 325.f, 17.f, 38,
        sf::Color(241, 242, 250), true);
    draw_text(window, "Level " + std::to_string(level) + "/10",
        34.f, 83.f, 20, sf::Color::White);
    draw_text(window, "Walls: " + std::to_string(active_walls) + "/" + std::to_string(max_walls),
        155.f, 83.f, 19, sf::Color(255, 222, 126));
    draw_button(window, sf::FloatRect(350.f, 77.f, 112.f, 45.f),
        paused ? "RESUME" : "PAUSE");
    draw_button(window, sf::FloatRect(474.f, 77.f, 136.f, 45.f), "RESTART");
    grid.render(window);
    portal.render(window);
    ghost.render(window);
    draw_text(window, "Blue: your walls   Grey: fixed walls", 325.f, 555.f,
        17, sf::Color(216, 223, 240), true);
    draw_text(window, "Click a blue wall to remove it", 325.f, 580.f,
        17, sf::Color(216, 223, 240), true);
    draw_text(window, multiplayer_mode ?
        "Arrows: Move Ghost   P: Pause   R: Restart   M: Sound" :
        "P: Pause   R: Restart   M: Sound   Esc: Exit", 325.f, 609.f,
        15, sf::Color(164, 176, 198), true);

    if (!paused && !won && !lost) {
        if (multiplayer_mode) {
            draw_text(window, "Player 2: Use arrow keys to move the ghost",
                325.f, 529.f, 16, sf::Color(196, 210, 228), true);
        }
        else if (hard_mode) {
            float remaining = std::max(0.f, ghost_interval - timer);
            int tenths = (int)(remaining * 10.f);
        }
        else {
            draw_text(window, "Turn-based: Ghost moves when you place a wall",
                325.f, 529.f, 16, sf::Color(196, 210, 228), true);
        }
        return;
    }


    sf::RectangleShape shade(sf::Vector2f(650.f, 650.f));
    shade.setFillColor(sf::Color(14, 18, 31, 225));
    window.draw(shade);
	//draw pause, win or lose overlay
    if (paused) {
        draw_text(window, "PAUSED", 325.f, 175.f, 43, sf::Color::White, true);
        draw_text(window, "Press P to continue", 325.f, 232.f, 19,
            sf::Color(208, 216, 230), true);
        draw_button(window, sf::FloatRect(205.f, 275.f, 240.f, 48.f), "RESUME");
        draw_button(window, sf::FloatRect(205.f, 275.f, 240.f, 48.f), "RESUME");
        draw_button(window, sf::FloatRect(205.f, 338.f, 240.f, 48.f), "RESTART LEVEL");
        draw_button(window, sf::FloatRect(205.f, 401.f, 240.f, 48.f), "MAIN MENU");
    }
    else if (won) {
        if (level == Parameters::total_levels) {
            draw_text(window, "YOU BEAT THE GAME!", 325.f, 247.f, 32,
                sf::Color(119, 241, 177), true);
            draw_text(window, "All " + std::to_string(Parameters::total_levels) + " levels completed",
                325.f, 317.f, 23, sf::Color::White, true);
        }

        else {
            draw_text(window, "LEVEL COMPLETE!", 325.f, 247.f, 36,
                sf::Color(119, 241, 177), true);
            draw_text(window, "The ghost is trapped", 325.f, 317.f, 23,
                sf::Color::White, true);
            draw_button(window, sf::FloatRect(185.f, 386.f, 280.f, 55.f),
                "NEXT LEVEL");
            draw_text(window, "Or press N", 325.f, 459.f, 19,
                sf::Color(195, 207, 226), true);
        }
    }
    else {
        draw_text(window, "GAME OVER", 325.f, 248.f, 43,
            sf::Color(255, 122, 127), true);
        draw_text(window, "The ghost reached the portal", 325.f, 318.f, 21,
            sf::Color::White, true);
    }
    if (lost || (won && level == Parameters::total_levels)) {
        draw_text(window, "Press R to retry this level", 325.f, 403.f, 21,
            sf::Color(204, 215, 235), true);
        draw_button(window, sf::FloatRect(205.f, 476.f, 240.f, 52.f), "RESTART LEVEL");
    }
}
