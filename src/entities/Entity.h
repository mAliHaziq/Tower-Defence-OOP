#pragma once

#include <SFML/Graphics.hpp>

class Entity {
protected:
    sf::Vector2f position;
    bool active;

public:
    Entity(sf::Vector2f pos) : position(pos), active(true) {}

    virtual ~Entity() {}
    
    virtual void render(sf::RenderWindow& window) = 0;

    sf::Vector2f getPosition() const { return position; }
    void         setPosition(sf::Vector2f pos) { position = pos; }

    bool isActive() const  { return active; }
    void setActive(bool a) { active = a; }
};