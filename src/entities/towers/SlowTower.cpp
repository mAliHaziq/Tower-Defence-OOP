#include "SlowTower.h"

SlowTower::SlowTower(sf::Vector2f pos)
    : Tower(pos, SLOW_RANGE, 1.0f, SLOW_DAMAGE, SLOW_COST),
      pulseTimer(0.0f)
{
    towerType = TOWER_SLOW;
}

void SlowTower::update(float dt, Enemy** enemies, int enemyCount) {
    if (fireCooldown > 0.0f) fireCooldown -= dt;
}

void SlowTower::attack(Enemy** enemies, int count, float dt) {
    if (fireCooldown > 0.0f) return;

    for (int i = 0; i < count; i++) {
        if (!enemies[i] || !enemies[i]->isActive() || !enemies[i]->isAlive()) continue;
        if (distanceTo(enemies[i]->getPosition()) <= range)
            enemies[i]->applySlow(SLOW_FACTOR, SLOW_DURATION);
    }

    fireCooldown = 1.0f;  
}

void SlowTower::render(sf::RenderWindow& window) {
    Tower::render(window);
}