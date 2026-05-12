#include "FlyingEnemy.h"
#include <cmath>

FlyingEnemy::FlyingEnemy(sf::Vector2f pos, sf::Vector2f basePos)
    : Enemy(pos, FLYING_HP, FLYING_SPEED, FLYING_REWARD, true),
      targetPos(basePos), reachedBase(false)
{
    enemyType = ENEMY_FLYING;
}

void FlyingEnemy::update(float dt) {
    Enemy::update(dt);
    move(dt);
}

void FlyingEnemy::move(float dt) {
    sf::Vector2f dir  = targetPos - position;
    float        dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);

    if (dist <= speed * dt) {
        position    = targetPos;
        reachedBase = true;
        active      = false;
    } else {
        position += (dir / dist) * speed * dt;
    }
}

void FlyingEnemy::takeDamage(int amount) {
    hp -= amount;
    if (hp <= 0) { hp = 0; active = false; }
}