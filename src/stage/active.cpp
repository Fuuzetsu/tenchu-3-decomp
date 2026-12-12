#include "stage.h"
#include "linkage.h"
#include "screen.h"

extern unsigned missionFlags;

DATA_SECTION int stageActive = 0;
DATA_SECTION int (*alternateLighting)(Actor *) = 0;

void setStageActive(int active)
{
    stageActive = active;
}

int stageIsActive()
{
    return stageActive;
}

int useAlternateLighting(Actor *actor)
{
    if (!stageActive)
        return 0;
    if (alternateLighting)
        return alternateLighting(actor);
    return 0;
}

void updateActorLights(Actor *actor)
{
    ModelLighting *lighting = &actor->lighting;
    if (gameFlags & 0x04000000)
        return;
    if (missionFlags & 1)
        return;
    int alternate = useAlternateLighting(actor);
    selectStageLights(&actor->lighting, currentStage, alternate);
}
