#pragma once
#include <string>

class SaveManager {
private:
    static const char* SAVE_FILE;

    int  highestDiamonds;
    int  wavesSurvived;
    int  levelReached;
    int  levelsUnlocked;  
    bool hasSave;

public:
    SaveManager();

    void load();
    void save();
    void update(int diamonds, int waves, int level, int unlocked);

    int  getHighestDiamonds() const { return highestDiamonds; }
    int  getWavesSurvived()   const { return wavesSurvived; }
    int  getLevelReached()    const { return levelReached; }
    int  getLevelsUnlocked()  const { return levelsUnlocked; }
    bool getSaveExists()      const { return hasSave; }
};