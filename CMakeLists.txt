cmake_minimum_required(VERSION 3.15)
project(TowerDefense)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 COMPONENTS Graphics Window System Audio REQUIRED)

set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/Grid.cpp
    src/Projectile.cpp
    src/AssetManager.cpp
    src/SaveManager.cpp
    src/WaveManager.cpp
    src/AudioManager.cpp
    src/entities/Enemy.cpp
    src/entities/Tower.cpp
    src/entities/enemies/BasicEnemy.cpp
    src/entities/enemies/FastEnemy.cpp
    src/entities/enemies/FlyingEnemy.cpp
    src/entities/enemies/TankEnemy.cpp
    src/entities/enemies/SplitEnemy.cpp
    src/entities/enemies/BruteEnemy.cpp
    src/entities/towers/CannonTower.cpp
    src/entities/towers/SniperTower.cpp
    src/entities/towers/MachineGunTower.cpp
    src/entities/towers/SlowTower.cpp
    src/entities/towers/SpikeTrap.cpp
)

add_executable(TowerDefense ${SOURCES})

target_include_directories(TowerDefense PRIVATE src)

target_link_libraries(TowerDefense SFML::Graphics SFML::Window SFML::System SFML::Audio)

file(COPY ${CMAKE_SOURCE_DIR}/src/assets DESTINATION ${CMAKE_BINARY_DIR})
