#include "linkage.h"
#include "skill_effects.h"

DATA_SECTION short skillGlyphFrames[9] = {31, 39, 47, 55, 63, 71, 79, 87, 95};

void updateAfsPrayer(void *task)
{
    SkillPrayer *prayer = (SkillPrayer *)task;
    if ((stageSignals & EndStage) || !prayer->life || *prayer->action != prayer->initialAction) {
        destroyTask((Task *)task);
        return;
    }
    jointPosition(&prayer->first, prayer->model, 4);
    jointPosition(&prayer->second, prayer->model, 14);
    if (prayer->life) {
        --prayer->life;
        ++prayer->frame;
    }
}

#define CREATE createRfsGlyphs
#define UPDATE updateRfsGlyphs
#define LABEL "RFSpm"
#define JOINT 6
#define BRIGHTNESS 4
#include "skill_glyphs.inl"

#define CREATE createAfsGlyphs
#define UPDATE updateAfsGlyphs
#define LABEL "AFSpm"
#define JOINT 4
#define BRIGHTNESS 2
#include "skill_glyphs.inl"
