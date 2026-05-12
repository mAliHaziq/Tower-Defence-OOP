#include "AssetManager.h"
#include <iostream>


void AssetManager::loadAll() {
    if (!fontDecorative.openFromFile("assets/font_decorative.ttf"))
        std::cerr << "AssetManager: failed to load font_decorative.ttf\n";
    if (!fontUI.openFromFile("assets/font_ui.ttf"))
        std::cerr << "AssetManager: failed to load font_ui.ttf\n";

    const char* tilePaths[8] = {
        "assets/tiles/path.png",
        "assets/tiles/grass.png",
        "assets/tiles/water.png",
        "assets/tiles/stone.png",
        "assets/tiles/base.png",
        "assets/tiles/entry.png",
        "assets/tiles/tree.png",
        "assets/tiles/spike.png"
    };
    for (int i = 0; i < 8; i++)
        if (!tileTextures[i].loadFromFile(tilePaths[i]))
            std::cerr << "AssetManager: failed to load " << tilePaths[i] << "\n";

    const char* enemyPaths[5] = {
        "assets/enemies/basic_enemy.png",
        "assets/enemies/fast_enemy.png",
        "assets/enemies/tank_enemy.png",
        "assets/enemies/flying_enemy.png",
        "assets/enemies/split_enemy.png"
    };
    for (int i = 0; i < 5; i++)
        if (!enemyTextures[i].loadFromFile(enemyPaths[i]))
            std::cerr << "AssetManager: failed to load " << enemyPaths[i] << "\n";

    const char* towerPaths[5] = {
        "assets/towers/cannon_tower.png",
        "assets/towers/sniper_tower.png",
        "assets/towers/machinegun_tower.png",
        "assets/towers/slow_tower.png",
        "assets/towers/spike_trap.png"
    };
    for (int i = 0; i < 5; i++)
        if (!towerTextures[i].loadFromFile(towerPaths[i]))
            std::cerr << "AssetManager: failed to load " << towerPaths[i] << "\n";

   
    const char* projPaths[3] = {
        "assets/projectiles/cannon_ball.png",
        "assets/projectiles/sniper_bullet.png",
        "assets/projectiles/machinegun_bullet.png"
    };
    for (int i = 0; i < 3; i++)
        if (!projectileTextures[i].loadFromFile(projPaths[i]))
            std::cerr << "AssetManager: failed to load " << projPaths[i] << "\n";

    if (!diamondIcon.loadFromFile("assets/ui/diamond_icon.png"))
        std::cerr << "AssetManager: failed to load diamond_icon.png\n";
    if (!heartIcon.loadFromFile("assets/ui/heart_icon.png"))
        std::cerr << "AssetManager: failed to load heart_icon.png\n";
}