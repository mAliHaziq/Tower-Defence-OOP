cmake_minimum_required(VERSION 3.15)
project(TowerDefense)

# MSYS2 will find SFML 3 automatically now
find_package(SFML 3 COMPONENTS Graphics Window System Audio REQUIRED)

add_executable(TowerDefense src/main.cpp)

# Link the libraries
target_link_libraries(TowerDefense SFML::Graphics SFML::Audio)