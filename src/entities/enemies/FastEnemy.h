#pragma once
#include "../Enemy.h"

class FastEnemy : public Enemy {
public:
    FastEnemy(sf::Vector2f pos);
    void move(float dt) override;
    void takeDamage(int amount) override;
    void update(float dt);
};