#include "frame_effects.h"
#include "hit_action.h"
#include "replay_effects.h"

void updateAttackerEffect(Actor *actor, CollisionBody *source)
{
    unsigned kind = source->damageFlags & 0xf0000;
    if (kind)
        return;
    int eligible = source->category >= 1 && source->category <= 4;
    eligible += source->category >= 100 && source->category < 10000;
    if (!eligible)
        return;
    Actor *attacker = (Actor *)source;
    if (!(attacker->stateFlags & 0x100))
        return;
    requestModelEffect(&attacker->lighting, modelHasCutSound(actor->lighting.modelId));
}

void playHitEffects(Actor *actor, CollisionBody *source, int joint)
{
    Vec4 point;
    int sound = -1;
    if (!(source->damageFlags & 0x800000)) {
        if (!(actor->changeFlags & 4) && actor->action == 23) {
            point.x = point.y = point.w = 0;
            point.z = 1;
            createCutEffect(actor, &actor->lighting, 10, &point, 1);
            if (modelHasCutSound(actor->lighting.modelId))
                sound = 1;
        } else {
            jointPosition(&point, &actor->lighting, joint);
            subtractVector(&point, &point, &source->segmentEnd);
            normalizeXYZ(&point);
            createCutEffect(actor, &actor->lighting, joint, &point, 0);
        }
    } else if (source->damageFlags & 0x200000) {
        jointPosition(&point, &actor->lighting, joint);
        createBlowEffect(&point, &((Actor *)source)->lighting);
    }
    if (source->damageFlags & 0x400000)
        startBurning(&actor->lighting);
    if (sound < 0) {
        switch (source->damageFlags & 0xf0000) {
        case 0x50000:
            sound = 37;
            break;
        case 0: case 0xa0000:
            sound = source->damageFlags & 8 ? chooseModelSound(actor, 4, 3566)
                                            : selectModelSound(actor, randomBelow(3));
            break;
        case 0x30000:
            sound = chooseModelSound(actor, 4, 3566);
            break;
        case 0x10000: case 0xc0000:
            sound = source->damageFlags & 1 ? 32 : 31;
            break;
        case 0x20000: case 0x60000:
            sound = 15;
            break;
        case 0x70000:
            sound = 17;
            break;
        case 0x80000:
            jointPosition(&point, &actor->lighting, joint);
            createGunHit(&point);
            sound = 3127;
            break;
        default:
            sound = -1;
        }
    }
    if (sound != -1)
        playActorSound(sound, actor);
}
