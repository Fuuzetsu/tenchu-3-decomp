#include "audio.h"
#include "frame_effects.h"
#include "linkage.h"
#include "model_motion.h"

DATA_SECTION FrameCut frameCuts[6] = {
    {0, 0, 0, 60, 31},
    {0, 0, 0, 60, 26},
    {0, -0.7853982f, 0, 60, 31},
    {0, 0.7853982f, 0, 60, 31},
    {0, 0, 0, 60, 31},
    {0, 0, 0, 60, 8}
};

void applyFrameEffect(Actor *actor, unsigned short effect, unsigned short value)
{
    switch (effect) {
    case 1: stepJointEffect(actor, value); break;
    case 2: dustyJointEffect(actor, value); break;
    case 3: rippleJointEffect(actor, value); break;
    case 4: splashActorEffect(actor, value); break;
    case 5: presetCut(actor, value); break;
    case 6: directedCut(actor, value); break;
    case 8: globalPresetCut(actor, value); break;
    case 9: globalDirectedCut(actor, value); break;
    case 7: requestModelEffect(&actor->lighting, value);
    }
}

void presetCut(Actor *actor, unsigned short preset)
{
    FrameCut *cut = &frameCuts[preset];
    cutRequest.model = &actor->lighting;
    cutRequest.actor = actor;
    cutRequest.joint = cut->joint;
    cutRequest.flags = 1;
    requestCut(&cutRequest);
    if (modelHasCutSound(actor->lighting.modelId))
        playActorSound(1, actor);
    if (preset != 5 && actor->shotTarget) {
        int player = actor->shotTarget->playerIndex != 0;
        queueHealthDisplay(player, actor, 0, actorEffect(actor) != 0);
    }
}

void directedCut(Actor *actor, unsigned short joint)
{
    Vec4 direction;
    if (actor->shotTarget) {
        jointPosition(&direction, &actor->lighting, joint);
        subtractVector(&direction, &direction, &actor->shotTarget->position);
        normalizeXYZ(&direction);
        createCutEffect(actor, &actor->lighting, joint, &direction, 0);
    }
    playActorSound((unsigned short)selectModelSound(actor, randomBelow(3)), actor);
}

void globalPresetCut(Actor *actor, unsigned short preset)
{
    FrameCut *cut = &frameCuts[preset];
    cutRequest.model = &actor->lighting;
    cutRequest.actor = actor;
    cutRequest.joint = cut->joint;
    cutRequest.flags = 8;
    requestCut(&cutRequest);
    if (modelHasCutSound(actor->lighting.modelId))
        playEffect(1, 0);
}

void globalDirectedCut(Actor *actor, unsigned short joint)
{
    Vec4 direction;
    if (actor->shotTarget) {
        jointPosition(&direction, &actor->lighting, joint);
        subtractVector(&direction, &direction, &actor->shotTarget->position);
        normalizeXYZ(&direction);
        createCutEffect(actor, &actor->lighting, joint, &direction, 8);
    }
    playEffect((unsigned short)selectModelSound(actor, randomBelow(3)), 0);
}

int modelHasCutSound(int modelId)
{
    switch (modelId) {
    case 43: case 44: case 54:
        return 0;
    default:
        return 1;
    }
}
