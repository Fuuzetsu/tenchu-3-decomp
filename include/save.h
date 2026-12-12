#pragma once

struct SavedItem {
    signed char id;
    unsigned char count;
};

struct SavedInventory {
    SavedItem items[32];
    int funds;
};

struct MissionRecord {
    signed char cleared, rank;
    short unknown02;
    int score, time;
    signed char flag0c, unknown0d;
    short unknown0e;
};

struct GameProgress {
    signed char flags[8];
    unsigned unlocks;
    SavedInventory inventory[3];
    MissionRecord missions[3][14];
    MissionRecord extra[6];
};

struct SaveData {
    int version;
    signed char difficulty, effectsVolume, musicVolume, voiceOption;
    signed char controls[4][16];
    signed char vibration[4], settings[4];
    unsigned short flags;
    signed char setting52;
    signed char settings53[5];
    GameProgress progress;
    unsigned unknown430;
};

extern SaveData gameSave;
extern GameProgress progress, retryProgress;

void resetSaveData();
void restoreProgress();
void restoreRetryInventory();
void grantAllItems();
