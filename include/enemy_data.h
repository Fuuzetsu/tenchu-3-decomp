#pragma once

#include "game_math.h"

enum EnemyCommandFlags { HasPosition = 1, EndOfScript = 2 };

struct EnemyCommand {
    unsigned short action;
    short angle, option, frames;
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
    short group, unknown2e;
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
int clipActorPath(struct Actor *actor, const Vec4 *offset, Vec4 *hit);
