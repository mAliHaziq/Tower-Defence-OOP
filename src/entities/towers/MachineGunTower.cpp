#include "MachineGunTower.h"
#include "../../AudioManager.h"
#include <cmath>

MachineGunTower::MachineGunTower(sf::Vector2f pos)
    : Tower(pos, MACHINEGUN_RANGE, MACHINEGUN_FIRE_RATE, MACHINEGUN_DAMAGE, MACHINEGUN_COST),
      projectiles(new Projectile*[MAX_PROJECTILES]),
      projectileCount(0), textureLoaded(false)
{
    towerType = TOWER_MACHINEGUN;
    for (int i = 0; i < MAX_PROJECTILES; i++) projectiles[i] = nullptr;
    loadProjectileTexture();
}

MachineGunTower::~MachineGunTower() {
    for (int i = 0; i < projectileCount; i++) delete projectiles[i];
    delete[] projectiles;
}

void MachineGunTower::loadProjectileTexture() {
    textureLoaded = projectileTexture.loadFromFile("assets/projectiles/machinegun_bullet.png");
}

void MachineGunTower::update(float dt, Enemy** enemies, int enemyCount) {
    if (fireCooldown > 0.0f) fireCooldown -= dt;
    updateProjectiles(dt);
    checkProjectileHits(enemies, enemyCount);
}

void MachineGunTower::attack(Enemy** enemies, int count, float dt) {
    if (fireCooldown > 0.0f) return;
    Enemy* target = findFirstInRange(enemies, count);
    if (!target) return;
    spawnProjectile(target);
    fireCooldown = 1.0f / MACHINEGUN_FIRE_RATE;
    AudioManager::getInstance().playSFX(SFX_MACHINEGUN);
}

void MachineGunTower::spawnProjectile(Enemy* target) {
    if (projectileCount >= MAX_PROJECTILES) return;
    sf::Vector2f dir  = target->getPosition() - position;
    float        dist = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (dist == 0.f) return;
    sf::Vector2f vel = (dir / dist) * MACHINEGUN_PROJECTILE_SPEED;
    Projectile* p = new Projectile(position, vel, MACHINEGUN_DAMAGE, TOWER_MACHINEGUN);
    if (textureLoaded) p->setSprite(projectileTexture);
    projectiles[projectileCount++] = p;
}

void MachineGunTower::updateProjectiles(float dt) {
    for (int i = 0; i < projectileCount; i++)
        if (projectiles[i] && projectiles[i]->isActive())
            projectiles[i]->update(dt);
    cleanupProjectiles();
}

void MachineGunTower::checkProjectileHits(Enemy** enemies, int enemyCount) {
    if (!enemies) return;
    const float HIT_RADIUS = 8.0f;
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

void MachineGunTower::cleanupProjectiles() {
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

void MachineGunTower::render(sf::RenderWindow& window) {
    Tower::render(window);
    for (int i = 0; i < projectileCount; i++)
        if (projectiles[i] && projectiles[i]->isActive())
            projectiles[i]->render(window);
}