#pragma once

#include <SFML/Graphics.hpp>
#include "Constants.h"


class Projectile {
private:
    sf::Vector2f position;
    sf::Vector2f velocity;
    int          damage;
    bool         active;
    int          ownerType;   

    sf::Sprite*  sprite;

public:
    Projectile(sf::Vector2f pos, sf::Vector2f vel, int damage, int ownerType);
    ~Projectile();

    void update(float dt);
    void render(sf::RenderWindow& window);

    void setSprite(const sf::Texture& tex);

    sf::Vector2f getPosition() const { return position; }
    int          getDamage()   const { return damage; }
    bool         isActive()    const { return active; }
    void         setActive(bool a)   { active = a; }
};