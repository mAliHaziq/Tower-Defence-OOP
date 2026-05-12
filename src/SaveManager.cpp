#include "SaveManager.h"
#include <fstream>
#include <iostream>

using namespace std;

const char* SaveManager::SAVE_FILE = "save.txt";

SaveManager::SaveManager()
    : highestDiamonds(0), wavesSurvived(0), levelReached(0), levelsUnlocked(1), hasSave(false)
{
    load();
}

void SaveManager::load() {
    ifstream file(SAVE_FILE);
    if (!file.is_open()) { hasSave = false; return; }

    file >> highestDiamonds >> wavesSurvived >> levelReached >> levelsUnlocked;

    if (file.fail()) {
        highestDiamonds = 0;
        wavesSurvived   = 0;
        levelReached    = 0;
        levelsUnlocked  = 1;
        hasSave         = false;
    } else {
        hasSave = true;
    }
    file.close();
}

void SaveManager::save() {
    ofstream file(SAVE_FILE);
    if (!file.is_open()) { cerr << "SaveManager: failed to write save.txt\n"; return; }
    file << highestDiamonds << "\n"
         << wavesSurvived   << "\n"
         << levelReached    << "\n"
         << levelsUnlocked  << "\n";
    file.close();
    hasSave = true;
}

void SaveManager::update(int diamonds, int waves, int level, int unlocked) {
    bool changed = false;
    if (diamonds > highestDiamonds) { highestDiamonds = diamonds; changed = true; }
    if (waves    > wavesSurvived)   { wavesSurvived   = waves;    changed = true; }
    if (level    > levelReached)    { levelReached     = level;    changed = true; }
    if (unlocked > levelsUnlocked)  { levelsUnlocked   = unlocked; changed = true; }
    if (changed) save();
}