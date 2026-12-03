// ============================================================
// SCENES.HPP : Gameplay scene declarations
// Keeps track of levels, remaining walls, timer, pause, victory and defeat.
// Comments explain what the code does without changing gameplay.
// ============================================================

#pragma once
#include "game_system.hpp"
#include "grid.hpp"
#include "ghost.hpp"
#include "portal.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>

class MazeScene : public Scene {
public:

// Load the game resources and begin at level one.
    void load() override;

// Advance the game according to the time since the previous frame.
    void update(float dt) override; // Declaration only

// Draw the object or scene onto the SFML window.
    void render(sf::RenderWindow& window) override;

// Handle player keyboard input and mouse clicks.
    void handle_event(const sf::Event& event, sf::RenderWindow& window) override;
private:
    Grid grid;
    Ghost ghost;
    Portal portal;
    sf::Font font;
    bool font_loaded = false;

    // Each sound needs a buffer to store the WAV data.
    // The sf::Sound object plays the data in its buffer.
    sf::SoundBuffer place_buffer;
    sf::SoundBuffer remove_buffer;
    sf::SoundBuffer move_buffer;
    sf::SoundBuffer win_buffer;
    sf::SoundBuffer lose_buffer;
    sf::SoundBuffer button_buffer;

    sf::Sound place_sound;
    sf::Sound remove_sound;
    sf::Sound move_sound;
    sf::Sound win_sound;
    sf::Sound lose_sound;
    sf::Sound button_sound;

    // Sounds can be turned on or off with the M key.
    bool sound_enabled = true;

    // Read a WAV file from the project's assets/sounds folder.
    void load_sound(sf::SoundBuffer& buffer, sf::Sound& sound,
                    const std::string& filename);

    // Play a sound only when sound is enabled.
    void play_sound(sf::Sound& sound);

    int level = 1;
    int max_walls = 0;
    int active_walls = 0;
    float ghost_interval = 1.5f;
    float timer = 0.0f;

    bool paused = false;
    bool won = false;
    bool lost = false;
    
    bool in_main_menu = true; // Starts true so the game opens on the Main Menu
	bool hard_mode = true; // Starts true because it is the current default mode as of writing
	bool in_rules = false; // Starts false because the rules is not shown by default
	bool multiplayer_mode = false; // Starts false because the game is single-player by default

    void draw_main_menu(sf::RenderWindow& window);
    void draw_pause_menu(sf::RenderWindow& window);
	void draw_rules(sf::RenderWindow& window);


// Reset gameplay values and configure the ghost, portal and obstacles for this level.
    void start_level(int new_level);

// Ask the pathfinder for a route and move the ghost one cell along it.
    void move_ghost();

// Move the ghost manually for the second player in multiplayer mode.
    void move_ghost_player(sf::Keyboard::Key key);

// Check whether the ghost still has a path to the portal. No path means the player wins.
    void check_trap();

// Display readable text at the requested position.
    void draw_text(sf::RenderWindow& window, const sf::String& message,
                   float x, float y, unsigned int size, sf::Color color,
                   bool centered = false);

// Draw a clickable rectangular button and its label.
    void draw_button(sf::RenderWindow& window, sf::FloatRect rect,
                     const sf::String& caption);
};
