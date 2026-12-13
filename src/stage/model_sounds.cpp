#include "actor_events.h"
#include "linkage.h"

DATA_SECTION short modelSounds[7][4] = {
    {3, 4, 5, 5}, {57, 61, 62, 57}, {58, 60, 58, 60}, {59, 59, 59, 59},
    {63, 63, 63, 63}, {57, 58, 60, 60}, {3565, 3566, 3565, 3566}
};
DATA_SECTION short *soundGroups[7] = {
    modelSounds[0], modelSounds[1], modelSounds[2], modelSounds[3],
    modelSounds[4], modelSounds[5], modelSounds[6]
};

int selectModelSound(Actor *actor, int index)
{
    int sound;
    if (actor->lighting.modelId == 43 || actor->lighting.modelId == 54)
        sound = modelSounds[6][index];
    else
        sound = modelSounds[0][index];
    return sound;
}

int chooseModelSound(Actor *actor, int common, int alternate)
{
    return actor->lighting.modelId != 43 && actor->lighting.modelId != 54 ? common : alternate;
}
