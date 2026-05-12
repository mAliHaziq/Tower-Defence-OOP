#include "Tower.h"
#include <cmath>


Tower::Tower(sf::Vector2f pos, float range, float fireRate, int damage, int cost)
    : Entity(pos),
      range(range), fireRate(fireRate), fireCooldown(0.0f),
      damage(damage), cost(cost), towerType(-1),
      sprite(nullptr)
{}

Tower::~Tower() {
    delete sprite;
}

void Tower::setSprite(const sf::Texture& tex) {
    delete sprite;
    sprite = new sf::Sprite(tex);
    sprite->setOrigin({16.0f, 16.0f});
    // Scale to fit TILE_SIZE if texture is not 32x32
    sf::Vector2u sz = sprite->getTexture().getSize();
    if (sz.x > 0 && sz.y > 0)
        sprite->setScale({32.f / sz.x, 32.f / sz.y});
}


void Tower::render(sf::RenderWindow& window) {
    if (!active) return;
    if (sprite) {
        sprite->setPosition(position);
        window.draw(*sprite);
    }
}

void Tower::renderRange(sf::RenderWindow& window) {
    sf::CircleShape circle(range);
    circle.setOrigin({range, range});
    circle.setPosition(position);
    circle.setFillColor(sf::Color(255, 255, 255, 30));
    circle.setOutlineColor(sf::Color(255, 255, 255, 80));
    circle.setOutlineThickness(1.0f);
    window.draw(circle);
}


Enemy* Tower::findFirstInRange(Enemy** enemies, int count) {
    Enemy* target   = nullptr;
    float  bestDist = range + 1.0f;

    for (int i = 0; i < count; i++) {
        if (!enemies[i] || !enemies[i]->isActive() || !enemies[i]->isAlive())
            continue;
        float d = distanceTo(enemies[i]->getPosition());
        if (d <= range && d < bestDist) {
            bestDist = d;
            target   = enemies[i];
        }
    }
    return target;
}


float Tower::distanceTo(sf::Vector2f other) const {
    float dx = position.x - other.x;
    float dy = position.y - other.y;
    return std::sqrt(dx * dx + dy * dy);
}

sf::Vector2f Tower::predictAimVelocity(Enemy* target, float projectileSpeed) const {
    sf::Vector2f tPos = target->getPosition();
    sf::Vector2f tVel = target->getVelocity();

    sf::Vector2f diff = tPos - position;
    float dist = std::sqrt(diff.x*diff.x + diff.y*diff.y);
    float t = (projectileSpeed > 0.f) ? dist / projectileSpeed : 0.f;

    sf::Vector2f predicted = tPos + tVel * t;
    sf::Vector2f aimDir    = predicted - position;
    float aimDist = std::sqrt(aimDir.x*aimDir.x + aimDir.y*aimDir.y);
    if (aimDist == 0.f) return {projectileSpeed, 0.f};
    return (aimDir / aimDist) * projectileSpeed;
}