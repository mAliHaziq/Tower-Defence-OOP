#pragma once

#include <SFML/Graphics.hpp>
#include "Constants.h"

class AssetManager {
private:
    
    sf::Font fontDecorative;
    sf::Font fontUI;

    sf::Texture tileTextures[8];

    sf::Texture enemyTextures[5];

    sf::Texture towerTextures[5];

    sf::Texture projectileTextures[3];

    sf::Texture diamondIcon;
    sf::Texture heartIcon;

    AssetManager() {}

public:
    static AssetManager& getInstance() {
        static AssetManager instance;
        return instance;
    }

    AssetManager(const AssetManager&)            = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    void loadAll();  
    sf::Font&    getDecorativeFont() { return fontDecorative; }
    sf::Font&    getUIFont()         { return fontUI; }

    sf::Texture& getTileTexture(int tileType)         { return tileTextures[tileType]; }
    sf::Texture& getEnemyTexture(int enemyType)        { return enemyTextures[enemyType]; }
    sf::Texture& getTowerTexture(int towerType)        { return towerTextures[towerType]; }
    sf::Texture& getProjectileTexture(int towerType)   { return projectileTextures[towerType]; }
    sf::Texture& getDiamondIcon()                      { return diamondIcon; }
    sf::Texture& getHeartIcon()                        { return heartIcon; }
};