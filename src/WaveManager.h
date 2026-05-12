#pragma once

#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "Economy.h"
#include "Grid.h"
#include "AssetManager.h"
#include "entities/Enemy.h"

class WaveManager {
private:
    Enemy**   enemyList;
    int*      enemyCount;
    Grid*     grid;
    Economy*  economy;

    int   currentWave;      
    int   levelId;         
    int   totalWaves;
    bool  waveInProgress;
    bool  allWavesComplete;

    
    float spawnTimer;
    int   spawnedThisWave;

   
    float breakTimer;
    bool  onBreak;

    static const int MAX_WAVE_SLOTS = 4;
    int waveEnemyTypes [TOTAL_WAVES][MAX_WAVE_SLOTS];
    int waveEnemyCounts[TOTAL_WAVES][MAX_WAVE_SLOTS];
    int waveSlotCounts [TOTAL_WAVES];   // how many slots used per wave

    int   spawnQueue[MAX_ENEMIES];
    int   spawnQueueSize;
    float spawnInterval;

    void buildSpawnQueue(int waveIndex);
    void setupWavesForLevel();
    void spawnNext();
    Enemy* createEnemy(int type, sf::Vector2f pos);

    int nextEntryPath;

public:
    WaveManager(Enemy** enemyList, int* enemyCount, Grid* grid, Economy* economy);

    void update(float dt);
    void reset(int levelId = 0);
    void startNextWave();

    int  getCurrentWave()    const { return currentWave + 1; }  
    int  getTotalWaves()     const { return totalWaves; }
    bool isAllComplete()     const { return allWavesComplete; }
    bool isOnBreak()         const { return onBreak; }
    float getBreakTimer()    const { return breakTimer; }
};