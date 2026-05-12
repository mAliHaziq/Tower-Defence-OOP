#pragma once

#include "../Enemy.h"


class BasicEnemy : public Enemy {
public:
    BasicEnemy(sf::Vector2f pos);

    void move(float dt) override;
    void takeDamage(int amount) override;
    void update(float dt) ;
};