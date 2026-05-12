#pragma once
#include "../Enemy.h"

class TankEnemy : public Enemy {
public:
    TankEnemy(sf::Vector2f pos);
    void move(float dt) override;
    void takeDamage(int amount) override;
    void update(float dt);
};