#include "enemy.h"
#include "screen.h"
#include "stage_resources.h"

Task *createRain(int amount, ModelLighting *model);
void createBreath(ModelLighting *model, float *health);
void createBubbles(ModelLighting *model, float *health);
void createOniEffects(ModelLighting *model, float *health);
void createOniAura(ModelLighting *model);
void createEyeEffect(ModelLighting *model, float *health);
void createArmEffect(ModelLighting *model, float *health);
void createAttachmentDust(ActorAttachment *attachment, unsigned *flags, float scale);
void createAura(ModelLighting *model, float *health, unsigned color);
void createAuraBreath(ModelLighting *model, float *health, unsigned color);
void createSecondAura(ModelLighting *model, float *health);
void createHeadEffect(ModelLighting *model, float *health);
void createSkullAura(ModelLighting *model, float *health);
void createFly(ModelLighting *model);

void createPurpleAura(ModelLighting *model, float *health)
{
    createAura(model, health, 0x301e2d);
    createAuraBreath(model, health, 0x301e2d);
}

void createGreenAura(ModelLighting *model, float *health)
{
    createAura(model, health, 0x30500a);
    createAuraBreath(model, health, 0x30500a);
}

void createBlueAura(ModelLighting *model, float *health)
{
    createAura(model, health, 0x28283c);
    createAuraBreath(model, health, 0x28283c);
}

void startSkullAura(ModelLighting *model, float *health)
{
    createSkullAura(model, health);
}

void startEnemyEffects(Actor *actor)
{
    int i, additional;
    switch (currentStage) {
    case 0: case 16:
        actor->enemyEffects[1] = createRain(8, &actor->lighting);
        break;
    case 1:
        switch (actor->lighting.modelId) {
        case 12: case 44:
            break;
        default:
            createBreath(&actor->lighting, &actor->health);
        }
    }
    createBubbles(&actor->lighting, &actor->health);
    switch (actor->lighting.modelId) {
    case 14:
        if (!(gameFlags & SplitScreen))
            createPurpleAura(&actor->lighting, &actor->health);
        break;
    case 13:
        if (!(gameFlags & SplitScreen))
            createGreenAura(&actor->lighting, &actor->health);
        break;
    case 17:
        createOniEffects(&actor->lighting, &actor->health);
    case 16:
        createOniAura(&actor->lighting);
        break;
    case 18:
        createAttachmentDust(actor->attachment, &actor->flags, 1.0f);
        createEyeEffect(&actor->lighting, &actor->health);
        if (!stageLayout)
            createBlueAura(&actor->lighting, &actor->health);
        break;
    case 20:
        if (actor->type->character == 41)
            actor->lighting.renderFlags |= 0x1000;
        break;
    case 27:
        createAttachmentDust(actor->attachment, &actor->flags, 1.0f);
        createSecondAura(&actor->lighting, &actor->health);
        break;
    case 31:
        createEyeEffect(&actor->lighting, &actor->health);
        createArmEffect(&actor->lighting, &actor->health);
        break;
    case 44:
        startSkullAura(&actor->lighting, &actor->health);
        break;
    case 41: case 55: case 56: case 57:
        createHeadEffect(&actor->lighting, &actor->health);
        break;
    case 40:
        additional = randomInt() & 3;
        i = 0;
        do {
            createFly(&actor->lighting);
        } while (++i < additional + 1);
        break;
    case 49:
        actor->lighting.renderFlags |= 0x1000;
    case 42: case 47: case 48: case 50: case 53:
        createEyeEffect(&actor->lighting, &actor->health);
        break;
    case 62:
        actor->lighting.renderFlags |= 0x1000;
    }
}
