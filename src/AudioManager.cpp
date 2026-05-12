#include "AudioManager.h"
#include <iostream>


void AudioManager::loadAll() {
    if (!menuMusic.openFromFile("assets/audio/music_menu.mp3"))
        std::cerr << "AudioManager: failed to load music_menu.mp3\n";
    else {
        menuMusic.setLooping(true);
        menuMusic.setVolume(50.f);
    }

    if (!gameplayMusic.openFromFile("assets/audio/music_gameplay.mp3"))
        std::cerr << "AudioManager: failed to load music_gameplay.mp3\n";
    else {
        gameplayMusic.setLooping(true);
        gameplayMusic.setVolume(40.f);
    }

    const char* sfxPaths[SFX_COUNT] = {
        "assets/audio/sfx_cannon.mp3",
        "assets/audio/sfx_sniper.mp3",
        "assets/audio/sfx_machinegun.mp3",
        "assets/audio/sfx_enemy_death.mp3",
        "assets/audio/sfx_life_lost.mp3",
        "assets/audio/sfx_wave_complete.mp3",
        "assets/audio/sfx_place_tower.mp3"
    };

    for (int i = 0; i < SFX_COUNT; i++) {
        if (!sfxBuffers[i].loadFromFile(sfxPaths[i])) {
            std::cerr << "AudioManager: failed to load " << sfxPaths[i] << "\n";
        } else {
            sfxSounds[i] = new sf::Sound(sfxBuffers[i]);
        }
    }
}

void AudioManager::playMenuMusic() {
    if (!musicEnabled) return;
    gameplayMusic.stop();
    menuMusic.play();
}

void AudioManager::playGameplayMusic() {
    if (!musicEnabled) return;
    menuMusic.stop();
    gameplayMusic.play();
}

void AudioManager::stopMusic() {
    menuMusic.stop();
    gameplayMusic.stop();
}

void AudioManager::playSFX(int sfxId) {
    if (!sfxEnabled) return;
    if (sfxId < 0 || sfxId >= SFX_COUNT) return;
    if (sfxSounds[sfxId]) sfxSounds[sfxId]->play();
}

void AudioManager::setMusicEnabled(bool enabled) {
    musicEnabled = enabled;
    if (!enabled) stopMusic();
}

void AudioManager::setSFXEnabled(bool enabled) {
    sfxEnabled = enabled;
}