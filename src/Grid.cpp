#include "Grid.h"
#include "GameState.h"
#include <cstring>
#include <iostream>



static const int LEVEL1[GRID_ROWS][GRID_COLS] = {
    { 6, 1, 1, 6, 1, 1, 1, 6, 1, 1, 1, 6, 1, 1, 1, 6, 1, 1, 6, 1 },
    { 1, 1, 6, 1, 1, 1, 1, 1, 1, 6, 1, 1, 1, 6, 1, 1, 1, 1, 1, 6 },
    { 5, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 6, 1, 1, 1, 1, 6, 1, 1 },
    { 6, 1, 1, 6, 1, 1, 1, 1, 0, 1, 6, 1, 1, 1, 6, 1, 1, 1, 1, 6 },
    { 1, 1, 1, 1, 6, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 6, 1, 1, 1, 1 },
    { 1, 6, 1, 1, 1, 1, 6, 1, 0, 1, 6, 1, 1, 6, 1, 1, 1, 6, 1, 1 },
    { 1, 1, 1, 6, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 6 },
    { 6, 1, 1, 1, 1, 6, 1, 1, 1, 6, 1, 1, 1, 6, 1, 0, 1, 1, 1, 1 },
    { 1, 1, 6, 1, 1, 1, 1, 6, 1, 1, 1, 6, 1, 1, 1, 0, 6, 1, 1, 6 },
    { 1, 6, 1, 1, 1, 1, 1, 1, 6, 1, 1, 1, 1, 6, 1, 0, 1, 1, 6, 1 },
    { 6, 1, 1, 6, 1, 6, 1, 1, 1, 1, 6, 1, 1, 1, 1, 0, 1, 6, 1, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 6 },
    { 1, 0, 1, 6, 1, 1, 6, 1, 1, 6, 1, 1, 6, 1, 1, 6, 1, 1, 6, 1 },
    { 6, 0, 6, 1, 1, 6, 1, 1, 6, 1, 1, 6, 1, 1, 6, 1, 1, 6, 1, 1 },
    { 1, 4, 1, 1, 6, 1, 1, 6, 1, 1, 1, 1, 6, 1, 1, 1, 6, 1, 1, 6 },
};

static const int LEVEL2[GRID_ROWS][GRID_COLS] = {
    { 5, 0, 0, 0, 0, 6, 3, 3, 6, 1, 1, 6, 1, 1, 6, 1, 1, 6, 1, 6 },
    { 6, 1, 6, 1, 0, 1, 3, 6, 1, 1, 6, 1, 1, 1, 1, 6, 1, 1, 6, 1 },
    { 1, 3, 3, 6, 0, 6, 1, 1, 1, 6, 1, 1, 6, 1, 1, 1, 6, 1, 1, 6 },
    { 6, 3, 1, 1, 0, 0, 0, 0, 0, 0, 6, 1, 1, 6, 1, 1, 1, 6, 1, 1 },
    { 1, 6, 1, 6, 1, 6, 1, 6, 1, 0, 1, 6, 1, 3, 3, 6, 1, 1, 6, 1 },
    { 1, 1, 6, 1, 1, 1, 6, 1, 1, 0, 0, 0, 0, 0, 6, 1, 6, 1, 1, 6 },
    { 6, 1, 1, 3, 6, 1, 1, 6, 1, 1, 6, 1, 1, 0, 1, 6, 1, 1, 6, 1 },
    { 1, 6, 1, 3, 1, 6, 1, 1, 6, 1, 1, 6, 1, 0, 6, 1, 1, 6, 1, 1 },
    { 1, 1, 6, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 6, 1, 1, 6, 1 },
    { 6, 1, 1, 6, 1, 0, 6, 1, 1, 6, 1, 1, 6, 1, 6, 1, 1, 6, 1, 6 },
    { 1, 6, 3, 1, 6, 0, 1, 6, 1, 1, 6, 1, 1, 6, 1, 1, 6, 1, 1, 1 },
    { 1, 1, 3, 6, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 1 },
    { 6, 1, 1, 1, 6, 1, 6, 1, 6, 1, 1, 6, 1, 1, 6, 1, 1, 0, 1, 6 },
    { 1, 6, 1, 6, 1, 1, 1, 6, 1, 1, 6, 1, 6, 1, 1, 6, 1, 0, 6, 1 },
    { 6, 1, 6, 1, 6, 1, 6, 1, 1, 6, 1, 1, 1, 6, 1, 1, 6, 4, 1, 6 },
};

static const int LEVEL3[GRID_ROWS][GRID_COLS] = {
    { 5, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 5 },
    { 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 4, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
};

Grid::Grid() : waypointPaths(nullptr), waypointCounts(nullptr), pathCount(0) {
    for (int i = 0; i < 8; i++) tileSprites[i] = nullptr;
}

Grid::~Grid() {
    clearPaths();
    for (int i = 0; i < 8; i++) delete tileSprites[i];
}

void Grid::clearPaths() {
    if (waypointPaths) {
        for (int i = 0; i < pathCount; i++)
            delete[] waypointPaths[i];
        delete[] waypointPaths;
        waypointPaths = nullptr;
    }
    delete[] waypointCounts;
    waypointCounts = nullptr;
    pathCount = 0;
}


void Grid::loadLevel(int levelId) {
    clearPaths();
    if      (levelId == LEVEL_1) loadLevel1();
    else if (levelId == LEVEL_2) loadLevel2();
    else if (levelId == LEVEL_3) loadLevel3();
    buildWaypoints();
}

void Grid::loadLevel1() { memcpy(tiles, LEVEL1, sizeof(tiles)); }
void Grid::loadLevel2() { memcpy(tiles, LEVEL2, sizeof(tiles)); }
void Grid::loadLevel3() { memcpy(tiles, LEVEL3, sizeof(tiles)); }

int Grid::getTile(int col, int row) const {
    if (col < 0 || col >= GRID_COLS || row < 0 || row >= GRID_ROWS) return -1;
    return tiles[row][col];
}

void Grid::setTile(int col, int row, int type) {
    if (col < 0 || col >= GRID_COLS || row < 0 || row >= GRID_ROWS) return;
    tiles[row][col] = type;
}


bool Grid::isPlaceable(int col, int row, int towerType) const {
    int t = getTile(col, row);
    if (towerType == TOWER_SPIKE) return t == TILE_PATH || t == TILE_SPIKE;
    return t == TILE_GRASS;
}


int Grid::pixelToCol(float x) const { return static_cast<int>(x) / TILE_SIZE; }
int Grid::pixelToRow(float y) const { return static_cast<int>(y) / TILE_SIZE; }

sf::Vector2f Grid::tileCenter(int col, int row) const {
    return {
        static_cast<float>(col * TILE_SIZE + TILE_SIZE / 2),
        static_cast<float>(row * TILE_SIZE + TILE_SIZE / 2)
    };
}

sf::Vector2f* Grid::getWaypoints(int pathIndex) const {
    if (!waypointPaths || pathIndex < 0 || pathIndex >= pathCount) return nullptr;
    return waypointPaths[pathIndex];
}

int Grid::getWaypointCount(int pathIndex) const {
    if (!waypointCounts || pathIndex < 0 || pathIndex >= pathCount) return 0;
    return waypointCounts[pathIndex];
}


void Grid::buildWaypoints() {
    const int MAX_STEPS = GRID_ROWS * GRID_COLS * 2;

    int entryCols[GRID_ROWS * GRID_COLS];
    int entryRows[GRID_ROWS * GRID_COLS];
    int entryCount = 0;

    for (int r = 0; r < GRID_ROWS; r++)
        for (int c = 0; c < GRID_COLS; c++)
            if (tiles[r][c] == TILE_ENTRY) {
                entryCols[entryCount] = c;
                entryRows[entryCount] = r;
                entryCount++;
            }

    if (entryCount == 0) return;

    waypointPaths  = new sf::Vector2f*[entryCount];
    waypointCounts = new int[entryCount];
    pathCount      = entryCount;

    for (int p = 0; p < entryCount; p++) {
        sf::Vector2f* temp = new sf::Vector2f[GRID_ROWS * GRID_COLS];
        int count = 0;

        bool visited[GRID_ROWS][GRID_COLS] = {};
        int col = entryCols[p], row = entryRows[p];
        int steps = 0;

        while (steps++ < MAX_STEPS) {
            visited[row][col] = true;
            temp[count++] = tileCenter(col, row);

            if (tiles[row][col] == TILE_BASE) break;

            int dc[] = { 0,  0, -1, 1 };
            int dr[] = {-1,  1,  0, 0 };
            bool moved = false;
            for (int i = 0; i < 4; i++) {
                int nc = col + dc[i];
                int nr = row + dr[i];
                if (nc < 0 || nc >= GRID_COLS || nr < 0 || nr >= GRID_ROWS) continue;
                if (visited[nr][nc]) continue;
                int t = tiles[nr][nc];
                if (t == TILE_PATH || t == TILE_BASE || t == TILE_SPIKE) {
                    col = nc; row = nr; moved = true; break;
                }
            }
            if (!moved) break;
        }

        waypointPaths[p]  = temp;
        waypointCounts[p] = count;
    }
}


void Grid::loadTextures(AssetManager& am) {
    for (int i = 0; i < 8; i++) {
        tileSprites[i] = new sf::Sprite(am.getTileTexture(i));
    }
}

void Grid::render(sf::RenderWindow& window) {
    
    if (tileSprites[TILE_GRASS]) {
        for (int r = 0; r < GRID_ROWS; r++) {
            for (int c = 0; c < GRID_COLS; c++) {
                tileSprites[TILE_GRASS]->setPosition({
                    static_cast<float>(c * TILE_SIZE),
                    static_cast<float>(r * TILE_SIZE)
                });
                window.draw(*tileSprites[TILE_GRASS]);
            }
        }
    }

    
    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            int type = tiles[r][c];
            if (type == TILE_GRASS) continue;
            if (type < 0 || type > 7) continue;
            if (!tileSprites[type]) continue;
            tileSprites[type]->setPosition({
                static_cast<float>(c * TILE_SIZE),
                static_cast<float>(r * TILE_SIZE)
            });
            window.draw(*tileSprites[type]);
        }
    }
}