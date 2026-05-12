# Diamond Rush — Tower Defense

A tower defense game I built in C++17 using SFML 3.0 for my OOP course project. Place towers, stop waves of enemies from reaching your base, and survive all 3 levels. It's got 5 tower types, 5 enemy types, a working save system, and music/sound effects.

---

## Building and Running

You'll need MSYS2 with the ucrt64 toolchain, CMake 3.16+, and SFML 3.0.2.

**Step 1 — Install SFML** (if you haven't already)

Open the MSYS2 UCRT64 terminal and run:
```bash
pacman -S mingw-w64-ucrt-x86_64-sfml
```

**Step 2 — Clone and build**
```bash
git clone https://github.com/YourUsername/TowerDefense-OOP.git
cd TowerDefense-OOP
mkdir build && cd build
cmake .. -G "MinGW Makefiles"
cmake --build .
```

**Step 3 — Run**
```bash
./TowerDefense.exe
```

Assets get copied to `build/assets/` automatically when CMake runs. If something looks missing, just re-run `cmake ..` from the build folder.

---

## GUI Library — SFML 3.0.2

I used [SFML](https://www.sfml-dev.org/) (Simple and Fast Multimedia Library) for rendering, audio, and input. The install command above is all you need if you're on MSYS2/MinGW. If you're setting it up manually, the [official download page](https://www.sfml-dev.org/download.php) has guides for different compilers.

---

## How to Play

- Click a tower in the right panel to select it, then click a green tile on the map to place it
- Click the same tower button again to deselect
- Press `ESC` to pause
- Each level starts with a 20-second prep phase — use it to set up your towers before the first wave
- Hit "Start Wave Now!" if you're ready early

You start with 150 diamonds and 20 lives. Diamonds carry over between levels, so don't blow everything on Level 1.

### Towers

| Tower | Cost | Damage | Range | Notes |
|-------|------|--------|-------|-------|
| Cannon | 100 | 50 | 128px | Good all-rounder |
| Sniper | 125 | 100 | 256px | One-shots basic enemies |
| Machine Gun | 75 | 10 | 80px | Shreds slow enemies up close |
| Slow Tower | 80 | 0 | 96px | Halves enemy speed in an AoE |
| Spike Trap | 50 | 20 | 16px | Goes on the path, not grass |

### Enemies

| Enemy | HP | Speed | Reward (diamonds) |
|-------|----|-------|--------|
| Basic | 100 | Medium | 10 |
| Fast | 30 | Very fast | 15 |
| Tank | 400 | Very slow | 25 |
| Flying | 60 | Medium | 20 |
| Brute | 400 | Very fast | 40 |

The Brute is the scary one — tank HP with fast enemy speed. You'll meet them in the later waves.

---

## Project Structure

```
TowerDefense OOP/
├── src/
│   ├── main.cpp
│   ├── Game.h / Game.cpp
│   ├── Constants.h / GameState.h
│   ├── Economy.h
│   ├── Grid.h / Grid.cpp
│   ├── WaveManager.h / WaveManager.cpp
│   ├── AssetManager.h / AssetManager.cpp
│   ├── AudioManager.h / AudioManager.cpp
│   ├── SaveManager.h / SaveManager.cpp
│   ├── Projectile.h / Projectile.cpp
│   └── entities/
│       ├── Enemy.h / Enemy.cpp
│       ├── Tower.h / Tower.cpp
│       ├── enemies/   (Basic, Fast, Tank, Flying, Brute)
│       └── towers/    (Cannon, Sniper, MachineGun, Slow, Spike)
└── src/assets/
    ├── tiles/, enemies/, towers/, projectiles/, ui/, audio/
    └── font_decorative.ttf, font_ui.ttf
```

---

## OOP Stuff (for the graders)

- **Inheritance** — `Entity → Enemy → 5 subclasses`, `Entity → Tower → 5 subclasses`
- **Polymorphism** — `update()`, `attack()`, `move()`, `takeDamage()`, `render()` are all virtual and overridden per class
- **Encapsulation** — everything's private/protected with getters and setters
- **Abstract classes** — `Entity`, `Enemy`, and `Tower` all have pure virtual methods
- **Operator overloading** — the `Economy` class uses `+=`, `-=`, and `>=` for spending/earning diamonds
- **Singleton pattern** — `AssetManager` and `AudioManager` use a Meyer's singleton (static local instance)

---

## Save System

The game saves to `build/save.txt` whenever you complete a wave or get a game over. It tracks your best diamond count, waves survived, highest level reached, and which levels are unlocked — so you don't have to replay Level 1 every time you open the game.

If you want to reset everything, just delete `save.txt`.

---

## Known Issues

- No tower selling — once a tower is down, it's down. Plan carefully.
- Sprites don't rotate, so enemies always face the same direction regardless of which way they're moving.
- No animations — everything is static sprites.
- Music/SFX toggle settings aren't saved between sessions.
- Only tested on Windows with MinGW. SFML works on other platforms but I haven't tried building there.
- If you have an old `save.txt` from a previous version (3 lines instead of 4), it'll get reset automatically.