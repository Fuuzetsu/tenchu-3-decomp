#pragma once

#include "block_pool.h"
#include "items.h"
#include "result_art.h"
#include "results.h"
#include "task.h"

struct ResultTask : Task {
    Reward supplies[13], extras[13], bonuses[13], carried[6];
    unsigned *choice;
    unsigned char *archive;
    int player;
    int stealthPoints, innocentPoints, killPoints, stealthKillPoints;
    int score, time, textureCount, selection;
    short phase, masterItem, rank, step;
    short delay, firstLabel, lastLabel, firstNumber, lastNumber;
    unsigned char ready;
    signed char skip;
    int slots[19];
    SpritePacket labels[12];
};

struct ResultBackdrop : Task {
    ResultTask *screen;
    unsigned *choice;
    int intensity, brightness, offsetX, offsetY;
    float scroll;
    short phase;
    SpritePacket sprites[16];
};

struct MonzenTask : Task {
    ResultTask *screen;
    unsigned *choice;
    void *positions, *targets;
    unsigned char *motion, *scene, *equipment, *extra, *camera;
    int phase;
    unsigned char unknown48[0x1aa30 - 0x48];
};

extern TaskCallback resultBackgrounds[5];
void showMonzen(void *data);
void showResultScores(void *data);
void beginResultTextures();
int loadResultTexture(unsigned char *archive, ArchiveEntry *entry, int mode);
void uploadResultPage(void *page, int mode);

void showResultRewards(void *data);
void showStage28Verdict(void *data);
void selectResultTexture(int slot, int mode);

struct RewardDisplay : Task {
    ResultTask *screen;
    Reward *items;
    int phase, nextPhase;
    int scorePay, itemPay, pickedUp, timePay, total;
    short step, spriteCount, delay, itemIndex, label, carriedCount;
    SpritePacket sprites[32];
};

enum RewardLine { RewardHeader, RefillItems, NewItems, BonusItems, MasterItem };
struct RewardCue { short line, duration, x, y; };
extern RewardCue rewardCues[9];

void showRewardLine(void *data);
void showResultMoney(void *data);
