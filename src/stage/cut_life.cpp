#include "cut_cues.h"
#include "blood_effects.h"
#include "enemy.h"
#include "linkage.h"

DATA_SECTION Task *lastLifeEffect = 0;

#define CHANGE_AT(y0) \
    CUT_POINT(22580, y0, -10861); \
    spawnChangeEffect(&origin, 120)

void updateStage1Cuts(void *task)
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
            if (AT_FRAME(2, 0, 15)) {
                CHANGE_AT(-658);
            }
            if (AT_FRAME(2, 0, 55)) {
                CHANGE_AT(-678);
            }
            if (AT_FRAME(2, 0, 95)) {
                CHANGE_AT(-698);
            }
            if (AT_FRAME(2, 1, 2)) {
                CHANGE_AT(-618);
            }
            if (AT_FRAME(2, 1, 25)) {
                CHANGE_AT(-658);
            }
            if (AT_FRAME(2, 2, 320)) {
                CUT_POINT(22546, -676, -10864);
                createHyaBlood(&origin);
            }
            if (AT_FRAME(2, 3, 2)) {
                CUT_POINT(22540, -615, -10861);
                createHyaDrops(&origin);
                CUT_POINT(22581, -615, -10799);
                createHyaDrops(&origin);
            }
            if (AT_FRAME(2, 4, 2) && !lastLifeEffect) {
                START_LIFE(5.5f, -109, 16);
                START_LIFE(6, -109, -140);
            }
            if (AT_FRAME(2, 4, 300) && lastLifeEffect) {
                STOP_LIFE();
            }
        }
    }
    SAVE_CUT(cue);
}

#define CUT_MARK(x0, y0, z0) \
    CUT_POINT(x0, y0, z0); \
    CUT_VECTOR(normal, 0, -1, 0, 0); \
    addBloodMark(&origin, &normal, 0, 3)

void updateStage3Cuts(void *task)
{
    CutEffects *cue = (CutEffects *)task;
    Vec4 normal, origin;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    if (missionFlags & 1) {
        switch (stageLayout) {
        case 0:
            break;
        case 1:
            if (AT_FRAME(2, 1, 150)) {
                CUT_MARK(16501, -491, -3452);
            }
            if (AT_FRAME(2, 1, 155)) {
                CUT_MARK(16531, -491, -3432);
            }
            if (AT_FRAME(2, 1, 160)) {
                CUT_MARK(16561, -491, -3472);
            }
            if (AT_FRAME(2, 5, 55)) {
                CUT_VECTOR(origin, 26, -271, 0, 0);
                lastLifeEffect = createLifeEffect(&origin);
            }
            if (AT_FRAME(2, 6, 70)) {
                LIFE_POINT(-78, -262, -115);
            }
            if (AT_FRAME(2, 6, 145)) {
                LIFE_POINT(-78, -273, -70);
            }
            if (AT_FRAME(2, 6, 220)) {
                LIFE_POINT(-78, -285, -23);
            }
            if (AT_FRAME(2, 6, 295)) {
                LIFE_POINT(-78, -285, 23);
            }
            if (AT_FRAME(2, 6, 370)) {
                LIFE_POINT(-78, -273, 70);
            }
            if (AT_FRAME(2, 6, 445)) {
                LIFE_POINT(-78, -262, 115);
            }
            break;
        default:
            if (AT_FRAME(1, 1, 2)) {
                CUT_MARK(15450, -492, -2845);
                CUT_MARK(15550, -492, -2815);
            }
        }
    }
    SAVE_CUT(cue);
}

void updateStage30Cuts(void *task)
{
    CutEffects *cue = (CutEffects *)task;
    Vec4 origin;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    if (missionFlags & 1) {
        switch (stageLayout) {
        case 1:
            if (AT_FRAME(1, 10, 2) && !lastLifeEffect) {
                START_LIFE(-162.52144f, -146.69832f, 222.37086f);
                START_LIFE(-161.90158f, -146.82234f, 107.140274f);
                START_LIFE(-161.64653f, -146.82234f, -7.274896f);
                START_LIFE(-162.22435f, -146.81306f, -122.00585f);
                START_LIFE(-162.48314f, -146.8326f, -237.5674f);
            }
        }
    }
    SAVE_CUT(cue);
}
