#pragma once
#include "../Tower.h"

class SlowTower : public Tower {
private:
    float pulseTimer; 

public:
    SlowTower(sf::Vector2f pos);

    void update(float dt, Enemy** enemies, int enemyCount) override;
    void attack(Enemy** enemies, int count, float dt) override;
    void render(sf::RenderWindow& window) override;
};