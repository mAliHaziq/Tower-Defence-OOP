#pragma once

#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "AssetManager.h"

class Grid {
private:
    int tiles[GRID_ROWS][GRID_COLS];

    sf::Sprite* tileSprites[8];

    sf::Vector2f** waypointPaths;
    int*           waypointCounts;
    int            pathCount;

    void buildWaypoints();
    void clearPaths();

public:
    Grid();
    ~Grid();

    void loadTextures(AssetManager& am);
    void loadLevel(int levelId);

    int  getTile(int col, int row) const;
    void setTile(int col, int row, int type);

    bool isPlaceable(int col, int row, int towerType) const;

    int          pixelToCol(float x) const;
    int          pixelToRow(float y) const;
    sf::Vector2f tileCenter(int col, int row) const;

    sf::Vector2f* getWaypoints(int pathIndex = 0)     const;
    int           getWaypointCount(int pathIndex = 0) const;
    int           getPathCount()                      const { return pathCount; }

    void render(sf::RenderWindow& window);

private:
    void loadLevel1();
    void loadLevel2();
    void loadLevel3();
};