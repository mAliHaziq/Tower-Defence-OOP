#pragma once

#include <SFML/Graphics.hpp>
#include "Constants.h"
#include "GameState.h"
#include "AssetManager.h"
#include "SaveManager.h"
#include "AudioManager.h"
#include "Economy.h"
#include "Grid.h"
#include "WaveManager.h"
#include "entities/Enemy.h"
#include "entities/Tower.h"
#include "entities/enemies/FlyingEnemy.h"
#include "entities/enemies/BruteEnemy.h"
#include "entities/enemies/BasicEnemy.h"

class Game
{
private:
    sf::RenderWindow window;
    sf::Clock clock;
    float dt;

    int currentState;
    int currentLevel;

    Economy economy;
    Grid grid;

    Enemy **enemyList;
    int enemyCount;

    Tower **towerList;
    int towerCount;

    int selectedTowerType;
    int levelsUnlocked;

    float prepTimer;
    static const float PREP_DURATION;

    bool musicOn;
    bool sfxOn;

    WaveManager *waveManager;
    SaveManager saveManager;

    int lives;

    sf::Font fontDecorative; // title screen only
    sf::Font fontUI;         // all in-game UI

    sf::RectangleShape hudBar;
    sf::RectangleShape sidePanel;

    void handleHome(const sf::Event &event);
    void handleLevelSelect(const sf::Event &event);
    void handleGameplay(const sf::Event &event);
    void handlePaused(const sf::Event &event);
    void handleGameOver(const sf::Event &event);
    void handleVictory(const sf::Event &event);
    void handleInstructions(const sf::Event &event);
    void handleTowerInfo(const sf::Event &event);
    void handlePrep(const sf::Event &event);
    void handleLevelComplete(const sf::Event &event);

    void renderHome();
    void renderLevelSelect();
    void renderGameplay();
    void renderPaused();
    void renderGameOver();
    void renderVictory();
    void renderHUD();
    void renderSidePanel();
    void renderInstructions();
    void renderTowerInfo();
    void renderPrep();
    void renderLevelComplete();

    void startLevel(int levelId, bool resetStats = true);
    void placeTower(int col, int row);
    void updateEnemies();
    void updateTowers();
    void checkEnemiesReachedBase();
    void cleanupInactiveEnemies();


    static const int NUM_STARS = 120;
    struct Star
    {
        float x, y, speed, size;
        int brightness;
    };
    Star stars[120];
    float starTimer;

    void drawStarfield(float dt);
    void drawGlowRect(float x, float y, float w, float h, sf::Color col, int layers = 4);

public:
    Game();
    ~Game();

    void run();
};