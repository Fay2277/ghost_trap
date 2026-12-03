// ============================================================
// PORTAL.CPP : Portal drawing
// Draws the brown destination door and its handle.
// Comments explain what the code does without changing gameplay.
// ============================================================

#include "portal.hpp"
#include <memory>
Portal::Portal() : Entity(std::unique_ptr<sf::Shape>(new sf::RectangleShape(sf::Vector2f(43.f,54.f)))),_cell{3,1} {
 _shape->setFillColor(sf::Color(121,63,38));
 _shape->setOutlineColor(sf::Color(70,33,22));
 _shape->setOutlineThickness(3.f);
 _shape->setOrigin(21.5f,27.f);
}

// Move this character to the specified grid cell.
void Portal::set_cell(Cell c,const Grid& grid) { _cell=c;set_position(grid.center(c)); }

// Return the current grid cell of this object.
Cell Portal::cell() const { return _cell; }

// Draw the object or scene onto the SFML window.
void Portal::render(sf::RenderWindow& window) const {
 Entity::render(window);
 sf::CircleShape knob(4.f);
 knob.setFillColor(sf::Color(248,203,92));
 knob.setPosition(get_position().x+9.f,get_position().y-4.f);
 window.draw(knob);
}
