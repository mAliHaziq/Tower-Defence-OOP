#pragma once
#include "../Tower.h"
#include "../../Projectile.h"
class SniperTower : public Tower {
private:
    Projectile** projectiles;
    int          projectileCount;
    sf::Texture  projectileTexture;
    bool         textureLoaded;

public:
    SniperTower(sf::Vector2f pos);
    ~SniperTower();

    void update(float dt, Enemy** enemies, int enemyCount) override;
    void attack(Enemy** enemies, int count, float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    void loadProjectileTexture();
    void spawnProjectile(Enemy* target);
    void updateProjectiles(float dt);
    void checkProjectileHits(Enemy** enemies, int enemyCount);
    void cleanupProjectiles();
};