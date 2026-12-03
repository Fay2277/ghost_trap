// ============================================================
// ENTITY.HPP : Base entity class
// Stores the SFML shape shared by drawable game objects such as the ghost and portal.
// Comments explain what the code does without changing gameplay.
// ============================================================

#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
class Entity {
public:
 explicit Entity(std::unique_ptr<sf::Shape> shape);
 virtual ~Entity() = default;
 virtual void update(float dt);
 virtual void render(sf::RenderWindow& window) const;

// Update the shape position in window coordinates.
 void set_position(sf::Vector2f position);

// Read the shape position in window coordinates.
 sf::Vector2f get_position() const;
protected:
 std::unique_ptr<sf::Shape> _shape;
};
