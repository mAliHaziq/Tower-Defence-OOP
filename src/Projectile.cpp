#include "Projectile.h"


Projectile::Projectile(sf::Vector2f pos, sf::Vector2f vel, int damage, int ownerType)
    : position(pos), velocity(vel), damage(damage),
      active(true), ownerType(ownerType), sprite(nullptr)
{}

Projectile::~Projectile() {
    delete sprite;
}

void Projectile::setSprite(const sf::Texture& tex) {
    delete sprite;
    sprite = new sf::Sprite(tex);
    sprite->setOrigin({8.0f, 8.0f});   // centre on 16x16 sprite
}

void Projectile::update(float dt) {
    if (!active) return;
    position += velocity * dt;

   
    if (position.x < 0 || position.x > GAME_AREA_WIDTH ||
        position.y < 0 || position.y > GAME_AREA_HEIGHT)
        active = false;
}

void Projectile::render(sf::RenderWindow& window) {
    if (!active) return;
    if (sprite) {
        sprite->setPosition(position);
        window.draw(*sprite);
    }
}