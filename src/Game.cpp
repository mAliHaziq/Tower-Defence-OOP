#include "Game.h"
#include "WaveManager.h"
#include "SaveManager.h"
#include "AudioManager.h"
#include "entities/towers/CannonTower.h"
#include "entities/towers/SniperTower.h"
#include "entities/towers/MachineGunTower.h"
#include "entities/towers/SlowTower.h"
#include "entities/towers/SpikeTrap.h"
#include <string>
#include <iostream>
#include <cmath>

const float Game::PREP_DURATION = 20.0f;

Game::Game()
    : window(sf::VideoMode(sf::Vector2u(WINDOW_WIDTH, WINDOW_HEIGHT)), "Tower Defense"),
      dt(0.0f),
      currentState(STATE_HOME),
      currentLevel(LEVEL_1),
      economy(),
      enemyList(new Enemy *[MAX_ENEMIES]),
      enemyCount(0),
      towerList(new Tower *[MAX_TOWERS]),
      towerCount(0),
      selectedTowerType(-1),
      levelsUnlocked(1),
      prepTimer(0.f),
      musicOn(true),
      sfxOn(true),
      lives(STARTING_LIVES),
      waveManager(nullptr),
      starTimer(0.f)
{
    window.setFramerateLimit(60);

    for (int i = 0; i < MAX_ENEMIES; i++)
        enemyList[i] = nullptr;
    for (int i = 0; i < MAX_TOWERS; i++)
        towerList[i] = nullptr;

    AssetManager &am = AssetManager::getInstance();
    am.loadAll();
    grid.loadTextures(am);

    AudioManager::getInstance().loadAll();
    AudioManager::getInstance().playMenuMusic();

    fontDecorative = am.getDecorativeFont();
    fontUI = am.getUIFont();

    waveManager = new WaveManager(enemyList, &enemyCount, &grid, &economy);

    if (saveManager.getSaveExists())
        levelsUnlocked = saveManager.getLevelsUnlocked();

    hudBar.setSize({(float)GAME_AREA_WIDTH, (float)HUD_HEIGHT});
    hudBar.setPosition({0.f, (float)GAME_AREA_HEIGHT});
    hudBar.setFillColor(sf::Color(30, 30, 30));

    sidePanel.setSize({(float)PANEL_WIDTH, (float)GAME_AREA_HEIGHT});
    sidePanel.setPosition({(float)GAME_AREA_WIDTH, 0.f});
    sidePanel.setFillColor(sf::Color(45, 45, 45));

    srand(42);
    for (int i = 0; i < NUM_STARS; i++)
    {
        stars[i].x = (float)(rand() % WINDOW_WIDTH);
        stars[i].y = (float)(rand() % WINDOW_HEIGHT);
        stars[i].speed = 0.3f + (rand() % 100) / 200.f;
        stars[i].brightness = 80 + rand() % 175;
        stars[i].size = (rand() % 10 < 3) ? 2.f : 1.f;
    }
}

Game::~Game()
{
    for (int i = 0; i < enemyCount; i++)
        delete enemyList[i];
    delete[] enemyList;
    for (int i = 0; i < towerCount; i++)
        delete towerList[i];
    delete[] towerList;
    delete waveManager;
}

void Game::drawStarfield(float dt)
{
    starTimer += dt;
    for (int i = 0; i < NUM_STARS; i++)
    {
        stars[i].y += stars[i].speed;
        if (stars[i].y > WINDOW_HEIGHT)
        {
            stars[i].y = 0.f;
            stars[i].x = (float)(rand() % WINDOW_WIDTH);
        }
        float pulse = stars[i].brightness + 40.f * std::sin(starTimer * 1.2f + i * 0.37f);
        if (pulse < 60)
            pulse = 60;
        if (pulse > 255)
            pulse = 255;
        sf::RectangleShape s({stars[i].size, stars[i].size});
        s.setPosition({stars[i].x, stars[i].y});
        s.setFillColor(sf::Color(200, 210, 255, (uint8_t)pulse));
        window.draw(s);
    }
}

void Game::drawGlowRect(float x, float y, float w, float h, sf::Color col, int layers)
{
    for (int i = layers; i >= 1; i--)
    {
        float expand = (float)i * 3.f;
        sf::RectangleShape g({w + expand * 2, h + expand * 2});
        g.setPosition({x - expand, y - expand});
        sf::Color gc = col;
        gc.a = (uint8_t)(30 / i);
        g.setFillColor(gc);
        window.draw(g);
    }
}

void Game::run()
{
    while (window.isOpen())
    {
        dt = clock.restart().asSeconds();

        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
                return;
            }
            switch (currentState)
            {
            case STATE_HOME:
                handleHome(*event);
                break;
            case STATE_LEVEL_SELECT:
                handleLevelSelect(*event);
                break;
            case STATE_GAMEPLAY:
                handleGameplay(*event);
                break;
            case STATE_PAUSED:
                handlePaused(*event);
                break;
            case STATE_GAME_OVER:
                handleGameOver(*event);
                break;
            case STATE_VICTORY:
                handleVictory(*event);
                break;
            case STATE_INSTRUCTIONS:
                handleInstructions(*event);
                break;
            case STATE_TOWER_INFO:
                handleTowerInfo(*event);
                break;
            case STATE_PREP:
                handlePrep(*event);
                break;
            case STATE_LEVEL_COMPLETE:
                handleLevelComplete(*event);
                break;
            }
        }

        if (currentState == STATE_PREP)
        {
            prepTimer -= dt;
            if (prepTimer <= 0.f)
            {
                prepTimer = 0.f;
                currentState = STATE_GAMEPLAY;
            }
        }

        if (currentState == STATE_GAMEPLAY)
        {
            waveManager->update(dt);
            if (waveManager->isAllComplete())
            {
                saveManager.update(economy.getDiamonds(), waveManager->getCurrentWave(), currentLevel + 1, levelsUnlocked);
                if (currentLevel + 2 > levelsUnlocked)
                    levelsUnlocked = currentLevel + 2;
                if (levelsUnlocked > 3)
                    levelsUnlocked = 3;
                AudioManager::getInstance().playSFX(SFX_WAVE_COMPLETE);
                AudioManager::getInstance().playMenuMusic();
                currentState = (currentLevel == LEVEL_3) ? STATE_VICTORY : STATE_LEVEL_COMPLETE;
            }
            updateEnemies();
            updateTowers();
            checkEnemiesReachedBase();
            cleanupInactiveEnemies();
        }

        window.clear(sf::Color(8, 8, 20));

        switch (currentState)
        {
        case STATE_HOME:
            renderHome();
            break;
        case STATE_LEVEL_SELECT:
            renderLevelSelect();
            break;
        case STATE_GAMEPLAY:
            renderGameplay();
            break;
        case STATE_PAUSED:
            renderPaused();
            break;
        case STATE_GAME_OVER:
            renderGameOver();
            break;
        case STATE_VICTORY:
            renderVictory();
            break;
        case STATE_INSTRUCTIONS:
            renderInstructions();
            break;
        case STATE_TOWER_INFO:
            renderTowerInfo();
            break;
        case STATE_PREP:
            renderPrep();
            break;
        case STATE_LEVEL_COMPLETE:
            renderLevelComplete();
            break;
        }

        window.display();
    }
}

void Game::startLevel(int levelId, bool resetStats)
{
    currentLevel = levelId;
    if (resetStats)
    {
        lives = STARTING_LIVES;
        economy.reset();
    }

    for (int i = 0; i < enemyCount; i++)
    {
        delete enemyList[i];
        enemyList[i] = nullptr;
    }
    enemyCount = 0;
    for (int i = 0; i < towerCount; i++)
    {
        delete towerList[i];
        towerList[i] = nullptr;
    }
    towerCount = 0;

    grid.loadLevel(levelId);
    selectedTowerType = -1;
    prepTimer = PREP_DURATION;
    currentState = STATE_PREP;
    waveManager->reset(levelId);
    AudioManager::getInstance().playGameplayMusic();
}

void Game::placeTower(int col, int row)
{
    if (selectedTowerType < 0)
        return;
    if (!grid.isPlaceable(col, row, selectedTowerType))
        return;
    if (towerCount >= MAX_TOWERS)
        return;

    AssetManager &am = AssetManager::getInstance();
    sf::Vector2f pos = grid.tileCenter(col, row);
    Tower *t = nullptr;

    int cost = 0;
    switch (selectedTowerType)
    {
    case TOWER_CANNON:
        cost = CANNON_COST;
        break;
    case TOWER_SNIPER:
        cost = SNIPER_COST;
        break;
    case TOWER_MACHINEGUN:
        cost = MACHINEGUN_COST;
        break;
    case TOWER_SLOW:
        cost = SLOW_COST;
        break;
    case TOWER_SPIKE:
        cost = SPIKE_COST;
        break;
    }
    if (!(economy >= cost))
        return;

    switch (selectedTowerType)
    {
    case TOWER_CANNON:
        t = new CannonTower(pos);
        break;
    case TOWER_SNIPER:
        t = new SniperTower(pos);
        break;
    case TOWER_MACHINEGUN:
        t = new MachineGunTower(pos);
        break;
    case TOWER_SLOW:
        t = new SlowTower(pos);
        break;
    case TOWER_SPIKE:
        t = new SpikeTrap(pos);
        break;
    default:
        return;
    }

    t->setSprite(am.getTowerTexture(selectedTowerType));
    economy -= cost;
    towerList[towerCount++] = t;
    AudioManager::getInstance().playSFX(SFX_PLACE_TOWER);
}

void Game::updateEnemies()
{
    for (int i = 0; i < enemyCount; i++)
        if (enemyList[i] && enemyList[i]->isActive())
            enemyList[i]->update(dt);
}

void Game::updateTowers()
{
    for (int i = 0; i < towerCount; i++)
        if (towerList[i] && towerList[i]->isActive())
        {
            towerList[i]->update(dt, enemyList, enemyCount);
            towerList[i]->attack(enemyList, enemyCount, dt);
        }
}

void Game::checkEnemiesReachedBase()
{
    for (int i = 0; i < enemyCount; i++)
    {
        if (!enemyList[i] || !enemyList[i]->isActive())
            continue;
        if (enemyList[i]->getType() == ENEMY_FLYING)
            continue;
        sf::Vector2f pos = enemyList[i]->getPosition();
        int col = grid.pixelToCol(pos.x);
        int row = grid.pixelToRow(pos.y);
        if (grid.getTile(col, row) == TILE_BASE)
        {
            lives--;
            AudioManager::getInstance().playSFX(SFX_LIFE_LOST);
            enemyList[i]->setActive(false);
            if (lives <= 0)
            {
                saveManager.update(economy.getDiamonds(), waveManager->getCurrentWave(), currentLevel + 1, levelsUnlocked);
                AudioManager::getInstance().playMenuMusic();
                currentState = STATE_GAME_OVER;
            }
        }
    }
}

void Game::cleanupInactiveEnemies()
{
    for (int i = 0; i < enemyCount; i++)
    {
        if (!enemyList[i] || enemyList[i]->isActive())
            continue;
        if (enemyList[i]->getType() == ENEMY_FLYING)
        {
            FlyingEnemy *fe = static_cast<FlyingEnemy *>(enemyList[i]);
            if (fe->hasReachedBase())
            {
                AudioManager::getInstance().playSFX(SFX_LIFE_LOST);
                lives--;
                if (lives <= 0)
                {
                    saveManager.update(economy.getDiamonds(), waveManager->getCurrentWave(), currentLevel + 1, levelsUnlocked);
                    AudioManager::getInstance().playMenuMusic();
                    currentState = STATE_GAME_OVER;
                }
            }
        }
        AudioManager::getInstance().playSFX(SFX_ENEMY_DEATH);
        economy += enemyList[i]->getReward();
        delete enemyList[i];
        for (int j = i; j < enemyCount - 1; j++)
            enemyList[j] = enemyList[j + 1];
        enemyList[--enemyCount] = nullptr;
        i--;
    }
}

void Game::handleHome(const sf::Event &event)
{
    if (const auto *mb = event.getIf<sf::Event::MouseButtonPressed>())
    {
        sf::Vector2f mouse = {(float)mb->position.x, (float)mb->position.y};

        float cx = WINDOW_WIDTH / 2.f;
        float btnW = 260.f, btnH = 44.f;
        float btnX = cx - btnW / 2.f;

        sf::FloatRect newGameBtn({btnX, 216.f}, {btnW, btnH});
        sf::FloatRect resumeBtn({btnX, 270.f}, {btnW, btnH});
        sf::FloatRect instrBtn({btnX, 324.f}, {btnW, btnH});
        sf::FloatRect towerBtn({btnX, 378.f}, {btnW, btnH});
        sf::FloatRect musicBtn({cx - 154.f, 454.f}, {144.f, 36.f});
        sf::FloatRect sfxBtn({cx + 10.f, 454.f}, {144.f, 36.f});

        if (newGameBtn.contains(mouse))
            currentState = STATE_LEVEL_SELECT;
        else if (resumeBtn.contains(mouse) && saveManager.getSaveExists())
            currentState = STATE_LEVEL_SELECT;
        else if (instrBtn.contains(mouse))
            currentState = STATE_INSTRUCTIONS;
        else if (towerBtn.contains(mouse))
            currentState = STATE_TOWER_INFO;
        else if (musicBtn.contains(mouse))
        {
            musicOn = !musicOn;
            AudioManager::getInstance().setMusicEnabled(musicOn);
            if (musicOn)
                AudioManager::getInstance().playMenuMusic();
        }
        else if (sfxBtn.contains(mouse))
        {
            sfxOn = !sfxOn;
            AudioManager::getInstance().setSFXEnabled(sfxOn);
        }
    }
}

void Game::handleLevelSelect(const sf::Event &event)
{
    if (const auto *mb = event.getIf<sf::Event::MouseButtonPressed>())
    {
        sf::Vector2f mouse = {(float)mb->position.x, (float)mb->position.y};
        sf::FloatRect card1({60.f, 130.f}, {190.f, 250.f});
        sf::FloatRect card2({305.f, 130.f}, {190.f, 250.f});
        sf::FloatRect card3({550.f, 130.f}, {190.f, 250.f});
        sf::FloatRect backBtn({20.f, 20.f}, {100.f, 36.f});

        if (card1.contains(mouse))
            startLevel(LEVEL_1, true);
        else if (card2.contains(mouse) && levelsUnlocked >= 2)
            startLevel(LEVEL_2, true);
        else if (card3.contains(mouse) && levelsUnlocked >= 3)
            startLevel(LEVEL_3, true);
        else if (backBtn.contains(mouse))
            currentState = STATE_HOME;
    }
    if (const auto *key = event.getIf<sf::Event::KeyPressed>())
        if (key->code == sf::Keyboard::Key::Escape)
            currentState = STATE_HOME;
}

void Game::handleGameplay(const sf::Event &event)
{
    if (const auto *key = event.getIf<sf::Event::KeyPressed>())
        if (key->code == sf::Keyboard::Key::Escape)
            currentState = STATE_PAUSED;

    if (const auto *mb = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (mb->button == sf::Mouse::Button::Left)
        {
            sf::Vector2f mouse = {(float)mb->position.x, (float)mb->position.y};
            if (mouse.x >= GAME_AREA_WIDTH)
            {
                float startY = 40.f, btnH = 80.f;
                for (int i = 0; i < 5; i++)
                {
                    float y = startY + i * (btnH + 6.f);
                    sf::FloatRect btnBounds({(float)GAME_AREA_WIDTH + 5.f, y}, {(float)PANEL_WIDTH - 10.f, btnH});
                    if (btnBounds.contains(mouse))
                    {
                        selectedTowerType = (selectedTowerType == i) ? -1 : i;
                        break;
                    }
                }
            }
            else
            {
                int col = grid.pixelToCol(mouse.x);
                int row = grid.pixelToRow(mouse.y);
                placeTower(col, row);
            }
        }
    }
}

void Game::handlePaused(const sf::Event &event)
{
    if (const auto *key = event.getIf<sf::Event::KeyPressed>())
        if (key->code == sf::Keyboard::Key::Escape)
            currentState = STATE_GAMEPLAY;
    if (const auto *mb = event.getIf<sf::Event::MouseButtonPressed>())
    {
        sf::Vector2f mouse = {(float)mb->position.x, (float)mb->position.y};
        sf::FloatRect resumeBtn({280.f, 238.f}, {240.f, 45.f});
        sf::FloatRect homeBtn({280.f, 298.f}, {240.f, 45.f});
        sf::FloatRect restartBtn({280.f, 358.f}, {240.f, 45.f});
        if (resumeBtn.contains(mouse))
            currentState = STATE_GAMEPLAY;
        else if (homeBtn.contains(mouse))
        {
            AudioManager::getInstance().playMenuMusic();
            currentState = STATE_HOME;
        }
        else if (restartBtn.contains(mouse))
            startLevel(currentLevel, true);
    }
}

void Game::handleGameOver(const sf::Event &event)
{
    if (const auto *mb = event.getIf<sf::Event::MouseButtonPressed>())
    {
        sf::Vector2f mouse = {(float)mb->position.x, (float)mb->position.y};
        sf::FloatRect retryBtn({280.f, 350.f}, {240.f, 50.f});
        if (retryBtn.contains(mouse))
        {
            lives = STARTING_LIVES;
            economy.reset();
            currentState = STATE_LEVEL_SELECT;
        }
    }
}

void Game::handleVictory(const sf::Event &event)
{
    if (const auto *mb = event.getIf<sf::Event::MouseButtonPressed>())
    {
        sf::Vector2f mouse = {(float)mb->position.x, (float)mb->position.y};
        sf::FloatRect menuBtn({300.f, 370.f}, {200.f, 50.f});
        if (menuBtn.contains(mouse))
        {
            AudioManager::getInstance().playMenuMusic();
            currentState = STATE_HOME;
        }
    }
    if (const auto *key = event.getIf<sf::Event::KeyPressed>())
        if (key->code == sf::Keyboard::Key::Escape)
        {
            AudioManager::getInstance().playMenuMusic();
            currentState = STATE_HOME;
        }
}

void Game::renderHome()
{
    sf::RectangleShape bg({(float)WINDOW_WIDTH, (float)WINDOW_HEIGHT});
    bg.setFillColor(sf::Color(8, 8, 20));
    window.draw(bg);

    drawStarfield(dt);

    for (int i = 0; i < 6; i++)
    {
        sf::RectangleShape v({(float)WINDOW_WIDTH, (float)WINDOW_HEIGHT});
        float s = (float)i * 18.f;
        v.setPosition({s, s});
        v.setSize({(float)WINDOW_WIDTH - s * 2, (float)WINDOW_HEIGHT - s * 2});
        v.setFillColor(sf::Color::Transparent);
        v.setOutlineColor(sf::Color(0, 0, 0, (uint8_t)(30 - i * 4)));
        v.setOutlineThickness(18.f);
        window.draw(v);
    }

    for (int i = 0; i < 4; i++)
    {
        sf::RectangleShape bar({(float)WINDOW_WIDTH, (float)(4 - i)});
        bar.setPosition({0.f, (float)i});
        bar.setFillColor(sf::Color(80 + i * 20, 130 + i * 10, 220, 200 - i * 40));
        window.draw(bar);
    }

    drawGlowRect(WINDOW_WIDTH - 720.f, 40.f, 640.f, 54.f, sf::Color(100, 150, 255), 5);
    sf::Text title(fontDecorative, "TOWER DEFENSE", 46);
    title.setFillColor(sf::Color(230, 190, 60));
    title.setStyle(sf::Text::Bold);
    sf::FloatRect tb = title.getLocalBounds();
    title.setOrigin({tb.position.x + tb.size.x / 2.f, tb.position.y + tb.size.y / 2.f});
    title.setPosition({WINDOW_WIDTH / 2.f, 68.f});
    window.draw(title);

    sf::Text sub(fontUI, "Diamond Rush", 17);
    sub.setFillColor(sf::Color(160, 180, 220));
    sf::FloatRect sb = sub.getLocalBounds();
    sub.setOrigin({sb.position.x + sb.size.x / 2.f, 0.f});
    sub.setPosition({WINDOW_WIDTH / 2.f, 100.f});
    window.draw(sub);

    sf::RectangleShape uline({380.f, 1.f});
    uline.setOrigin({190.f, 0.f});
    uline.setPosition({WINDOW_WIDTH / 2.f, 128.f});
    uline.setFillColor(sf::Color(100, 130, 200, 120));
    window.draw(uline);

    float cx = WINDOW_WIDTH / 2.f;
    float btnW = 260.f, btnH = 44.f;
    float btnX = cx - btnW / 2.f;

    sf::Vector2i mpos = sf::Mouse::getPosition(window);
    sf::Vector2f mf = {(float)mpos.x, (float)mpos.y};

    auto drawMenuBtn = [&](const char *label, float y, bool en)
    {
        bool hovered = sf::FloatRect({btnX, y}, {btnW, btnH}).contains(mf);
        if (hovered && en)
            drawGlowRect(btnX, y, btnW, btnH, sf::Color(80, 120, 220), 4);
        sf::RectangleShape btn({btnW, btnH});
        btn.setPosition({btnX, y});
        btn.setFillColor(en ? (hovered ? sf::Color(60, 95, 160) : sf::Color(38, 58, 110))
                            : sf::Color(28, 28, 40));
        btn.setOutlineColor(en ? (hovered ? sf::Color(120, 170, 255) : sf::Color(70, 105, 190))
                               : sf::Color(45, 45, 58));
        btn.setOutlineThickness(1.5f);
        window.draw(btn);
        if (en)
        {
            sf::RectangleShape stripe({3.f, btnH});
            stripe.setPosition({btnX, y});
            stripe.setFillColor(hovered ? sf::Color(140, 190, 255) : sf::Color(80, 120, 200));
            window.draw(stripe);
        }
        sf::Text t(fontUI, label, 17);
        t.setFillColor(en ? (hovered ? sf::Color::White : sf::Color(210, 220, 255))
                          : sf::Color(70, 70, 85));
        sf::FloatRect r = t.getLocalBounds();
        t.setOrigin({r.position.x + r.size.x / 2.f, r.position.y + r.size.y / 2.f});
        t.setPosition({cx, y + btnH / 2.f});
        window.draw(t);
    };

    drawMenuBtn("NEW GAME", 216.f, true);
    drawMenuBtn("RESUME GAME", 270.f, saveManager.getSaveExists());
    drawMenuBtn("HOW TO PLAY", 324.f, true);
    drawMenuBtn("TOWER GUIDE", 378.f, true);

    auto drawToggle = [&](const char *label, float tx, float ty, bool on)
    {
        bool hov = sf::FloatRect({tx, ty}, {144.f, 36.f}).contains(mf);
        sf::RectangleShape btn({144.f, 36.f});
        btn.setPosition({tx, ty});
        btn.setFillColor(on ? sf::Color(30, 85, 45) : sf::Color(85, 30, 30));
        btn.setOutlineColor(on ? sf::Color(60, 180, 80) : sf::Color(180, 55, 55));
        btn.setOutlineThickness(hov ? 2.f : 1.5f);
        window.draw(btn);
        sf::Text t(fontUI, std::string(label) + (on ? "  ON" : "  OFF"), 14);
        t.setFillColor(sf::Color(220, 225, 220));
        sf::FloatRect r = t.getLocalBounds();
        t.setOrigin({r.position.x + r.size.x / 2.f, r.position.y + r.size.y / 2.f});
        t.setPosition({tx + 72.f, ty + 18.f});
        window.draw(t);
    };

    drawToggle("MUSIC", cx - 154.f, 454.f, musicOn);
    drawToggle("SFX", cx + 10.f, 454.f, sfxOn);

    if (saveManager.getSaveExists())
    {
        sf::Text best(fontUI,
                      "Best: " + std::to_string(saveManager.getHighestDiamonds()) +
                          " diamonds  |  Wave " + std::to_string(saveManager.getWavesSurvived()),
                      13);
        best.setFillColor(sf::Color(140, 120, 60));
        sf::FloatRect r = best.getLocalBounds();
        best.setOrigin({r.position.x + r.size.x / 2.f, 0.f});
        best.setPosition({cx, 540.f});
        window.draw(best);
    }

    sf::Text version(fontUI, "v1.0", 11);
    version.setFillColor(sf::Color(45, 45, 60));
    version.setPosition({(float)WINDOW_WIDTH - 36.f, (float)WINDOW_HEIGHT - 20.f});
    window.draw(version);
}

void Game::renderLevelSelect()
{
    sf::RectangleShape bg({(float)WINDOW_WIDTH, (float)WINDOW_HEIGHT});
    bg.setFillColor(sf::Color(8, 8, 20));
    window.draw(bg);
    drawStarfield(dt);

    sf::RectangleShape backBtn({100.f, 36.f});
    backBtn.setPosition({20.f, 20.f});
    backBtn.setFillColor(sf::Color(38, 38, 58));
    backBtn.setOutlineColor(sf::Color(80, 80, 110));
    backBtn.setOutlineThickness(1.5f);
    window.draw(backBtn);
    sf::Text backT(fontUI, "< Menu", 15);
    backT.setFillColor(sf::Color(190, 195, 220));
    backT.setPosition({30.f, 29.f});
    window.draw(backT);

    sf::Text heading(fontDecorative, "Select Level", 44);
    heading.setFillColor(sf::Color(220, 180, 50));
    sf::FloatRect hb = heading.getLocalBounds();
    heading.setOrigin({hb.position.x + hb.size.x / 2.f, 0.f});
    heading.setPosition({WINDOW_WIDTH / 2.f, 52.f});
    window.draw(heading);

    sf::RectangleShape uline({400.f, 1.f});
    uline.setOrigin({200.f, 0.f});
    uline.setPosition({WINDOW_WIDTH / 2.f, 108.f});
    uline.setFillColor(sf::Color(200, 160, 40, 90));
    window.draw(uline);

    const char *names[3] = {"Crystal Valley", "Rocky Zigzag", "Twin Assault"};
    const char *difficulty[3] = {"Easy", "Medium", "Hard"};
    const char *desc[3] = {"U-shaped path", "Zigzag path", "Dual entry"};
    const char *desc2[3] = {"Open grass area", "Rocky terrain", "Short path"};
    sf::Color diffColor[3] = {sf::Color(80, 200, 80), sf::Color(220, 180, 50), sf::Color(220, 60, 60)};
    float xPos[3] = {60.f, 305.f, 550.f};

    sf::Vector2i mpos = sf::Mouse::getPosition(window);
    sf::Vector2f mf = {(float)mpos.x, (float)mpos.y};

    for (int i = 0; i < 3; i++)
    {
        bool locked = (i + 1) > levelsUnlocked;
        float cx = xPos[i] + 95.f;
        bool hovered = !locked && sf::FloatRect({xPos[i], 130.f}, {190.f, 250.f}).contains(mf);

        if (hovered)
            drawGlowRect(xPos[i], 130.f, 190.f, 250.f, diffColor[i], 4);

        sf::RectangleShape card({190.f, 250.f});
        card.setPosition({xPos[i], 130.f});
        card.setFillColor(locked ? sf::Color(18, 18, 28) : (hovered ? sf::Color(42, 46, 75) : sf::Color(30, 33, 55)));
        card.setOutlineColor(locked ? sf::Color(40, 40, 52) : i == 0 ? sf::Color(70, 170, 70)
                                                          : i == 1   ? sf::Color(190, 150, 35)
                                                                     : sf::Color(190, 45, 45));
        card.setOutlineThickness(hovered ? 2.5f : 1.5f);
        window.draw(card);

        sf::Text numText(fontDecorative, std::to_string(i + 1), 50);
        numText.setFillColor(locked ? sf::Color(38, 38, 48) : sf::Color(diffColor[i].r, diffColor[i].g, diffColor[i].b, 55));
        sf::FloatRect nr = numText.getLocalBounds();
        numText.setOrigin({nr.position.x + nr.size.x / 2.f, 0.f});
        numText.setPosition({cx, 140.f});
        window.draw(numText);

        sf::Text nameText(fontUI, locked ? "LOCKED" : names[i], 17);
        nameText.setFillColor(locked ? sf::Color(60, 60, 72) : sf::Color(225, 228, 255));
        sf::FloatRect r = nameText.getLocalBounds();
        nameText.setOrigin({r.position.x + r.size.x / 2.f, 0.f});
        nameText.setPosition({cx, 208.f});
        window.draw(nameText);

        if (!locked)
        {
            sf::Text diffText(fontUI, difficulty[i], 15);
            diffText.setFillColor(diffColor[i]);
            sf::FloatRect dr = diffText.getLocalBounds();
            diffText.setOrigin({dr.position.x + dr.size.x / 2.f, 0.f});
            diffText.setPosition({cx, 234.f});
            window.draw(diffText);

            sf::Text d1(fontUI, desc[i], 13);
            d1.setFillColor(sf::Color(140, 150, 175));
            sf::FloatRect de1 = d1.getLocalBounds();
            d1.setOrigin({de1.position.x + de1.size.x / 2.f, 0.f});
            d1.setPosition({cx, 256.f});
            window.draw(d1);

            sf::Text d2(fontUI, desc2[i], 13);
            d2.setFillColor(sf::Color(140, 150, 175));
            sf::FloatRect de2 = d2.getLocalBounds();
            d2.setOrigin({de2.position.x + de2.size.x / 2.f, 0.f});
            d2.setPosition({cx, 274.f});
            window.draw(d2);

            sf::RectangleShape playBtn({140.f, 32.f});
            playBtn.setOrigin({70.f, 16.f});
            playBtn.setPosition({cx, 350.f});
            playBtn.setFillColor(hovered ? sf::Color(55, 100, 160) : sf::Color(40, 72, 125));
            playBtn.setOutlineColor(sf::Color(80, 130, 200));
            playBtn.setOutlineThickness(1.f);
            window.draw(playBtn);
            sf::Text playT(fontUI, "PLAY", 14);
            playT.setFillColor(sf::Color::White);
            sf::FloatRect pt = playT.getLocalBounds();
            playT.setOrigin({pt.position.x + pt.size.x / 2.f, pt.position.y + pt.size.y / 2.f});
            playT.setPosition({cx, 350.f});
            window.draw(playT);
        }
        else
        {
            sf::Text lockT(fontUI, "Complete Level\n" + std::to_string(i) + " to unlock", 12);
            lockT.setFillColor(sf::Color(75, 75, 88));
            sf::FloatRect lt = lockT.getLocalBounds();
            lockT.setOrigin({lt.position.x + lt.size.x / 2.f, 0.f});
            lockT.setPosition({cx, 258.f});
            window.draw(lockT);
        }
    }

    sf::Text hint(fontUI, "Complete a level to unlock the next one", 13);
    hint.setFillColor(sf::Color(85, 85, 108));
    sf::FloatRect ht = hint.getLocalBounds();
    hint.setOrigin({ht.position.x + ht.size.x / 2.f, 0.f});
    hint.setPosition({WINDOW_WIDTH / 2.f, 410.f});
    window.draw(hint);
}

void Game::renderGameplay()
{
    grid.render(window);

    for (int i = 0; i < towerCount; i++)
    {
        if (!towerList[i] || !towerList[i]->isActive())
            continue;
        sf::CircleShape rc(towerList[i]->getRange());
        rc.setOrigin({towerList[i]->getRange(), towerList[i]->getRange()});
        rc.setPosition(towerList[i]->getPosition());
        rc.setFillColor(sf::Color(255, 255, 255, 8));
        rc.setOutlineColor(sf::Color(255, 255, 255, 25));
        rc.setOutlineThickness(1.f);
        window.draw(rc);
    }
    for (int i = 0; i < towerCount; i++)
        if (towerList[i] && towerList[i]->isActive())
            towerList[i]->render(window);
    for (int i = 0; i < enemyCount; i++)
        if (enemyList[i] && enemyList[i]->isActive())
            enemyList[i]->render(window);

    if (selectedTowerType >= 0)
    {
        sf::Vector2i mpos = sf::Mouse::getPosition(window);
        if (mpos.x < GAME_AREA_WIDTH)
        {
            int col = grid.pixelToCol((float)mpos.x);
            int row = grid.pixelToRow((float)mpos.y);
            sf::Vector2f center = grid.tileCenter(col, row);
            bool canPlace = grid.isPlaceable(col, row, selectedTowerType);

            sf::RectangleShape hl({(float)TILE_SIZE, (float)TILE_SIZE});
            hl.setPosition({center.x - TILE_SIZE / 2.f, center.y - TILE_SIZE / 2.f});
            hl.setFillColor(canPlace ? sf::Color(0, 255, 0, 55) : sf::Color(255, 0, 0, 55));
            window.draw(hl);

            float pr = 0.f;
            switch (selectedTowerType)
            {
            case TOWER_CANNON:
                pr = CANNON_RANGE;
                break;
            case TOWER_SNIPER:
                pr = SNIPER_RANGE;
                break;
            case TOWER_MACHINEGUN:
                pr = MACHINEGUN_RANGE;
                break;
            case TOWER_SLOW:
                pr = SLOW_RANGE;
                break;
            case TOWER_SPIKE:
                pr = (float)TILE_SIZE / 2.f;
                break;
            }
            sf::CircleShape rc(pr);
            rc.setOrigin({pr, pr});
            rc.setPosition(center);
            rc.setFillColor(sf::Color(255, 255, 255, 18));
            rc.setOutlineColor(sf::Color(255, 255, 255, 75));
            rc.setOutlineThickness(1.f);
            window.draw(rc);
        }
    }

    renderHUD();
    renderSidePanel();
}

void Game::renderPaused()
{
    renderGameplay();
    sf::RectangleShape overlay({(float)WINDOW_WIDTH, (float)WINDOW_HEIGHT});
    overlay.setFillColor(sf::Color(0, 0, 0, 170));
    window.draw(overlay);

    sf::Text text(fontDecorative, "PAUSED", 54);
    text.setFillColor(sf::Color(220, 180, 50));
    sf::FloatRect r = text.getLocalBounds();
    text.setOrigin({r.position.x + r.size.x / 2.f, r.position.y + r.size.y / 2.f});
    text.setPosition({WINDOW_WIDTH / 2.f, 180.f});
    window.draw(text);

    auto drawBtn = [&](const std::string &label, float y)
    {
        sf::RectangleShape btn({220.f, 45.f});
        btn.setOrigin({110.f, 22.5f});
        btn.setPosition({WINDOW_WIDTH / 2.f, y});
        btn.setFillColor(sf::Color(50, 78, 130));
        btn.setOutlineColor(sf::Color(90, 140, 210));
        btn.setOutlineThickness(2.f);
        window.draw(btn);
        sf::Text t(fontUI, label, 19);
        t.setFillColor(sf::Color::White);
        sf::FloatRect tr = t.getLocalBounds();
        t.setOrigin({tr.position.x + tr.size.x / 2.f, tr.position.y + tr.size.y / 2.f});
        t.setPosition({WINDOW_WIDTH / 2.f, y});
        window.draw(t);
    };
    drawBtn("Resume  (ESC)", 260.f);
    drawBtn("Main Menu", 320.f);
    drawBtn("Restart Level", 380.f);
}

void Game::renderGameOver()
{
    sf::RectangleShape bg({(float)WINDOW_WIDTH, (float)WINDOW_HEIGHT});
    bg.setFillColor(sf::Color(18, 4, 4));
    window.draw(bg);
    drawStarfield(dt);

    sf::Text text(fontDecorative, "GAME OVER", 62);
    text.setFillColor(sf::Color(210, 35, 35));
    sf::FloatRect r = text.getLocalBounds();
    text.setOrigin({r.position.x + r.size.x / 2.f, 0.f});
    text.setPosition({WINDOW_WIDTH / 2.f, 95.f});
    window.draw(text);

    sf::Text stats(fontUI,
                   "Diamonds earned: " + std::to_string(economy.getDiamonds()) +
                       "   Waves survived: " + std::to_string(waveManager->getCurrentWave()),
                   22);
    stats.setFillColor(sf::Color(195, 195, 195));
    sf::FloatRect sr = stats.getLocalBounds();
    stats.setOrigin({sr.position.x + sr.size.x / 2.f, 0.f});
    stats.setPosition({WINDOW_WIDTH / 2.f, 215.f});
    window.draw(stats);

    sf::RectangleShape btn({230.f, 50.f});
    btn.setOrigin({115.f, 25.f});
    btn.setPosition({WINDOW_WIDTH / 2.f, 360.f});
    btn.setFillColor(sf::Color(55, 82, 135));
    btn.setOutlineColor(sf::Color(90, 140, 210));
    btn.setOutlineThickness(2.f);
    window.draw(btn);
    sf::Text retry(fontUI, "Back to Level Select", 21);
    retry.setFillColor(sf::Color::White);
    sf::FloatRect rr = retry.getLocalBounds();
    retry.setOrigin({rr.position.x + rr.size.x / 2.f, rr.position.y + rr.size.y / 2.f});
    retry.setPosition({WINDOW_WIDTH / 2.f, 360.f});
    window.draw(retry);
}

void Game::renderVictory()
{
    sf::RectangleShape bg({(float)WINDOW_WIDTH, (float)WINDOW_HEIGHT});
    bg.setFillColor(sf::Color(4, 18, 4));
    window.draw(bg);
    drawStarfield(dt);

    sf::Text text(fontDecorative, "VICTORY!", 62);
    text.setFillColor(sf::Color(75, 210, 75));
    sf::FloatRect r = text.getLocalBounds();
    text.setOrigin({r.position.x + r.size.x / 2.f, 0.f});
    text.setPosition({WINDOW_WIDTH / 2.f, 95.f});
    window.draw(text);

    sf::Text stats(fontUI,
                   "Diamonds earned: " + std::to_string(economy.getDiamonds()) +
                       "   All " + std::to_string(waveManager->getTotalWaves()) + " waves cleared!",
                   22);
    stats.setFillColor(sf::Color(195, 195, 195));
    sf::FloatRect sr = stats.getLocalBounds();
    stats.setOrigin({sr.position.x + sr.size.x / 2.f, 0.f});
    stats.setPosition({WINDOW_WIDTH / 2.f, 215.f});
    window.draw(stats);

    sf::RectangleShape btn({200.f, 50.f});
    btn.setOrigin({100.f, 25.f});
    btn.setPosition({WINDOW_WIDTH / 2.f, 370.f});
    btn.setFillColor(sf::Color(55, 82, 135));
    btn.setOutlineColor(sf::Color(90, 140, 210));
    btn.setOutlineThickness(2.f);
    window.draw(btn);
    sf::Text menu(fontUI, "Back to Menu", 21);
    menu.setFillColor(sf::Color::White);
    sf::FloatRect mr = menu.getLocalBounds();
    menu.setOrigin({mr.position.x + mr.size.x / 2.f, mr.position.y + mr.size.y / 2.f});
    menu.setPosition({WINDOW_WIDTH / 2.f, 370.f});
    window.draw(menu);
}

void Game::renderHUD()
{
    window.draw(hudBar);

    sf::Text diamonds(fontUI, "Diamonds: " + std::to_string(economy.getDiamonds()), 21);
    diamonds.setFillColor(sf::Color(220, 180, 50));
    diamonds.setPosition({18.f, (float)GAME_AREA_HEIGHT + 12.f});
    window.draw(diamonds);

    sf::Text livesText(fontUI, "Lives: " + std::to_string(lives), 21);
    livesText.setFillColor(sf::Color(220, 75, 75));
    livesText.setPosition({215.f, (float)GAME_AREA_HEIGHT + 12.f});
    window.draw(livesText);

    sf::Text waveText(fontUI,
                      "Wave: " + std::to_string(waveManager->getCurrentWave()) +
                          " / " + std::to_string(waveManager->getTotalWaves()),
                      21);
    waveText.setFillColor(sf::Color(175, 220, 175));
    waveText.setPosition({375.f, (float)GAME_AREA_HEIGHT + 12.f});
    window.draw(waveText);

    if (waveManager->isOnBreak())
    {
        sf::Text breakText(fontUI,
                           "Next wave in: " + std::to_string((int)waveManager->getBreakTimer() + 1) + "s", 19);
        breakText.setFillColor(sf::Color(175, 175, 255));
        breakText.setPosition({18.f, (float)GAME_AREA_HEIGHT + 44.f});
        window.draw(breakText);
    }
}

void Game::renderSidePanel()
{
    window.draw(sidePanel);

    sf::Text header(fontUI, "Towers", 19);
    header.setFillColor(sf::Color(220, 180, 50));
    header.setPosition({(float)GAME_AREA_WIDTH + 10.f, 8.f});
    window.draw(header);

    const char *towerNames[5] = {"Cannon", "Sniper", "MachineGun", "Slow", "Spike"};
    int towerCosts[5] = {CANNON_COST, SNIPER_COST, MACHINEGUN_COST, SLOW_COST, SPIKE_COST};

    float startY = 40.f, btnH = 80.f;
    float btnW = (float)PANEL_WIDTH - 10.f;
    float panelX = (float)GAME_AREA_WIDTH + 5.f;
    AssetManager &am = AssetManager::getInstance();

    for (int i = 0; i < 5; i++)
    {
        float y = startY + i * (btnH + 6.f);
        bool selected = (selectedTowerType == i);
        bool canAfford = (economy >= towerCosts[i]);

        sf::RectangleShape btn({btnW, btnH});
        btn.setPosition({panelX, y});
        btn.setFillColor(selected ? sf::Color(65, 95, 155) : canAfford ? sf::Color(42, 42, 58)
                                                                       : sf::Color(32, 32, 44));
        btn.setOutlineColor(selected ? sf::Color(110, 160, 245) : sf::Color(65, 65, 85));
        btn.setOutlineThickness(selected ? 2.f : 1.f);
        window.draw(btn);

        sf::Sprite icon(am.getTowerTexture(i));
        sf::Vector2u sz = icon.getTexture().getSize();
        if (sz.x > 0 && sz.y > 0)
        {
            float scale = 36.f / std::max((float)sz.x, (float)sz.y);
            icon.setScale({scale, scale});
        }
        icon.setPosition({panelX + 4.f, y + (btnH - 36.f) / 2.f});
        if (!canAfford)
            icon.setColor(sf::Color(110, 110, 110));
        window.draw(icon);

        sf::Text nameText(fontUI, towerNames[i], 14);
        nameText.setFillColor(canAfford ? sf::Color::White : sf::Color(110, 110, 110));
        nameText.setPosition({panelX + 44.f, y + 8.f});
        window.draw(nameText);

        sf::Text costText(fontUI, "$" + std::to_string(towerCosts[i]), 13);
        costText.setFillColor(canAfford ? sf::Color(220, 180, 50) : sf::Color(145, 72, 72));
        costText.setPosition({panelX + 44.f, y + 28.f});
        window.draw(costText);

        int dmg = (i == 3) ? 0 : (i == 0 ? CANNON_DAMAGE : i == 1 ? SNIPER_DAMAGE
                                                       : i == 2   ? MACHINEGUN_DAMAGE
                                                                  : SPIKE_DAMAGE);
        sf::Text dmgText(fontUI, "DMG:" + std::to_string(dmg), 12);
        dmgText.setFillColor(sf::Color(150, 195, 150));
        dmgText.setPosition({panelX + 44.f, y + 48.f});
        window.draw(dmgText);
    }
}

void Game::handleInstructions(const sf::Event &event)
{
    if (const auto *mb = event.getIf<sf::Event::MouseButtonPressed>())
    {
        sf::FloatRect backBtn({300.f, 490.f}, {200.f, 45.f});
        sf::Vector2f mouse = {(float)mb->position.x, (float)mb->position.y};
        if (backBtn.contains(mouse))
            currentState = STATE_HOME;
    }
    if (const auto *key = event.getIf<sf::Event::KeyPressed>())
        if (key->code == sf::Keyboard::Key::Escape)
            currentState = STATE_HOME;
}

void Game::renderInstructions()
{
    sf::RectangleShape bg({(float)WINDOW_WIDTH, (float)WINDOW_HEIGHT});
    bg.setFillColor(sf::Color(12, 12, 25));
    window.draw(bg);
    drawStarfield(dt);

    sf::Text title(fontDecorative, "How to Play", 46);
    title.setFillColor(sf::Color(220, 180, 50));
    sf::FloatRect tb = title.getLocalBounds();
    title.setOrigin({tb.position.x + tb.size.x / 2.f, 0.f});
    title.setPosition({WINDOW_WIDTH / 2.f, 28.f});
    window.draw(title);

    const char *lines[] = {
        "- Enemies follow the path from entry (red) to base (purple).",
        "- You lose a life each time an enemy reaches the base.",
        "- Click a tower in the right panel to select it.",
        "- Click on grass tiles to place the selected tower.",
        "- SpikeTrap can be placed on the PATH tiles.",
        "- Towers attack enemies automatically when in range.",
        "- Earn diamonds by defeating enemies.",
        "- Survive all 5 waves to win!",
        "- Press ESC to pause during gameplay.",
        "",
        "Enemy types:",
        "  Basic   - standard speed and HP.",
        "  Fast    - low HP but very quick.",
        "  Tank    - slow but very high HP.",
        "  Flying  - ignores path, flies straight to base.",
        "  Split   - spawns 2 Basic enemies on death.",
    };
    for (int i = 0; i < 16; i++)
    {
        sf::Text line(fontUI, lines[i], 17);
        line.setFillColor(i >= 10 ? sf::Color(175, 220, 175) : sf::Color(195, 200, 220));
        line.setPosition({55.f, 108.f + i * 24.f});
        window.draw(line);
    }

    sf::RectangleShape btn({200.f, 44.f});
    btn.setOrigin({100.f, 22.f});
    btn.setPosition({WINDOW_WIDTH / 2.f, 512.f});
    btn.setFillColor(sf::Color(50, 78, 130));
    btn.setOutlineColor(sf::Color(90, 140, 210));
    btn.setOutlineThickness(2.f);
    window.draw(btn);
    sf::Text back(fontUI, "Back", 19);
    back.setFillColor(sf::Color::White);
    sf::FloatRect br = back.getLocalBounds();
    back.setOrigin({br.position.x + br.size.x / 2.f, br.position.y + br.size.y / 2.f});
    back.setPosition({WINDOW_WIDTH / 2.f, 512.f});
    window.draw(back);
}

void Game::handleTowerInfo(const sf::Event &event)
{
    if (const auto *mb = event.getIf<sf::Event::MouseButtonPressed>())
    {
        sf::FloatRect backBtn({300.f, 530.f}, {200.f, 45.f});
        sf::Vector2f mouse = {(float)mb->position.x, (float)mb->position.y};
        if (backBtn.contains(mouse))
            currentState = STATE_HOME;
    }
    if (const auto *key = event.getIf<sf::Event::KeyPressed>())
        if (key->code == sf::Keyboard::Key::Escape)
            currentState = STATE_HOME;
}

void Game::renderTowerInfo()
{
    sf::RectangleShape bg({(float)WINDOW_WIDTH, (float)WINDOW_HEIGHT});
    bg.setFillColor(sf::Color(12, 12, 25));
    window.draw(bg);
    drawStarfield(dt);

    sf::Text title(fontDecorative, "Tower Guide", 46);
    title.setFillColor(sf::Color(220, 180, 50));
    sf::FloatRect tb = title.getLocalBounds();
    title.setOrigin({tb.position.x + tb.size.x / 2.f, 0.f});
    title.setPosition({WINDOW_WIDTH / 2.f, 18.f});
    window.draw(title);

    const char *tNames[5] = {"Cannon Tower", "Sniper Tower", "Machine Gun Tower", "Slow Tower", "Spike Trap"};
    int tCosts[5] = {CANNON_COST, SNIPER_COST, MACHINEGUN_COST, SLOW_COST, SPIKE_COST};
    int tDmg[5] = {CANNON_DAMAGE, SNIPER_DAMAGE, MACHINEGUN_DAMAGE, 0, SPIKE_DAMAGE};
    const char *tRange[5] = {"Medium", "Very Long", "Short", "Medium", "On tile"};
    const char *tRate[5] = {"Slow", "Very Slow", "Very Fast", "Pulse", "Fast"};
    const char *tNotes[5] = {
        "High damage, good all-rounder.",
        "One-shots Basic enemies. Long range.",
        "Low dmg per shot but high DPS.",
        "Slows all enemies in AoE. No damage.",
        "Placed on PATH. Damages walkers."};
    sf::Color rowColors[2] = {sf::Color(30, 30, 50), sf::Color(22, 22, 40)};

    for (int i = 0; i < 5; i++)
    {
        float y = 88.f + i * 88.f;
        sf::RectangleShape row({(float)WINDOW_WIDTH - 40.f, 82.f});
        row.setPosition({20.f, y});
        row.setFillColor(rowColors[i % 2]);
        row.setOutlineColor(sf::Color(62, 62, 92));
        row.setOutlineThickness(1.f);
        window.draw(row);

        sf::Text name(fontUI, tNames[i], 19);
        name.setFillColor(sf::Color(220, 180, 50));
        name.setPosition({30.f, y + 5.f});
        window.draw(name);

        sf::Text stats(fontUI,
                       "Cost: $" + std::to_string(tCosts[i]) +
                           "   Damage: " + std::to_string(tDmg[i]) +
                           "   Range: " + tRange[i] +
                           "   Fire Rate: " + tRate[i],
                       15);
        stats.setFillColor(sf::Color(175, 195, 218));
        stats.setPosition({30.f, y + 30.f});
        window.draw(stats);

        sf::Text notes(fontUI, tNotes[i], 14);
        notes.setFillColor(sf::Color(155, 195, 155));
        notes.setPosition({30.f, y + 55.f});
        window.draw(notes);
    }

    sf::RectangleShape btn({200.f, 44.f});
    btn.setOrigin({100.f, 22.f});
    btn.setPosition({WINDOW_WIDTH / 2.f, 550.f});
    btn.setFillColor(sf::Color(50, 78, 130));
    btn.setOutlineColor(sf::Color(90, 140, 210));
    btn.setOutlineThickness(2.f);
    window.draw(btn);
    sf::Text back(fontUI, "Back", 19);
    back.setFillColor(sf::Color::White);
    sf::FloatRect br = back.getLocalBounds();
    back.setOrigin({br.position.x + br.size.x / 2.f, br.position.y + br.size.y / 2.f});
    back.setPosition({WINDOW_WIDTH / 2.f, 550.f});
    window.draw(back);
}

void Game::handlePrep(const sf::Event &event)
{
    handleGameplay(event);
    if (const auto *mb = event.getIf<sf::Event::MouseButtonPressed>())
    {
        sf::Vector2f mouse = {(float)mb->position.x, (float)mb->position.y};
        sf::FloatRect startBtn({GAME_AREA_WIDTH / 2.f - 90.f, GAME_AREA_HEIGHT - 55.f}, {180.f, 40.f});
        if (startBtn.contains(mouse))
        {
            prepTimer = 0.f;
            currentState = STATE_GAMEPLAY;
        }
    }
}

void Game::renderPrep()
{
    grid.render(window);

    for (int i = 0; i < towerCount; i++)
    {
        if (!towerList[i] || !towerList[i]->isActive())
            continue;
        sf::CircleShape rc(towerList[i]->getRange());
        rc.setOrigin({towerList[i]->getRange(), towerList[i]->getRange()});
        rc.setPosition(towerList[i]->getPosition());
        rc.setFillColor(sf::Color(255, 255, 255, 8));
        rc.setOutlineColor(sf::Color(255, 255, 255, 30));
        rc.setOutlineThickness(1.f);
        window.draw(rc);
        towerList[i]->render(window);
    }

    if (selectedTowerType >= 0)
    {
        sf::Vector2i mpos = sf::Mouse::getPosition(window);
        if (mpos.x < GAME_AREA_WIDTH)
        {
            int col = grid.pixelToCol((float)mpos.x);
            int row = grid.pixelToRow((float)mpos.y);
            sf::Vector2f center = grid.tileCenter(col, row);
            bool canPlace = grid.isPlaceable(col, row, selectedTowerType);

            sf::RectangleShape hl({(float)TILE_SIZE, (float)TILE_SIZE});
            hl.setPosition({center.x - TILE_SIZE / 2.f, center.y - TILE_SIZE / 2.f});
            hl.setFillColor(canPlace ? sf::Color(0, 255, 0, 55) : sf::Color(255, 0, 0, 55));
            window.draw(hl);

            float pr = 0.f;
            switch (selectedTowerType)
            {
            case TOWER_CANNON:
                pr = CANNON_RANGE;
                break;
            case TOWER_SNIPER:
                pr = SNIPER_RANGE;
                break;
            case TOWER_MACHINEGUN:
                pr = MACHINEGUN_RANGE;
                break;
            case TOWER_SLOW:
                pr = SLOW_RANGE;
                break;
            case TOWER_SPIKE:
                pr = (float)TILE_SIZE / 2.f;
                break;
            }
            sf::CircleShape rc(pr);
            rc.setOrigin({pr, pr});
            rc.setPosition(center);
            rc.setFillColor(sf::Color(255, 255, 255, 18));
            rc.setOutlineColor(sf::Color(255, 255, 255, 75));
            rc.setOutlineThickness(1.f);
            window.draw(rc);
        }
    }

    renderHUD();
    renderSidePanel();

    sf::RectangleShape banner({(float)GAME_AREA_WIDTH, 50.f});
    banner.setPosition({0.f, GAME_AREA_HEIGHT / 2.f - 25.f});
    banner.setFillColor(sf::Color(0, 0, 0, 165));
    window.draw(banner);

    sf::Text prepText(fontUI, "PREPARATION PHASE  -  Place your towers!  (" + std::to_string((int)prepTimer + 1) + "s)", 19);
    prepText.setFillColor(sf::Color(220, 220, 75));
    sf::FloatRect pt = prepText.getLocalBounds();
    prepText.setOrigin({pt.position.x + pt.size.x / 2.f, pt.position.y + pt.size.y / 2.f});
    prepText.setPosition({GAME_AREA_WIDTH / 2.f, GAME_AREA_HEIGHT / 2.f});
    window.draw(prepText);

    sf::RectangleShape startBtn({180.f, 40.f});
    startBtn.setPosition({GAME_AREA_WIDTH / 2.f - 90.f, GAME_AREA_HEIGHT - 55.f});
    startBtn.setFillColor(sf::Color(48, 128, 48));
    startBtn.setOutlineColor(sf::Color(70, 195, 70));
    startBtn.setOutlineThickness(2.f);
    window.draw(startBtn);
    sf::Text startT(fontUI, "Start Wave Now!", 16);
    startT.setFillColor(sf::Color::White);
    sf::FloatRect st = startT.getLocalBounds();
    startT.setOrigin({st.position.x + st.size.x / 2.f, st.position.y + st.size.y / 2.f});
    startT.setPosition({GAME_AREA_WIDTH / 2.f, GAME_AREA_HEIGHT - 35.f});
    window.draw(startT);
}

void Game::handleLevelComplete(const sf::Event &event)
{
    if (const auto *mb = event.getIf<sf::Event::MouseButtonPressed>())
    {
        sf::Vector2f mouse = {(float)mb->position.x, (float)mb->position.y};
        sf::FloatRect nextBtn({220.f, 330.f}, {180.f, 48.f});
        sf::FloatRect menuBtn({420.f, 330.f}, {160.f, 48.f});
        if (nextBtn.contains(mouse) && levelsUnlocked > currentLevel + 1)
            startLevel(currentLevel + 1, false);
        else if (menuBtn.contains(mouse))
        {
            AudioManager::getInstance().playMenuMusic();
            currentState = STATE_HOME;
        }
    }
    if (const auto *key = event.getIf<sf::Event::KeyPressed>())
        if (key->code == sf::Keyboard::Key::Escape)
        {
            AudioManager::getInstance().playMenuMusic();
            currentState = STATE_HOME;
        }
}

void Game::renderLevelComplete()
{
    sf::RectangleShape bg({(float)WINDOW_WIDTH, (float)WINDOW_HEIGHT});
    bg.setFillColor(sf::Color(8, 20, 8));
    window.draw(bg);
    drawStarfield(dt);

    for (int i = 0; i < 4; i++)
    {
        sf::RectangleShape bar({(float)WINDOW_WIDTH, (float)(4 - i)});
        bar.setPosition({0.f, (float)i});
        bar.setFillColor(sf::Color(50, 180 + i * 10, 60, 200 - i * 40));
        window.draw(bar);
    }

    sf::Text title(fontUI, "LEVEL COMPLETE!", 34);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(sf::Color(75, 220, 75));
    sf::FloatRect tb = title.getLocalBounds();
    title.setOrigin({tb.position.x + tb.size.x / 2.f, tb.position.y + tb.size.y / 2.f});
    title.setPosition({WINDOW_WIDTH / 2.f, 68.f});
    window.draw(title);

    sf::RectangleShape uline({400.f, 1.f});
    uline.setOrigin({200.f, 0.f});
    uline.setPosition({WINDOW_WIDTH / 2.f, 98.f});
    uline.setFillColor(sf::Color(50, 165, 50, 110));
    window.draw(uline);

    sf::RectangleShape box({340.f, 120.f});
    box.setOrigin({170.f, 60.f});
    box.setPosition({WINDOW_WIDTH / 2.f, 192.f});
    box.setFillColor(sf::Color(16, 36, 16));
    box.setOutlineColor(sf::Color(45, 130, 45));
    box.setOutlineThickness(1.5f);
    window.draw(box);

    auto drawStat = [&](const std::string &label, const std::string &val, float y)
    {
        sf::Text l(fontUI, label, 16);
        l.setFillColor(sf::Color(155, 195, 155));
        l.setPosition({WINDOW_WIDTH / 2.f - 148.f, y});
        window.draw(l);
        sf::Text v(fontUI, val, 16);
        v.setFillColor(sf::Color(215, 235, 215));
        sf::FloatRect vr = v.getLocalBounds();
        v.setOrigin({vr.position.x + vr.size.x, 0.f});
        v.setPosition({WINDOW_WIDTH / 2.f + 148.f, y});
        window.draw(v);
    };
    drawStat("Diamonds:", std::to_string(economy.getDiamonds()), 146.f);
    drawStat("Lives remaining:", std::to_string(lives), 174.f);
    drawStat("Waves cleared:", std::to_string(waveManager->getTotalWaves()), 202.f);

    sf::Text carry(fontUI, "Diamonds & lives carry to the next level", 13);
    carry.setFillColor(sf::Color(90, 160, 90));
    sf::FloatRect cr = carry.getLocalBounds();
    carry.setOrigin({cr.position.x + cr.size.x / 2.f, 0.f});
    carry.setPosition({WINDOW_WIDTH / 2.f, 268.f});
    window.draw(carry);

    float btnY = 330.f;
    if (currentLevel < LEVEL_3)
    {
        sf::RectangleShape nextBtn({200.f, 44.f});
        nextBtn.setOrigin({100.f, 22.f});
        nextBtn.setPosition({WINDOW_WIDTH / 2.f - 115.f, btnY});
        nextBtn.setFillColor(sf::Color(36, 82, 142));
        nextBtn.setOutlineColor(sf::Color(65, 132, 210));
        nextBtn.setOutlineThickness(1.5f);
        window.draw(nextBtn);
        sf::Text nextT(fontUI, "NEXT LEVEL", 16);
        nextT.setFillColor(sf::Color::White);
        sf::FloatRect nt = nextT.getLocalBounds();
        nextT.setOrigin({nt.position.x + nt.size.x / 2.f, nt.position.y + nt.size.y / 2.f});
        nextT.setPosition({WINDOW_WIDTH / 2.f - 115.f, btnY});
        window.draw(nextT);
    }

    sf::RectangleShape menuBtn({180.f, 44.f});
    menuBtn.setOrigin({90.f, 22.f});
    menuBtn.setPosition({WINDOW_WIDTH / 2.f + 110.f, btnY});
    menuBtn.setFillColor(sf::Color(42, 42, 62));
    menuBtn.setOutlineColor(sf::Color(80, 80, 112));
    menuBtn.setOutlineThickness(1.5f);
    window.draw(menuBtn);
    sf::Text menuT(fontUI, "MAIN MENU", 16);
    menuT.setFillColor(sf::Color(195, 198, 220));
    sf::FloatRect mt = menuT.getLocalBounds();
    menuT.setOrigin({mt.position.x + mt.size.x / 2.f, mt.position.y + mt.size.y / 2.f});
    menuT.setPosition({WINDOW_WIDTH / 2.f + 110.f, btnY});
    window.draw(menuT);
}