#include "frame_effects.h"
#include "ground_effects.h"
#include "model_motion.h"
#include "stage_ripple.h"

#define STAGE_DUST
void stepJointEffect(Actor *actor, unsigned short joint)
#include "frame_step.inl"

void dustyJointEffect(Actor *actor, unsigned short joint)
#include "frame_step.inl"

void rippleJointEffect(Actor *actor, unsigned short joint)
{
    Vec4 position;
    if (actor->lighting.cameraDistanceSquared < 1300.0f * 1300.0f) {
        if (!actor->viewType) {
            jointPosition(&position, &actor->lighting, joint);
            createStageRipple(&position);
        }
    }
}

void splashActorEffect(Actor *actor, unsigned short spread)
{
    Vec4 position;
    if (actor->lighting.cameraDistanceSquared < 1300.0f * 1300.0f) {
        createWaterSpray(&actor->stagePosition, spread);
        createStageRipple(&actor->stagePosition);
        createSnowSpray(actor, &actor->stagePosition, spread);
        createGroundDust(&actor->stagePosition);
        switch (actor->lighting.modelId) {
        case 18: case 27:
            jointPosition(&position, &actor->lighting, 29);
            createColoredDust(&position, 0x303030);
            jointPosition(&position, &actor->lighting, 24);
            createColoredDust(&position, 0x303030);
        }
    }
}
