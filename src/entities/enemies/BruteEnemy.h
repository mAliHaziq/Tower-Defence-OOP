#pragma once
#include "../Enemy.h"

class BruteEnemy : public Enemy {
public:
    BruteEnemy(sf::Vector2f pos);
    void move(float dt);
    void takeDamage(int amount) override;
    void update(float dt);
};