#pragma once

#include "../Tower.h"
#include "Projectile.h"


class CannonTower : public Tower {
private:
    Projectile** projectiles;
    int          projectileCount;

    sf::Texture  projectileTexture;
    bool         textureLoaded;

public:
    CannonTower(sf::Vector2f pos);
    ~CannonTower();

    void update(float dt, Enemy** enemies, int enemyCount) override;
    void attack(Enemy** enemies, int count, float dt) override;
    void render(sf::RenderWindow& window) override;

    void loadProjectileTexture();

private:
    void spawnProjectile(Enemy* target);
    void updateProjectiles(float dt);
    void checkProjectileHits(Enemy** enemies, int enemyCount);
    void cleanupProjectiles();
};