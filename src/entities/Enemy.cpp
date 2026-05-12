#include "Enemy.h"

Enemy::Enemy(sf::Vector2f pos, int hp, float speed, int reward, bool flying)
    : Entity(pos),
      hp(hp), maxHp(hp),
      speed(speed), baseSpeed(speed),
      reward(reward), flying(flying),
      waypoints(nullptr), waypointCount(0), currentWaypoint(0),
      slowTimer(0.0f), enemyType(-1),
      sprite(nullptr)
{}

Enemy::~Enemy() {
    delete sprite;
    // waypoints owned by WaveManager, not deleting it here
}


void Enemy::setSprite(const sf::Texture& tex) {
    delete sprite;
    sprite = new sf::Sprite(tex);
    sprite->setOrigin({16.0f, 16.0f});
    // Scale to fit TILE_SIZE if texture is not 32x32
    sf::Vector2u sz = sprite->getTexture().getSize();
    if (sz.x > 0 && sz.y > 0)
        sprite->setScale({32.f / sz.x, 32.f / sz.y});
}

void Enemy::setWaypoints(sf::Vector2f* pts, int count) {
    waypoints       = pts;
    waypointCount   = count;
    currentWaypoint = 0;
}

void Enemy::applySlow(float factor, float duration) {
    speed     = baseSpeed * factor;
    slowTimer = duration;
}

void Enemy::updateSlow(float dt) {
    if (slowTimer > 0.0f) {
        slowTimer -= dt;
        if (slowTimer <= 0.0f) {
            slowTimer = 0.0f;
            speed     = baseSpeed;
        }
    }
}

void Enemy::update(float dt) {
    updateSlow(dt);
}

void Enemy::render(sf::RenderWindow& window) {
    if (!active) return;
    if (sprite) {
        sprite->setPosition(position);
        window.draw(*sprite);
    }
    renderHpBar(window);
}

void Enemy::renderHpBar(sf::RenderWindow& window) {
    const float barWidth  = 28.0f;
    const float barHeight = 4.0f;
    const float offsetY   = 18.0f;

    float fill = static_cast<float>(hp) / static_cast<float>(maxHp);
    if (fill < 0.0f) fill = 0.0f;

    sf::RectangleShape bg({barWidth, barHeight});
    bg.setFillColor(sf::Color(180, 0, 0));
    bg.setPosition({position.x - barWidth / 2.0f, position.y - offsetY});

    sf::RectangleShape fg({barWidth * fill, barHeight});
    fg.setFillColor(sf::Color(0, 200, 0));
    fg.setPosition(bg.getPosition());

    window.draw(bg);
    window.draw(fg);
}