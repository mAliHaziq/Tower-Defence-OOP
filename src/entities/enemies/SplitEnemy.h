#pragma once
#include "../Enemy.h"

class SplitEnemy : public Enemy {
private:
    bool splitTriggered;

public:
    SplitEnemy(sf::Vector2f pos);
    void move(float dt) override;
    void takeDamage(int amount) override;
    void update(float dt);

    bool hasSplit() const { return splitTriggered; }
};