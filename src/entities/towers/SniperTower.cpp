#include "SniperTower.h"
#include "../../AudioManager.h"
#include <cmath>

SniperTower::SniperTower(sf::Vector2f pos)
    : Tower(pos, SNIPER_RANGE, SNIPER_FIRE_RATE, SNIPER_DAMAGE, SNIPER_COST),
      projectiles(new Projectile*[MAX_PROJECTILES]),
      projectileCount(0), textureLoaded(false)
{
    towerType = TOWER_SNIPER;
    for (int i = 0; i < MAX_PROJECTILES; i++) projectiles[i] = nullptr;
    loadProjectileTexture();
}

SniperTower::~SniperTower() {
    for (int i = 0; i < projectileCount; i++) delete projectiles[i];
    delete[] projectiles;
}

void SniperTower::loadProjectileTexture() {
    textureLoaded = projectileTexture.loadFromFile("assets/projectiles/sniper_bullet.png");
}

void SniperTower::update(float dt, Enemy** enemies, int enemyCount) {
    if (fireCooldown > 0.0f) fireCooldown -= dt;
    updateProjectiles(dt);
    checkProjectileHits(enemies, enemyCount);
}

void SniperTower::attack(Enemy** enemies, int count, float dt) {
    if (fireCooldown > 0.0f) return;
    Enemy* target = findFirstInRange(enemies, count);
    if (!target) return;
    spawnProjectile(target);
    fireCooldown = 1.0f / SNIPER_FIRE_RATE;
    AudioManager::getInstance().playSFX(SFX_SNIPER);
}

void SniperTower::spawnProjectile(Enemy* target) {
    if (projectileCount >= MAX_PROJECTILES) return;
    sf::Vector2f dir  = target->getPosition() - position;
    float        dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (dist == 0.f) return;
    sf::Vector2f vel = (dir / dist) * SNIPER_PROJECTILE_SPEED;
    Projectile* p = new Projectile(position, vel, SNIPER_DAMAGE, TOWER_SNIPER);
    if (textureLoaded) p->setSprite(projectileTexture);
    projectiles[projectileCount++] = p;
}

void SniperTower::updateProjectiles(float dt) {
    for (int i = 0; i < projectileCount; i++)
        if (projectiles[i] && projectiles[i]->isActive())
            projectiles[i]->update(dt);
    cleanupProjectiles();
}

void SniperTower::checkProjectileHits(Enemy** enemies, int enemyCount) {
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

void SniperTower::cleanupProjectiles() {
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

void SniperTower::render(sf::RenderWindow& window) {
    Tower::render(window);
    for (int i = 0; i < projectileCount; i++)
        if (projectiles[i] && projectiles[i]->isActive())
            projectiles[i]->render(window);
}