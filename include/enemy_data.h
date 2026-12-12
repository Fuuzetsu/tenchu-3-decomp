#pragma once

#include "game_math.h"

enum EnemyCommandFlags { HasPosition = 1, EndOfScript = 2 };

struct EnemyCommand {
    unsigned short action, angle;
    short option, frames;
    unsigned flags;
    short x, z, unknown10, unknown12;
};

struct EnemyScript {
    int count;
    EnemyCommand commands[48];
};

struct EnemyScriptIndices {
    short count;
    signed char ids[2];
};

struct EnemyBankHeader {
    short placementCount, scriptCount;
};

// The file stores 64 bytes per actor. Binding replaces the original
// pointer at offset 52. The remaining words in the file are zero.
#pragma pack(push, 4)
struct EnemyPlacement {
    unsigned char type, id;
    short variant, mode, heading;
    unsigned flags;
    float radius;
    Vec4 position;
    unsigned difficultyMask;
    unsigned short items[4];
    short group;
    unsigned short waitForMission;
    short homeX, homeZ;
    EnemyCommand **scripts;
    unsigned char reserved[12 - sizeof(EnemyCommand **)];
};
#pragma pack(pop)

struct EnemyBank {
    void *buffer;
    EnemyBankHeader *header;
    EnemyScript *scripts;
    EnemyScriptIndices *bindings;
    EnemyPlacement *placements;
};

struct EnemyRead {
    int offset, bytes;
    short phase, step;
    signed char complete;
};

struct EnemyBlock {
    int offset, bytes;
};

extern EnemyBank enemyBank;
extern EnemyRead enemyRead;
extern EnemyBlock enemyBlocks[3][3][10], extraEnemyBlocks[3][3][2];
extern short enemyLayout;

int loadEnemyStageData(int stage);
void bindEnemyScripts();
void releaseEnemyStageData();
EnemyPlacement *stageEnemyPlacements();

int nearestScriptPoint(struct Actor *actor);
int clipActorPath(struct Actor *actor, const Vec4 *offset, Vec4 *hit, unsigned mask, unsigned flags);

extern EnemyPlacement stage17Enemies[15];
extern EnemyPlacement unassignedEnemies[8];
extern EnemyPlacement stage12Enemies[19];
extern EnemyPlacement stage13Enemies[6];
extern EnemyPlacement stage14Enemies[5];
extern EnemyPlacement stage15Enemies[5];
extern EnemyPlacement stage16Enemies[12];
extern EnemyPlacement stage20Enemies[9];
extern EnemyPlacement stage21Enemies[10];
extern EnemyPlacement stage22Enemies[9];
extern EnemyPlacement stage23Enemies[8];
extern EnemyPlacement stage24Enemies[11];
extern EnemyPlacement stage25Enemies[12];
extern EnemyPlacement stage26Enemies[4];
extern EnemyPlacement stage26AlternateEnemies[4];
extern EnemyPlacement stage28Enemies[5];
