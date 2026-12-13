#include "cut_effects.h"
#include "game_state.h"
#include "mission_event.h"
#include "stage.h"
#include "stage_props.h"

#define SAVE_CUT(effect) \
    effect->event = stageEventIndex; \
    effect->cut = eventCut; \
    effect->frame = eventFrame

#define START_CUTS(stage, callback, label) \
    void startStage##stage##Cuts() \
    { \
        CutEffects *effect = (CutEffects *)createTask(callback, 0, sizeof(CutEffects), label); \
        if (effect) { \
            SAVE_CUT(effect); \
        } \
    }

START_CUTS(0, updateStage0Cuts, "Cut0E")
START_CUTS(1, updateStage1Cuts, "Cut1E")
START_CUTS(2, trackCutTime, "Cut2E")
START_CUTS(3, updateStage3Cuts, "Cut3E")
START_CUTS(4, updateStage4Cuts, "Cut4E")
START_CUTS(5, updateStage5Cuts, "Cut5E")
START_CUTS(6, updateStage6Cuts, "Cut6E")
START_CUTS(7, updateStage7Cuts, "Cut7E")
START_CUTS(8, updateStage8Cuts, "Cut8E")
START_CUTS(9, updateStage9Cuts, "Cut9E")
START_CUTS(26, updateStage26Cuts, "Cut26")
START_CUTS(16, updateStage16Cuts, "Cut16")
START_CUTS(29, trackCutTime, "Cut29")
START_CUTS(30, updateStage30Cuts, "Cut30")
#undef START_CUTS

// Stages 2 and 29 share the variant with no frame actions.
void trackCutTime(void *task)
{
    CutEffects *effect = (CutEffects *)task;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    if (missionFlags & 1) {
        int layout = stageLayout;
        (void)layout;
    }
    SAVE_CUT(effect);
}
#undef SAVE_CUT
