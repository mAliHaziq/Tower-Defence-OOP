#pragma once
#include "../Tower.h"

class SpikeTrap : public Tower {
public:
    SpikeTrap(sf::Vector2f pos);

    void update(float dt, Enemy** enemies, int enemyCount) override;
    void attack(Enemy** enemies, int count, float dt) override;
    void render(sf::RenderWindow& window) override;
};