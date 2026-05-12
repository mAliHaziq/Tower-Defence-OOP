#include "CannonTower.h"
#include "../../AudioManager.h"
#include <cmath>

CannonTower::CannonTower(sf::Vector2f pos)
    : Tower(pos, CANNON_RANGE, CANNON_FIRE_RATE, CANNON_DAMAGE, CANNON_COST),
      projectiles(new Projectile*[MAX_PROJECTILES]),
      projectileCount(0),
      textureLoaded(false)
{
    towerType = TOWER_CANNON;
    for (int i = 0; i < MAX_PROJECTILES; i++) projectiles[i] = nullptr;
    loadProjectileTexture();
}

CannonTower::~CannonTower() {
    for (int i = 0; i < projectileCount; i++) delete projectiles[i];
    delete[] projectiles;
}

void CannonTower::loadProjectileTexture() {
    textureLoaded = projectileTexture.loadFromFile("assets/projectiles/cannon_ball.png");
}

void CannonTower::update(float dt, Enemy** enemies, int enemyCount) {
    if (fireCooldown > 0.0f) fireCooldown -= dt;
    updateProjectiles(dt);
    checkProjectileHits(enemies, enemyCount);
}

void CannonTower::attack(Enemy** enemies, int count, float dt) {
    if (fireCooldown > 0.0f) return;

    Enemy* target = findFirstInRange(enemies, count);
    if (!target) return;

    spawnProjectile(target);
    fireCooldown = 1.0f / CANNON_FIRE_RATE;
    AudioManager::getInstance().playSFX(SFX_CANNON);
}

void CannonTower::spawnProjectile(Enemy* target) {
    if (projectileCount >= MAX_PROJECTILES) return;

    sf::Vector2f vel = predictAimVelocity(target, CANNON_PROJECTILE_SPEED);
    if (vel.x == 0.f && vel.y == 0.f) return;

    Projectile* p = new Projectile(position, vel, CANNON_DAMAGE, TOWER_CANNON);
    if (textureLoaded) p->setSprite(projectileTexture);
    projectiles[projectileCount++] = p;
}

void CannonTower::updateProjectiles(float dt) {
    for (int i = 0; i < projectileCount; i++)
        if (projectiles[i] && projectiles[i]->isActive())
            projectiles[i]->update(dt);
    cleanupProjectiles();
}

void CannonTower::checkProjectileHits(Enemy** enemies, int enemyCount) {
    if (!enemies) return;
    const float HIT_RADIUS = 10.0f;

    for (int i = 0; i < projectileCount; i++) {
        if (!projectiles[i] || !projectiles[i]->isActive()) continue;

        for (int j = 0; j < enemyCount; j++) {
            if (!enemies[j] || !enemies[j]->isActive() || !enemies[j]->isAlive()) continue;

            sf::Vector2f diff = projectiles[i]->getPosition() - enemies[j]->getPosition();
            float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);

            if (dist <= HIT_RADIUS) {
                enemies[j]->takeDamage(projectiles[i]->getDamage());
                projectiles[i]->setActive(false);
                break;
            }
        }
    }
}

void CannonTower::cleanupProjectiles() {
    for (int i = 0; i < projectileCount; i++) {
        if (projectiles[i] && !projectiles[i]->isActive()) {
            delete projectiles[i];
            for (int j = i; j < projectileCount - 1; j++)
                projectiles[j] = projectiles[j + 1];
            projectiles[--projectileCount] = nullptr;
            i--;
        }
    }
}

void CannonTower::render(sf::RenderWindow& window) {
    Tower::render(window);
    for (int i = 0; i < projectileCount; i++)
        if (projectiles[i] && projectiles[i]->isActive())
            projectiles[i]->render(window);
}