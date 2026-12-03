// ============================================================
// ENTITY.CPP : Base entity functions
// Moves and draws an entity. Derived classes can override these functions.
// Comments explain what the code does without changing gameplay.
// ============================================================

#include "entity.hpp"
#include <utility>
Entity::Entity(std::unique_ptr<sf::Shape> shape) : _shape(std::move(shape)) {}

// Advance the game according to the time since the previous frame.
void Entity::update(float dt) { (void)dt; }

// Draw the object or scene onto the SFML window.
void Entity::render(sf::RenderWindow& window) const { window.draw(*_shape); }

// Update the shape position in window coordinates.
void Entity::set_position(sf::Vector2f position) { _shape->setPosition(position); }

// Read the shape position in window coordinates.
sf::Vector2f Entity::get_position() const { return _shape->getPosition(); }
