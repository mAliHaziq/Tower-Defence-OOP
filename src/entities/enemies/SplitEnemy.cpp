#include "SplitEnemy.h"
#include <cmath>

SplitEnemy::SplitEnemy(sf::Vector2f pos)
    : Enemy(pos, SPLIT_HP, SPLIT_SPEED, SPLIT_REWARD),
      splitTriggered(false)
{
    enemyType = ENEMY_SPLIT;
}

void SplitEnemy::update(float dt) {
    Enemy::update(dt);
    move(dt);
}

void SplitEnemy::move(float dt) {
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

void SplitEnemy::takeDamage(int amount) {
    hp -= amount;
    if (hp <= 0) {
        hp               = 0;
        active           = false;
        splitTriggered   = true;   
    }
}