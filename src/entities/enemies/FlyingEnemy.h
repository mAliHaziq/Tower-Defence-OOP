#pragma once
#include "../Enemy.h"

class FlyingEnemy : public Enemy {
private:
    sf::Vector2f targetPos;
    bool         reachedBase;  

public:
    FlyingEnemy(sf::Vector2f pos, sf::Vector2f basePos);
    void move(float dt) override;
    void takeDamage(int amount) override;
    void update(float dt);

    bool hasReachedBase() const { return reachedBase; }
};