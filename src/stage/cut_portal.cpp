#include "cut_cues.h"
#include "stage_ripple.h"

void updateStage4Cuts(void *task)
{
    CutEffects *cue = (CutEffects *)task;
    Vec4 origin, endpoint;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    if (missionFlags & 1) {
        switch (stageLayout) {
        case 0:
            // The opening assumes the portal already exists.
            if (AT_FRAME(0, 0, 2))
                stagePortal->visible = 0;
            if (AT_FRAME(0, 1, 280))
                stagePortal->visible = 1;
            if (AT_FRAME(0, 1, 280)) {
                CUT_POINT(11363.3f, -4087.7f, -6787.8f);
                CUT_VECTOR(endpoint, 11880, -3745, -6790, 1);
                createPortalTrail(&origin, &endpoint, cue->cut);
            }
            if (AT_FRAME(1, 10, 420) && stagePortal)
                changePortalColor(0);
            if (AT_FRAME(1, 12, 260) && stagePortal)
                changePortalColor(1);
            if (AT_FRAME(1, 13, 31)) {
                CUT_POINT(11643, -3568, -6858);
                createFineSpray(&origin);
            }
            if (AT_FRAME(1, 13, 97)) {
                CUT_POINT(11649, -3568, -6895);
                createFineSpray(&origin);
            }
            if (AT_FRAME(1, 15, 119) && stagePortal)
                stagePortal->visible = 0;
            if (AT_FRAME(1, 17, 2) && stagePortal)
                stagePortal->visible = 1;
            if (AT_FRAME(1, 23, 2) && stagePortal)
                changePortalColor(2);
            if (AT_FRAME(1, 27, 2) && stagePortal)
                releasePortalEffect();
            if (AT_FRAME(1, 38, 160)) {
                CUT_POINT(11699, -3563.1f, -6780.2f);
                createIzuThunder(&origin);
            }
            if (AT_FRAME(1, 39, 2)) {
                CUT_POINT(11699, -3563.1f, -6780.2f);
                createIzuThunder(&origin);
            }
            if (AT_FRAME(1, 41, 70)) {
                CUT_VECTOR(origin, -50, 0, 0, 0);
                createCutWind(&origin, cue->cut);
            }
            if (AT_FRAME(1, 42, 2)) {
                CUT_POINT(11950, -3568, -6640);
                createRingDust(&origin, 350, 0);
                createRingDust(&origin, 220, 0);
                createRingDust(&origin, 200, 0);
                createRingDust(&origin, 150, 0);
                createRingDust(&origin, 100, 1);
                createRingDust(&origin, 50, 1);
            }
        }
    } else if (stagePortal) {
        if (cue->event == 1)
            stagePortal->visible = 1;
        else
            stagePortal->visible = 0;
    }
    SAVE_CUT(cue);
}

void updateStage26Cuts(void *task)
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
            if (!stage26Waterfall) {
                createStage26Waterfall();
                createWaterfallSpray();
                attachWaterfallSpray(&playerActors[0]->lighting);
            }
            if (AT_FRAME(0, 0, 2)) {
                CUT_POINT(600, -2000, -1200);
                createPortal(&origin, 0);
            }
            if (AT_FRAME(1, 0, 2))
                createStage26RiverFlash();
            if (AT_FRAME(1, 2, 2))
                startStage26Spray(&playerActors[0]->lighting, cue->cut);
            if (AT_FRAME(1, 4, 2))
                startStage26Fall(&playerActors[0]->lighting, cue->cut);
            if (AT_FRAME(1, 9, 2))
                createStage26FallWater();
            if (AT_FRAME(1, 9, 25)) {
                CUT_POINT(7501.6f, 14083.3f, -5170);
                createWaterPillar(&origin);
            }
            break;
        case 1:
            if (!stage26Waterfall) {
                createStage26Waterfall();
                attachWaterfallSpray(&playerActors[0]->lighting);
            }
        }
    }
    SAVE_CUT(cue);
}

// All three calls share the executable's folded return-zero routine.
int stage16CutAction() { return 0; }

void updateStage16Cuts(void *task)
{
    CutEffects *cue = (CutEffects *)task;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    if (missionFlags & 1) {
        if (AT_FRAME(0, 0, 10)) {
            stage16CutAction();
            stage16CutAction();
        }
        if (AT_FRAME(0, 0, 30))
            stage16CutAction();
    }
    SAVE_CUT(cue);
}
