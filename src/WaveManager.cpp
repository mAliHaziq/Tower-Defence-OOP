#include "WaveManager.h"
#include "AssetManager.h"
#include "entities/enemies/BasicEnemy.h"
#include "entities/enemies/FastEnemy.h"
#include "entities/enemies/TankEnemy.h"
#include "entities/enemies/FlyingEnemy.h"
#include "entities/enemies/BruteEnemy.h"


WaveManager::WaveManager(Enemy** enemyList, int* enemyCount, Grid* grid, Economy* economy)
    : enemyList(enemyList), enemyCount(enemyCount),
      grid(grid), economy(economy),
      currentWave(0), totalWaves(TOTAL_WAVES),
      waveInProgress(false), allWavesComplete(false),
      levelId(0),
      spawnTimer(0.f), spawnedThisWave(0),
      breakTimer(0.f), onBreak(false),
      spawnQueueSize(0), spawnInterval(SPAWN_INTERVAL_BASE),
      nextEntryPath(0)
{
    
    //  Wave definitions
    //  Wave 1: BasicEnemy x5
    //  Wave 2: BasicEnemy x5, FastEnemy x3
    //  Wave 3: BasicEnemy x4, TankEnemy x3
    //  Wave 4: FastEnemy x4, FlyingEnemy x3, BasicEnemy x3
    //  Wave 5: All types including SplitEnemy... replaced it later with BruteEnemy
    
    // ---- LEVEL 1 waves (easy) ----
    // Wave 0
    waveSlotCounts[0]    = 1;
    waveEnemyTypes[0][0] = ENEMY_BASIC;  waveEnemyCounts[0][0] = 6;

    // Wave 1
    waveSlotCounts[1]    = 2;
    waveEnemyTypes[1][0] = ENEMY_BASIC;  waveEnemyCounts[1][0] = 6;
    waveEnemyTypes[1][1] = ENEMY_FAST;   waveEnemyCounts[1][1] = 4;

    // Wave 2
    waveSlotCounts[2]    = 2;
    waveEnemyTypes[2][0] = ENEMY_BASIC;  waveEnemyCounts[2][0] = 5;
    waveEnemyTypes[2][1] = ENEMY_TANK;   waveEnemyCounts[2][1] = 3;

    // Wave 3
    waveSlotCounts[3]    = 3;
    waveEnemyTypes[3][0] = ENEMY_FAST;    waveEnemyCounts[3][0] = 5;
    waveEnemyTypes[3][1] = ENEMY_FLYING;  waveEnemyCounts[3][1] = 4;
    waveEnemyTypes[3][2] = ENEMY_BASIC;   waveEnemyCounts[3][2] = 4;

    // Wave 4
    waveSlotCounts[4]    = 4;
    waveEnemyTypes[4][0] = ENEMY_BASIC;   waveEnemyCounts[4][0] = 4;
    waveEnemyTypes[4][1] = ENEMY_FAST;    waveEnemyCounts[4][1] = 4;
    waveEnemyTypes[4][2] = ENEMY_TANK;    waveEnemyCounts[4][2] = 3;
    waveEnemyTypes[4][3] = ENEMY_SPLIT;   waveEnemyCounts[4][3] = 2;

    
}

// called when level restarts

void WaveManager::reset(int level) {
    currentWave      = 0;
    waveInProgress   = false;
    allWavesComplete = false;
    spawnTimer       = 0.f;
    spawnedThisWave  = 0;
    breakTimer       = 0.f;
    onBreak          = false;
    spawnQueueSize   = 0;
    nextEntryPath    = 0;

    levelId = level;
    setupWavesForLevel();
    buildSpawnQueue(0);
    waveInProgress = true;
}

void WaveManager::update(float dt) {
    if (allWavesComplete) return;

    
    if (onBreak) {
        breakTimer -= dt;
        if (breakTimer <= 0.f) {
            onBreak = false;
            startNextWave();
        }
        return;
    }

    if (!waveInProgress) return;

    if (spawnedThisWave < spawnQueueSize) {
        spawnTimer -= dt;
        if (spawnTimer <= 0.f) {
            spawnNext();
            spawnTimer = spawnInterval;
        }
        return;
    }

    bool anyAlive = false;
    for (int i = 0; i < *enemyCount; i++) {
        if (enemyList[i] && enemyList[i]->isActive())
            { anyAlive = true; break; }
    }

    if (!anyAlive) {
        waveInProgress = false;
        *economy += 50 + (currentWave * 25);
        if (currentWave + 1 >= totalWaves) {
            allWavesComplete = true;
        } else {
            onBreak    = true;
            breakTimer = WAVE_BREAK_DURATION;
        }
    }
}

void WaveManager::startNextWave() {
    currentWave++;
    spawnedThisWave = 0;
    spawnTimer      = 0.f;
    buildSpawnQueue(currentWave);
    waveInProgress  = true;
}


void WaveManager::setupWavesForLevel() {

    if (levelId == 1) { 
        waveSlotCounts[0] = 2;
        waveEnemyTypes[0][0] = ENEMY_BASIC;  waveEnemyCounts[0][0] = 8;
        waveEnemyTypes[0][1] = ENEMY_FAST;   waveEnemyCounts[0][1] = 4;

        waveSlotCounts[1] = 2;
        waveEnemyTypes[1][0] = ENEMY_FAST;   waveEnemyCounts[1][0] = 6;
        waveEnemyTypes[1][1] = ENEMY_TANK;   waveEnemyCounts[1][1] = 4;

        waveSlotCounts[2] = 3;
        waveEnemyTypes[2][0] = ENEMY_BASIC;  waveEnemyCounts[2][0] = 6;
        waveEnemyTypes[2][1] = ENEMY_FAST;   waveEnemyCounts[2][1] = 5;
        waveEnemyTypes[2][2] = ENEMY_FLYING; waveEnemyCounts[2][2] = 4;

        waveSlotCounts[3] = 3;
        waveEnemyTypes[3][0] = ENEMY_TANK;   waveEnemyCounts[3][0] = 5;
        waveEnemyTypes[3][1] = ENEMY_FAST;   waveEnemyCounts[3][1] = 6;
        waveEnemyTypes[3][2] = ENEMY_FLYING; waveEnemyCounts[3][2] = 5;

        waveSlotCounts[4] = 4;
        waveEnemyTypes[4][0] = ENEMY_BASIC;  waveEnemyCounts[4][0] = 5;
        waveEnemyTypes[4][1] = ENEMY_FAST;   waveEnemyCounts[4][1] = 6;
        waveEnemyTypes[4][2] = ENEMY_TANK;   waveEnemyCounts[4][2] = 5;
        waveEnemyTypes[4][3] = ENEMY_SPLIT;  waveEnemyCounts[4][3] = 3;

    } else if (levelId == 2) { 
        waveSlotCounts[0] = 3;
        waveEnemyTypes[0][0] = ENEMY_FAST;   waveEnemyCounts[0][0] = 8;
        waveEnemyTypes[0][1] = ENEMY_FLYING; waveEnemyCounts[0][1] = 6;
        waveEnemyTypes[0][2] = ENEMY_BASIC;  waveEnemyCounts[0][2] = 6;

        waveSlotCounts[1] = 3;
        waveEnemyTypes[1][0] = ENEMY_TANK;   waveEnemyCounts[1][0] = 6;
        waveEnemyTypes[1][1] = ENEMY_FAST;   waveEnemyCounts[1][1] = 8;
        waveEnemyTypes[1][2] = ENEMY_FLYING; waveEnemyCounts[1][2] = 8;

        waveSlotCounts[2] = 4;
        waveEnemyTypes[2][0] = ENEMY_FLYING; waveEnemyCounts[2][0] = 10;
        waveEnemyTypes[2][1] = ENEMY_FAST;   waveEnemyCounts[2][1] = 8;
        waveEnemyTypes[2][2] = ENEMY_TANK;   waveEnemyCounts[2][2] = 6;
        waveEnemyTypes[2][3] = ENEMY_BASIC;  waveEnemyCounts[2][3] = 6;

        waveSlotCounts[3] = 4;
        waveEnemyTypes[3][0] = ENEMY_SPLIT;  waveEnemyCounts[3][0] = 6;
        waveEnemyTypes[3][1] = ENEMY_FLYING; waveEnemyCounts[3][1] = 10;
        waveEnemyTypes[3][2] = ENEMY_TANK;   waveEnemyCounts[3][2] = 7;
        waveEnemyTypes[3][3] = ENEMY_FAST;   waveEnemyCounts[3][3] = 8;

        waveSlotCounts[4] = 4;
        waveEnemyTypes[4][0] = ENEMY_SPLIT;  waveEnemyCounts[4][0] = 8;
        waveEnemyTypes[4][1] = ENEMY_FLYING; waveEnemyCounts[4][1] = 12;
        waveEnemyTypes[4][2] = ENEMY_TANK;   waveEnemyCounts[4][2] = 8;
        waveEnemyTypes[4][3] = ENEMY_FAST;   waveEnemyCounts[4][3] = 10;
    }
    
}

void WaveManager::buildSpawnQueue(int waveIndex) {
    spawnQueueSize  = 0;
    spawnInterval   = SPAWN_INTERVAL_BASE;

    int slots    = waveSlotCounts[waveIndex];
    int counts[MAX_WAVE_SLOTS];
    for (int i = 0; i < slots; i++)
        counts[i] = waveEnemyCounts[waveIndex][i];


    bool any = true;
    while (any) {
        any = false;
        for (int i = 0; i < slots; i++) {
            if (counts[i] > 0) {
                spawnQueue[spawnQueueSize++] = waveEnemyTypes[waveIndex][i];
                counts[i]--;
                any = true;
            }
        }
    }
}


void WaveManager::spawnNext() {
    if (spawnedThisWave >= spawnQueueSize) return;
    if (*enemyCount >= MAX_ENEMIES) return;

    int type = spawnQueue[spawnedThisWave++];

    int pathIndex = nextEntryPath % grid->getPathCount();
    nextEntryPath++;

    sf::Vector2f* waypoints = grid->getWaypoints(pathIndex);
    int           wpCount   = grid->getWaypointCount(pathIndex);

    if (!waypoints || wpCount == 0) return;

    sf::Vector2f spawnPos = waypoints[0];

    Enemy* e = createEnemy(type, spawnPos);
    if (!e) return;

    e->setWaypoints(waypoints, wpCount);
    e->setSprite(AssetManager::getInstance().getEnemyTexture(type));
    enemyList[(*enemyCount)++] = e;
}

Enemy* WaveManager::createEnemy(int type, sf::Vector2f pos) {
    switch (type) {
        case ENEMY_BASIC:  return new BasicEnemy(pos);
        case ENEMY_FAST:   return new FastEnemy(pos);
        case ENEMY_TANK:   return new TankEnemy(pos);
        case ENEMY_FLYING: {
            int   pathIndex = (nextEntryPath - 1) % grid->getPathCount();
            int   wpCount   = grid->getWaypointCount(pathIndex);
            sf::Vector2f basePos = wpCount > 0
                ? grid->getWaypoints(pathIndex)[wpCount - 1]
                : pos;
            return new FlyingEnemy(pos, basePos);
        }
        case ENEMY_SPLIT:  return new BruteEnemy(pos);
        default:           return new BasicEnemy(pos);
    }
}