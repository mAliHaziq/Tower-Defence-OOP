#include "BasicEnemy.h"
#include <cmath>

BasicEnemy::BasicEnemy(sf::Vector2f pos)
    : Enemy(pos, BASIC_HP, BASIC_SPEED, BASIC_REWARD)
{
    enemyType = ENEMY_BASIC;
}


void BasicEnemy::update(float dt) {
    Enemy::update(dt);   // ticks slow timer
    move(dt);
}

void BasicEnemy::move(float dt) {
    if (!waypoints || currentWaypoint >= waypointCount) {
        return;
    }

    sf::Vector2f target = waypoints[currentWaypoint];
    sf::Vector2f dir    = target - position;
    float dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

    if (dist <= speed * dt) {
        // Snap to waypoint, advance
        position = target;
        currentWaypoint++;
    } else {
        position += (dir / dist) * speed * dt;
    }
}


void BasicEnemy::takeDamage(int amount) {
    hp -= amount;
    if (hp <= 0) {
        hp     = 0;
        active = false;
    }
}