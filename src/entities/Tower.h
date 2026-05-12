#pragma once

#include <SFML/Graphics.hpp>
#include "Entity.h"
#include "../Constants.h"
#include "Enemy.h"


class Tower : public Entity {
protected:
    float range;
    float fireRate;
    float fireCooldown;
    int   damage;
    int   cost;
    int   towerType;

    sf::Sprite* sprite;

public:
    Tower(sf::Vector2f pos, float range, float fireRate, int damage, int cost);
    virtual ~Tower();

    virtual void attack(Enemy** enemies, int count, float dt) = 0;
    virtual void update(float dt, Enemy** enemies, int enemyCount) = 0;
    virtual void render(sf::RenderWindow& window) override;

    void renderRange(sf::RenderWindow& window);

    int   getCost()      const { return cost; }
    float getRange()     const { return range; }
    int   getDamage()    const { return damage; }
    int   getTowerType() const { return towerType; }

    void setSprite(const sf::Texture& tex);

protected:
    Enemy* findFirstInRange(Enemy** enemies, int count);
    float  distanceTo(sf::Vector2f other) const;
    sf::Vector2f predictAimVelocity(Enemy* target, float projectileSpeed) const;
};