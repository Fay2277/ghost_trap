// ============================================================
// GAME_SYSTEM.HPP : Game loop declarations
// Scene is the common interface for gameplay screens. GameSystem owns the currently displayed scene.
// Comments explain what the code does without changing gameplay.
// ============================================================

#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
class Scene {
public:
 virtual ~Scene() = default;
 virtual void load() = 0;
 virtual void unload() {}
 virtual void update(float dt) = 0;
 virtual void render(sf::RenderWindow& window) = 0;
 virtual void handle_event(const sf::Event& event,sf::RenderWindow& window) = 0;
};
class GameSystem {
public:
 static void set_active_scene(std::shared_ptr<Scene> scene);
 static void start(unsigned int width,unsigned int height,const std::string& name);
private:
 static std::shared_ptr<Scene> active_scene;
};
