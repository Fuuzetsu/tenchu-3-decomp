#pragma once

#include "stage_collision.h"
#include "lighting.h"

extern unsigned char *stageObjectData;
extern unsigned short stageLayout;
extern unsigned char *stageEffectData;
extern struct LegacyModel stage30Scenery[3];
enum { Bell, PaperDoll, WindChime };

struct StagePropTask : Task {
    unsigned short phase;
    union { unsigned short delay, wideSwing; };
    union { float played, swing; };
    float secondaryAngle;
    int option;
    struct Door *door;
    ModelLighting model;
};

void releaseStageProp(void *task);
void drawStageProp(void *task);
void releaseObjectBuffers();
void releaseStageBlocks();

struct BreakableProp : CollisionBody {
    CollisionGroup *geometry;
    short durability, unknownA6;
    int cooldown;
    short unknownAC, unknownAE;
    ModelLighting model;
};

void createStageProps();
void createBreakable(CollisionGroup *geometry);
int handleStageProp(CollisionGroup *geometry);
void createStageDoor(CollisionGroup *geometry);
void registerDoor(CollisionGroup *geometry);
void initBreakable(void *task);
void updateBreakable(void *task);
void drawBreakable(void *task);
void releaseBreakable(void *task);

struct PropShard : CollisionBody {
    float spinX, spinY;
    Vec4 velocity, launch;
    float normalX, normalZ, wallX, wallZ;
    float floor;
    short unknownDC;
    unsigned short phase;
    int frames;
    unsigned flags;
    int slot;
    ModelLighting model;
};

struct ShardSlot {
    unsigned char flags, mode, prop, piece;
    PropShard *task;
};

struct PropShake : Task {
    ModelLighting *model;
    Vec4 angles, amplitude;
    short frames, phase;
};

struct PropDust : Task {
    Vec4 position, point, velocity;
    int unknown50;
    unsigned char alpha, unknown55[3];
    int frames, phase;
};

struct PropChips : Task {
    Vec4 positions[20];
    Vec4 triangle[20][3];
    Vec4 velocity[20], direction[20], spin[20];
    unsigned char alpha[20];
    int frames[20];
    int phase;
};

enum { ShardActive = 0x80, ShardStarting = 0x70 };
extern ShardSlot shardSlots[16];
extern unsigned **shardOffsets[31];

int freeShardSlot();
void updatePropShake(void *task);
void updatePropDust(void *task);
void drawPropDust(void *task);
void updatePropChips(void *task);
void drawPropChips(void *task);
void updateShard(void *task);
void drawShard(void *task);
void releaseShard(void *task);

extern int shardFiles0[8][10], shardFiles4[4][8], shardFiles29[3][10], shardFiles30[3][10];
void initShardSlots();
void updateBambooPiece(void *task);
