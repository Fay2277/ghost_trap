// ============================================================
// MAIN.CPP : Starting point
// Creates the gameplay scene and starts the SFML window.
// ============================================================

#include "game_system.hpp"
#include "game_parameters.hpp"
#include "scenes.hpp"
#include <memory>
int main() {
 std::shared_ptr<Scene> scene=std::make_shared<MazeScene>();
 scene->load();
 GameSystem::set_active_scene(scene);
 GameSystem::start(Parameters::game_width,Parameters::game_height,"Ghost Trap");
 return 0;
}
