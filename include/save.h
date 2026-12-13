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
    signed char cleared, rank[3];
    int score, time;
    signed char skillEarned, unknown0d;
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
    signed char manualCamera[4];
    GameProgress progress;
    unsigned unknown430;
};

// On the last frame of the controller menu a port of -2 reads icons
// from 24 bytes before the save file. Keep this zero-filled prefix in
// memory only. Disc I/O transfers the SaveData member.
struct SaveBuffer {
    unsigned char reserved[24];
    SaveData data;
};

extern SaveBuffer gameSave;
extern GameProgress progress, retryProgress;

void resetSaveData();
void restoreProgress();
void restoreRetryInventory();
void grantAllItems();
