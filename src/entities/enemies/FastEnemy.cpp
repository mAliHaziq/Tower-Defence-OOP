#include "FastEnemy.h"
#include <cmath>

FastEnemy::FastEnemy(sf::Vector2f pos)
    : Enemy(pos, FAST_HP, FAST_SPEED, FAST_REWARD)
{
    enemyType = ENEMY_FAST;
}

void FastEnemy::update(float dt) {
    Enemy::update(dt);
    move(dt);
}

void FastEnemy::move(float dt) {
    if (!waypoints || currentWaypoint >= waypointCount) return;

    sf::Vector2f target = waypoints[currentWaypoint];
    sf::Vector2f dir    = target - position;
    float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

    if (dist <= speed * dt) {
        position = target;
        currentWaypoint++;
    } else {
        position += (dir / dist) * speed * dt;
    }
}

void FastEnemy::takeDamage(int amount) {
    hp -= amount;
    if (hp <= 0) { hp = 0; active = false; }
}