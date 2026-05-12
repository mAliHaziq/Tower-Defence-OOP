#include "SpikeTrap.h"
#include <cmath>

SpikeTrap::SpikeTrap(sf::Vector2f pos)
    : Tower(pos, (float)TILE_SIZE / 2.0f, 1.0f / SPIKE_COOLDOWN, SPIKE_DAMAGE, SPIKE_COST)
{
    towerType = TOWER_SPIKE;
}

void SpikeTrap::update(float dt, Enemy** enemies, int enemyCount) {
    if (fireCooldown > 0.0f) fireCooldown -= dt;
}

void SpikeTrap::attack(Enemy** enemies, int count, float dt) {
    if (fireCooldown > 0.0f) return;

    for (int i = 0; i < count; i++) {
        if (!enemies[i] || !enemies[i]->isActive() || !enemies[i]->isAlive()) continue;
        sf::Vector2f diff = enemies[i]->getPosition() - position;
        float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        if (dist <= range)
            enemies[i]->takeDamage(SPIKE_DAMAGE);
    }

    fireCooldown = SPIKE_COOLDOWN;
}

void SpikeTrap::render(sf::RenderWindow& window) {
    Tower::render(window);
}