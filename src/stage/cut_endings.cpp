#include "cut_cues.h"
#include "replay_effects.h"
#include "save.h"

#define ENDING_WIND() \
    CUT_VECTOR(origin, 0, 0, -50, 0); \
    createCutWind(&origin, cue->cut)

// Both versions of the first ending trace the same arc. One has
// an extra cut before the effects and a different final position.
#define ENDING_ARC(shot) \
    if (AT_FRAME(4, shot - 1, 400)) { \
        LIFE_POINT(1607.2f, -3081.6f, -12196); \
    } \
    if (AT_FRAME(4, shot, 20)) { \
        LIFE_POINT(1543.6f, -3081.6f, -12113.1f); \
    } \
    if (AT_FRAME(4, shot, 35)) { \
        LIFE_POINT(1460.8f, -3081.6f, -12049.5f); \
    } \
    if (AT_FRAME(4, shot, 50)) { \
        LIFE_POINT(1364.3f, -3081.6f, -12009.6f); \
    } \
    if (AT_FRAME(4, shot, 65)) { \
        LIFE_POINT(1260.8f, -3081.6f, -11996); \
    } \
    if (AT_FRAME(4, shot, 80)) { \
        LIFE_POINT(1157.3f, -3081.6f, -12009.6f); \
    } \
    if (AT_FRAME(4, shot, 95)) { \
        LIFE_POINT(1060.8f, -3081.6f, -12049.5f); \
    }

void updateStage9Cuts(void *task)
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
            if (AT_FRAME(1, 5, 2) || AT_FRAME(1, 8, 2)) {
                ENDING_WIND();
            }
            if (AT_FRAME(1, 3, 202) || AT_FRAME(1, 4, 2) ||
                AT_FRAME(1, 6, 2) || AT_FRAME(1, 7, 2)) {
                createCutEnergy(cue->cut);
                ENDING_WIND();
            }
            if (AT_FRAME(2, 2, 15)) {
                CUT_POINT(1483, -1147, -1532);
                endEnchant(&origin);
            }
            if (AT_FRAME(2, 9, 5))
                createCutShot();
            if (AT_FRAME(2, 10, 46)) {
                CUT_POINT(1500, -1000, -1800);
                createCutWave(&origin);
            }
            if (AT_FRAME(2, 10, 75)) {
                CUT_POINT(1500, -1000, -1850);
                createCutWave(&origin);
            }
            if (AT_FRAME(2, 10, 105)) {
                CUT_POINT(1500, -1000, -1800);
                createCutWave(&origin);
            }
            if (AT_FRAME(2, 10, 135)) {
                CUT_POINT(1500, -1000, -1800);
                createCutWave(&origin);
            }
            if (AT_FRAME(2, 13, 20)) {
                CUT_POINT(1465.3f, -1103.5f, -2006.7f);
                createEyeFlare(&origin);
            }
            if (AT_FRAME(4, 0, 2))
                createCutDust();
            if (progress.flags[0]) {
                if (AT_FRAME(4, 12, 2))
                    createEnding00aLensFlare();
                ENDING_ARC(15);
                if (AT_FRAME(4, 18, 30)) {
                    CUT_POINT(1357, -3128, -12590);
                    lastLifeEffect = createMysticEffect(&origin, 0);
                }
            } else {
                if (AT_FRAME(3, 6, 10)) {
                    CUT_POINT(1460, -1000, -1680);
                    createCutSpark(&origin);
                }
                if (AT_FRAME(4, 11, 2))
                    createEnding00bLensFlare();
                ENDING_ARC(14);
                if (AT_FRAME(4, 17, 30)) {
                    CUT_POINT(1355, -3139, -12575);
                    lastLifeEffect = createMysticEffect(&origin, 0);
                }
            }
            break;
        case 1:
            if (AT_FRAME(1, 5, 330))
                createWindCocoon();
            if (AT_FRAME(1, 6, 2)) {
                ENDING_WIND();
            }
            if (AT_FRAME(1, 7, 2)) {
                ENDING_WIND();
            }
            if (AT_FRAME(1, 8, 2)) {
                ENDING_WIND();
            }
            if (progress.flags[2]) {
                if (AT_FRAME(2, 1, 600))
                    createDischarge();
                if (AT_FRAME(3, 0, 2))
                    createEnding01aLensFlare();
            } else {
                if (AT_FRAME(1, 2, 110)) {
                    CUT_POINT(1500, -1150, -700);
                    createCutFlash(&origin, 0);
                }
                if (AT_FRAME(2, 0, 2))
                    createEnding01bLensFlare();
                if (AT_FRAME(2, 3, 2))
                    createRubbleGroup();
            }
        }
    }
    SAVE_CUT(cue);
}
