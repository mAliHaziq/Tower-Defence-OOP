#pragma once

#include <SFML/Audio.hpp>


const int SFX_CANNON        = 0;
const int SFX_SNIPER        = 1;
const int SFX_MACHINEGUN    = 2;
const int SFX_ENEMY_DEATH   = 3;
const int SFX_LIFE_LOST     = 4;
const int SFX_WAVE_COMPLETE = 5;
const int SFX_PLACE_TOWER   = 6;
const int SFX_COUNT         = 7;

class AudioManager {
private:
    sf::Music menuMusic;
    sf::Music gameplayMusic;

    sf::SoundBuffer sfxBuffers[SFX_COUNT];
    sf::Sound*      sfxSounds[SFX_COUNT];

    bool musicEnabled;
    bool sfxEnabled;

    AudioManager() : musicEnabled(true), sfxEnabled(true) {
        for (int i = 0; i < SFX_COUNT; i++) sfxSounds[i] = nullptr;
    }

public:
    static AudioManager& getInstance() {
        static AudioManager instance;
        return instance;
    }

    AudioManager(const AudioManager&)            = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    ~AudioManager() {
        for (int i = 0; i < SFX_COUNT; i++) delete sfxSounds[i];
    }

    void loadAll();

    void playMenuMusic();
    void playGameplayMusic();
    void stopMusic();

    void playSFX(int sfxId);

    void setMusicEnabled(bool enabled);
    void setSFXEnabled(bool enabled);
};