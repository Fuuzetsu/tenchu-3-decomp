#pragma once

#include "damage_contact.h"
#include "motion_trail.h"

struct GasTrap : CollisionBody {
    short phase, timer;
    signed char registered;
};

struct MagmaTrap : CollisionBody {
    Vec4 *paths, *bounds;
    float remaining;
    short phase, delay, count, path;
    signed char registered;
};

extern Vec4 gasVent, magmaPaths[6], magmaBounds[2];

GasTrap *createGasTrap(Vec4 *site);
void updateGasTrap(void *data);
MagmaTrap *createMagmaTrap(Vec4 *paths, short count, float radius, Vec4 *bounds);
void updateMagmaTrap(void *data);

struct TrapCannon : CollisionBody {
    Vec4 target;
    unsigned short phase;
    short delay;
    unsigned short code;
    signed char unknownB6, single, trigger;
    WorldItem *item;
};

extern Vec4 upperCannons[4], sideCannon[2], itemCannons[4], itemCannonTarget;
TrapCannon *createTrapCannon(Vec4 *origin, Vec4 *target, int code, signed char single, signed char trigger);
void fireTrapCannon(void *data);
void fireItemCannon(void *data);

enum TrapFlags {
    TrapLaunch = 1, TrapReset = 2, TrapRegistered = 8, TrapDetonated = 16,
    TrapShadow = 32, TrapTrail = 64, TrapVisible = 128
};

struct TrapBody : BlastContact {
    float verticalPhase, sidePhase, verticalAmplitude, sideAmplitude, sideStep;
    float floorY;
    MotionTrail *trail;
    short index, unknownDE;
};

struct TrapMaster : Task {
    ModelLighting models[12];
    MotionTrail trails[4];
    TrapBody traps[12];
    short zone, previousZone;
    short phase, phaseB, phaseC;
    short timer, timerB, timerC;
    short next, unknown2312, unknown2314, unknown2316;
};

struct TrapShadows : Task {
    TrapMaster *master;
    short unknown24;
};

extern Vec4 blastSites[4];

TrapMaster *startStageTraps();
void loadStageTraps(void *data);
void releaseStageTraps(void *data);
void redrawStageTraps(void *data);
void updateStageTraps(void *data);
int selectTrapZone();
void registerTrap(TrapBody *trap);
void unregisterTrap(TrapBody *trap);
void launchSpikeRow(TrapMaster *master);
void extendSpikeRow(TrapMaster *master);
void launchItemVolley(TrapMaster *master);
void placeBlastTraps(TrapMaster *master);
void extendShortRow(TrapMaster *master);
void extendFirstRow(TrapMaster *master);
void extendSecondRow(TrapMaster *master);
void extendThirdRow(TrapMaster *master);
void offsetTrapTip(TrapBody *trap);
void fireSpike(TrapBody *trap);
void extendSpike(TrapBody *trap);
void updateBlastTrap(TrapBody *trap);
void startSpikeWobble(TrapBody *trap);
void wobbleSpike(TrapBody *trap);
void drawTrapShadows(void *data);
