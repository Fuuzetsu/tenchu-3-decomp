#pragma once

#include "block_pool.h"
#include "items.h"
#include "model_frame.h"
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
    union {
        struct {
            int slots[19];
            SpritePacket labels[12];
        };
        // The old page-selection calls also index this area by Xbox
        // texture ID (up to 179), well beyond the 19 archive slots.
        int textureWords[19 + 12 * 16];
    };
};

struct ResultBackdrop : Task {
    ResultTask *screen;
    unsigned *choice;
    int intensity;
    union { int portraitIntensity, opacity; };
    int backgroundX, portraitX;
    union { float speed, scroll; };
    short phase;
    union { short delay, zoom; };
    SpritePacket sprites[16];
};

struct MonzenTask : Task {
    ResultTask *screen;
    unsigned *choice;
    Vec4 *eyes, *targets;
    unsigned char *motion, *scene, *doors, *textures, *camera;
    int phase;
    int frames, unknown4c;
    ModelLighting actor, leftDoor, rightDoor;
    StageDrawNode stage;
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

void showTesshuBackdrop(void *data);
void showStageBackdrop(void *data);
void showMasterBackdrop(void *data);
void prepareResultQuad(TexturedPacket *packet, int vertices);
