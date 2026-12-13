#include "damage_contact.h"
#include "mission_event.h"
#include "special_damage.h"

Task *startBreathHitEffect(ModelLighting *model, short duration)
{
    SpecialDamage *effect = (SpecialDamage *)createSpecialDamage(model, 1, duration);
    effect->color = 0x4e3214;
    effect->alpha = 4;
    return effect;
}

struct CutLightning : Task {
    short cut;
    SpecialDamage *effect;
};

void updateCutLightning(void *data)
{
    CutLightning *cut = (CutLightning *)data;
    if ((stageSignals & EndStage) || cut->cut != eventCut) {
        cut->effect->time = 0;
        destroyTask((Task *)data);
    }
}

Task *startCutLightning(ModelLighting *model)
{
    CutLightning *cut = (CutLightning *)createTask(updateCutLightning, 23000, sizeof(CutLightning), "intoC");
    if (cut) {
        cut->group = 17;
        cut->cut = eventCut;
        cut->effect = (SpecialDamage *)createSpecialDamage(model, 5, 100);
    }
    return cut;
}

Task *startCutSparks(ModelLighting *model)
{
    CutLightning *cut = (CutLightning *)createTask(updateCutLightning, 23000, sizeof(CutLightning), "cSpDm");
    if (cut) {
        cut->group = 17;
        cut->cut = eventCut;
        cut->effect = (SpecialDamage *)createSpecialDamage(model, 3, 100);
        cut->effect->color = 0x4b5a9b;
    }
    return cut;
}
