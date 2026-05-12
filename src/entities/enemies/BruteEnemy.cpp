#include "BruteEnemy.h"
#include <cmath>

BruteEnemy::BruteEnemy(sf::Vector2f pos)
    : Enemy(pos, TANK_HP, FAST_SPEED, TANK_REWARD + FAST_REWARD)
{
    enemyType = ENEMY_SPLIT;   // reusing ENEMY_SPLIT slot, as i changed that quite late
}

void BruteEnemy::update(float dt) {
    Enemy::update(dt);
    move(dt);
}

void BruteEnemy::move(float dt) {
    if (!waypoints || currentWaypoint >= waypointCount) return;
    sf::Vector2f target = waypoints[currentWaypoint];
    sf::Vector2f dir    = target - position;
    float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (dist <= speed * dt) { position = target; currentWaypoint++; }
    else position += (dir / dist) * speed * dt;
}

void BruteEnemy::takeDamage(int amount) {
    hp -= amount;
    if (hp <= 0) { hp = 0; active = false; }
}