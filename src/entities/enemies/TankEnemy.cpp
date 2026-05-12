#include "TankEnemy.h"
#include <cmath>

TankEnemy::TankEnemy(sf::Vector2f pos)
    : Enemy(pos, TANK_HP, TANK_SPEED, TANK_REWARD)
{
    enemyType = ENEMY_TANK;
}

void TankEnemy::update(float dt) {
    Enemy::update(dt);
    move(dt);
}

void TankEnemy::move(float dt) {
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

void TankEnemy::takeDamage(int amount) {
    hp -= amount;
    if (hp <= 0) { hp = 0; active = false; }
}