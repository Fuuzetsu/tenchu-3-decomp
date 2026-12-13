#include "actor_events.h"
#include "bleed.h"
#include "blood_effects.h"
#include "cut_circle.h"
#include "cut_commands.h"
#include "cut_lights.h"
#include "linkage.h"
#include "stage_ripple.h"
#include "wind.h"

DATA_SECTION Enchantment *cutEnchantment = 0;

void triggerMothCut(Actor *actor, Vec4 *value, unsigned short joint, int type)
{
    switch (type) {
    case 0:
        createCutEffect(actor, &actor->lighting, joint, value, 1);
        break;
    case 1:
        createMothFlash(&actor->lighting, joint);
    }
}

void triggerJointCut(Actor *actor, Vec4 *value, unsigned short joint, int type)
{
    switch (type) {
    case 0:
        createCutEffect(actor, &actor->lighting, joint, value, 1);
    }
}

void triggerWindCut(Actor *actor, Vec4 *value, unsigned short joint, int type)
{
    switch (type) {
    case 0:
        createLifeEffect(value);
        break;
    case 1:
        startWind(value->x, value->y, truncateFloat(value->z));
        break;
    case 2:
        createCutEffect(actor, &actor->lighting, joint, value, 1);
    }
}

void triggerPortalCut(Actor *actor, Vec4 *value, unsigned short joint, int type)
{
    switch (type) {
    case 0:
        createForwardCut(actor, &actor->lighting, joint, 1);
        break;
    case 1:
        sprayJointWater(&actor->lighting, joint, 0);
        break;
    case 2:
        sprayJointWater(&actor->lighting, joint, 1);
        break;
    case 3:
        sprayJointWater(&actor->lighting, joint, 2);
        break;
    case 4:
        createJoint11Bleed(&actor->lighting, 5);
        break;
    case 5:
        createJoint11Bleed(&actor->lighting, 7);
        break;
    case 6:
        createJoint11Bleed(&actor->lighting, 4);
        break;
    case 7:
        createRBall(&actor->lighting, joint, 1);
        break;
    case 8:
        createRBall(&actor->lighting, joint, 0);
        break;
    case 9:
        hideStagePortal();
    }
}

void triggerEnchantmentCut(Actor *actor, Vec4 *value, unsigned short joint, int type)
{
    switch (type) {
    case 0:
        createHeadFlame(&actor->lighting, joint);
        break;
    case 1:
        cutEnchantment = createEnchantment(&actor->lighting, joint);
        break;
    case 2:
        changeEnchantment(cutEnchantment, 2);
        break;
    case 3:
        endEnchantment(&actor->lighting, joint);
    }
}

void triggerCurseCut(Actor *actor, Vec4 *value, unsigned short joint, int type)
{
    switch (type) {
    case 0:
        createDarkAura(&actor->lighting, (short)truncateFloat(value->x));
        break;
    case 1:
        createCurse(actor->attachment);
    }
}

void triggerRBallCut(Actor *actor, Vec4 *value, unsigned short joint, int type)
{
    switch (type) {
    case 0:
        createRBall(&actor->lighting, joint, 1);
        break;
    case 1:
        createRBall(&actor->lighting, joint, 0);
    }
}

DATA_SECTION CutCommand stageCutCommands[28] = {
    triggerMothCut, 0, triggerJointCut, triggerWindCut,
    triggerPortalCut, triggerCutEffect, triggerEnchantmentCut, triggerJointCut,
    triggerCurseCut, triggerCutLight, 0, 0,
    0, 0, 0, 0,
    0, triggerRBallCut, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0
};

void sprayJointWater(ModelLighting *model, short joint, short kind)
{
    Vec4 position;
    jointPosition(&position, model, joint);
    switch (kind) {
    case 0:
        createFineSpray(&position);
        break;
    case 1:
        createWaterSpray(&position, 0);
        break;
    case 2:
        createWaterSpray(&position, 1);
    }
    createStageRipple(&position);
}

void hideStagePortal()
{
    if (stagePortal)
        stagePortal->visible = 0;
}
