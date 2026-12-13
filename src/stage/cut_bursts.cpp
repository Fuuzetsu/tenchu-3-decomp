#include "cut_cues.h"
#include "enemy.h"
#include "ground_effects.h"
#include "replay_effects.h"
#include "settings.h"

// The same five effects are timed to two versions of the shot.
#define DEATH_SEQUENCE(first) \
    if (AT_FRAME(0, 11, first)) { \
        CUT_POINT(12375, -163, -6944); \
        createDeathEffect(&origin); \
    } \
    if (AT_FRAME(0, 11, first + 20)) { \
        CUT_POINT(12375, -163, -6954); \
        createDeathEffect(&origin); \
        CUT_POINT(12365, -163, -6944); \
        createDeathEffect(&origin); \
    } \
    if (AT_FRAME(0, 11, first + 40)) { \
        CUT_POINT(12375, -163, -6964); \
        createDeathEffect(&origin); \
        CUT_POINT(12375, -163, -6974); \
        createDeathEffect(&origin); \
    }

#define SIZED_BURST(delay, size) \
    effect = createCutExplosion(&origin, delay); \
    CUT_VECTOR(effect->extent, size, size, size, 0)

void updateStage0Cuts(void *task)
{
    CutEffects *cue = (CutEffects *)task;
    CutExplosion *effect;
    Vec4 origin;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    if (missionFlags & 1) {
        switch (stageLayout) {
        case 1:
            if (AT_FRAME(3, 0, 175)) {
                CUT_POINT(11960, -210, -5320);
                spawnChangeEffect(&origin, 120);
            }
            break;
        case 2:
            switch (gameLanguage) {
            case Japanese:
                DEATH_SEQUENCE(332);
                break;
            default:
                DEATH_SEQUENCE(490);
            }
            if (AT_FRAME(3, 12, 95)) {
                CUT_POINT(1439, -1541, -8721);
                SIZED_BURST(50, 60);
            }
            if (AT_FRAME(3, 13, 2)) {
                CUT_VECTOR(origin, 1, 0, 0, 0);
                createShimmer(&origin);
            }
            if (AT_FRAME(3, 14, 100)) {
                CUT_POINT(2965, -1665, -9080);
                SIZED_BURST(130, 2.5f);
            }
            if (AT_FRAME(3, 15, 210)) {
                CUT_POINT(1795, -1600, -9550);
                effect = createCutExplosion(&origin, 40);
            }
            if (AT_FRAME(3, 15, 255)) {
                CUT_POINT(1495, -1550, -9550);
                effect = createCutExplosion(&origin, 30);
            }
            if (AT_FRAME(3, 15, 320)) {
                CUT_POINT(1730, -1510, -9650);
                effect = createCutExplosion(&origin, 140);
            }
        }
    }
    SAVE_CUT(cue);
}

void updateStage5Cuts(void *task)
{
    CutEffects *cue = (CutEffects *)task;
    Vec4 origin;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    if (missionFlags & 1) {
        switch (stageLayout) {
        case 0:
            if (AT_FRAME(0, 4, 2) || AT_FRAME(1, 1, 2))
                createAppearGroup(cue->cut);
            if (AT_FRAME(2, 7, 67)) {
                CUT_POINT(2153.773f, -1804.01f, -4063.696f);
                createCutFlash(&origin, 220);
            }
        }
    }
    SAVE_CUT(cue);
}

void updateStage6Cuts(void *task)
{
    CutEffects *cue = (CutEffects *)task;
    Vec4 origin;
    if (stageSignals & EndStage) {
        lastLifeEffect = 0;
        destroyTask((Task *)task);
        return;
    }
    if (missionFlags & 1) {
        switch (stageLayout) {
        case 0:
            if (AT_FRAME(0, 2, 68)) {
                CUT_POINT(3626, -4700, -1310);
                createColoredDust(&origin, 0x303030);
            }
            if (AT_FRAME(2, 0, 2)) {
                int i;
                Actor *actor;
                for (i = 0; i < stageActors.count; ++i) {
                    actor = stageActors.actors[i];
                    if (actor && actor->lighting.modelId == 18) {
                        actor->lighting.renderFlags |= 0x400;
                        break;
                    }
                }
            }
            if (AT_FRAME(2, 4, 2) && !lastLifeEffect) {
                START_LIFE(-51.989f, -104, -65.425f);
            }
            if (AT_FRAME(2, 11, 650) && lastLifeEffect) {
                STOP_LIFE();
            }
            if (AT_FRAME(2, 14, 2))
                startCutSphere();
            if (AT_FRAME(2, 14, 3))
                createPulse();
        }
    }
    SAVE_CUT(cue);
}

void updateStage7Cuts(void *task)
{
    CutEffects *cue = (CutEffects *)task;
    short id = 0;
    CutExplosion *effect;
    Vec4 origin;
    if (stageSignals & EndStage) {
        lastLifeEffect = 0;
        destroyTask((Task *)task);
        return;
    }
    id = 2;
    if (missionFlags & 1) {
        switch (stageLayout) {
        case 0:
            if (AT_FRAME(1, id, 280)) {
                CUT_POINT(4050, -6400, -900);
                SIZED_BURST(240, 40);
            }
            if (AT_FRAME(1, id, 300)) {
                CUT_POINT(4100, -6450, -950);
                SIZED_BURST(200, 40);
            }
            if (AT_FRAME(1, id, 320)) {
                CUT_POINT(4000, -6500, -850);
                SIZED_BURST(160, 40);
            }
            if (AT_FRAME(1, id + 7, 2) && !lastLifeEffect) {
                START_LIFE(50, -88, 234);
                START_LIFE(-64, -88, 302);
                START_LIFE(24, -88, 78);
                START_LIFE(-247, -88, 250);
                START_LIFE(-88, -88, 154);
                START_LIFE(-286, -88, -123);
            }
            if (AT_FRAME(1, id + 7, 100) && lastLifeEffect) {
                STOP_LIFE();
            }
        }
    }
    SAVE_CUT(cue);
}

void updateStage8Cuts(void *task)
{
    CutEffects *cue = (CutEffects *)task;
    Vec4 origin;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    if (missionFlags & 1) {
        switch (stageLayout) {
        case 0:
            if (AT_FRAME(1, 4, 100)) {
                CUT_POINT(5285, -2900, -13700);
                scatterFireBursts(&origin);
            }
            break;
        case 1:
            if (AT_FRAME(1, 15, 10)) {
                CUT_POINT(5400, -2800, -14000);
                createCutFlash(&origin, 70);
            }
            if (AT_FRAME(1, 15, 100)) {
                CUT_POINT(5380, -2860, -13700);
                createCutExplosion(&origin, 100);
            }
            if (AT_FRAME(1, 15, 110)) {
                CUT_POINT(5590, -2860, -13700);
                createCutExplosion(&origin, 100);
            }
            if (AT_FRAME(1, 16, 2)) {
                CUT_POINT(5400, -2820, -13655);
                createCutExplosion(&origin, 140);
            }
        }
    }
    SAVE_CUT(cue);
}
