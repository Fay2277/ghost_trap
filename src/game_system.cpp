// ============================================================
// GAME_SYSTEM.CPP : Game loop implementation
// Reads keyboard and mouse events, updates gameplay using elapsed time and draws the scene every frame.
// ============================================================

#include "game_system.hpp"
std::shared_ptr<Scene> GameSystem::active_scene;

// Select which game scene should be displayed.
void GameSystem::set_active_scene(std::shared_ptr<Scene> scene) { active_scene=scene; }

// Create the SFML window and keep running until the player closes it.
void GameSystem::start(unsigned int width,unsigned int height,const std::string& name) {
 sf::RenderWindow window(sf::VideoMode(width,height),name);
 window.setFramerateLimit(60);
 sf::Clock clock;
 while(window.isOpen()) {
  sf::Event event;
  while(window.pollEvent(event)) {
   if(event.type==sf::Event::Closed) window.close();
   if(event.type==sf::Event::KeyPressed && event.key.code==sf::Keyboard::Escape) window.close();
   if(window.isOpen() && active_scene) active_scene->handle_event(event,window);
  }
  float dt=clock.restart().asSeconds();
  if(!window.isOpen()) break;
  if(active_scene) active_scene->update(dt);
  window.clear(sf::Color(28,29,43));
  if(active_scene) active_scene->render(window);
  window.display();
 }
 if(active_scene) active_scene->unload();
}
