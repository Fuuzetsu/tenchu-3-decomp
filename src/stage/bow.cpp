#include "equipment.h"
#include "attachment.h"
#include "body_list.h"
#include "camera_control.h"
#include "item_use.h"
#include "projection.h"
#include "screen.h"
#include "weapon_effects.h"

struct BowChange : Task {
    Actor *actor;
};

void useLowBow(Actor *actor)
{
    WeaponEffect *bolt;
    ItemMotion *action = &actor->itemMotion;
    float range;
    Vec4 head, delta;
#define FIRE_ARROW
#define EQUIPPED_BOW
#include "low_shot.inl"
#undef EQUIPPED_BOW
#undef FIRE_ARROW
}

// Keep the bow in hand until the actor leaves action 84. Read the
// equipped item at that point, even if it changed during the shot.
void restoreBowEquipment(void *data)
{
    BowChange *change = (BowChange *)data;
    int model;
    if (stageSignals & 1) {
        destroyTask((Task *)data);
        return;
    }
    if (change->actor->action != 84) {
        switch (change->actor->bag.equipped) {
        default: model = change->actor->type->attachmentId; break;
        case 10032: model = 17; break;
        case 10034: model = change->actor->type->attachmentId; break;
        case 10035: model = 4; break;
        case 10036: model = 5; break;
        case 10037: model = 20; break;
        case 10038: model = 6; break;
        case 10039: model = 7; break;
        case 10040: model = 3; break;
        case 10047: model = 21;
        }
        change->actor->attachment = replaceAttachment(model, 5, change->actor->attachment);
        change->actor->lighting.renderFlags |= 0x40000000;
        destroyTask((Task *)data);
    }
}

void cancelWeaponEffect(void *data)
{
    WeaponEffect *effect = (WeaponEffect *)data;
    if (effect->flags & 1) {
        unregisterActor(effect);
        effect->flags &= ~1;
    }
    effect->active = 0;
}

void useBow(Actor *actor)
{
    struct {
        WeaponEffect *arrow;
        float range;
        BowChange *change;
        ItemMotion *motion;
    } s;
    s.motion = &actor->itemMotion;
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 16;
        resetAimView(actor);
        actor->flags |= 32;
        actor->lighting.motionFlags |= 1;
        s.change = (BowChange *)createTask(restoreBowEquipment, 0x238d, sizeof(BowChange), "WepChg");
        if (s.change) {
            s.change->actor = actor;
            actor->attachment = replaceAttachment(18, 4, actor->attachment);
        }
        playActorAnimation(actor, 132, actor->itemMotion.blendFrames);
        ++actor->phase;
        return;
    case 1:
        s.motion->arrow = allocateWeaponEffect(23, 7, &actor->lighting, actor);
        s.motion->aimTime = 0;
        ++actor->phase;
        actor->phaseFrame = 0;
        return;
    case 2:
        if (s.motion->aimTime++ > (gameFlags & Timing50Hz ? 50 : 60) / 12) {
            actor->cameraMode = 40;
            actor->phase = 3;
            break;
        }
        if (!(actor->buttons & ButtonY))
            actor->phase = 3;
    case 3:
        if (actor->flags & AnimationEnded)
            actor->phase = 4;
        break;
    case 4:
        if (!(actor->buttons & ButtonY) || actor->cameraMode != 40) {
            playActorSound(3003, actor);
            playActorAnimation(actor, 133, 0);
            if (actor->cameraMode == 40)
                lockPlayerView(actor->playerIndex);
            actor->flags |= 0x100;
            actor->viewHeading = actor->lighting.rotation.y;
            if (actor->playerIndex < 2 && cameraState(actor->playerIndex) == 2) {
                actor->turnGoal = headingTo((*actor->cameraSlot)->target.x, (*actor->cameraSlot)->target.z,
                                            (*actor->cameraSlot)->eye.x, (*actor->cameraSlot)->eye.z);
                turnToAim(actor);
            }
            actor->phase = 5;
            return;
        }
        break;
    case 5:
        if (actor->lighting.frame >= 30) {
            s.arrow = s.motion->arrow;
            s.range = 2000.0f;
            if (s.arrow) {
                if (actor->cameraMode == 40) {
                    subtractVector(&s.arrow->target, &(*actor->cameraSlot)->target, &(*actor->cameraSlot)->eye);
                    normalizeXYZ(&s.arrow->target);
                    scaleXYZInPlace(&s.arrow->target, s.range);
                    addPosition(&s.arrow->target, &(*actor->cameraSlot)->eye);
                } else {
                    s.arrow->target.x = -sine(actor->lighting.rotation.y) * s.range;
                    s.arrow->target.z = -cosine(actor->lighting.rotation.y) * s.range;
                    s.arrow->target.y = 0.0f;
                    addPosition(&s.arrow->target, &actor->position);
                }
                s.arrow->flags |= 2;
            }
            actor->lighting.renderFlags |= 0x20000000;
            actor->phase = 6;
            break;
        }
    case 6:
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, 34);
        return;
    }
    if (actor->recentButtons & (ButtonX | LeftTrigger)) {
        actor->lighting.motionFlags &= ~1;
        cancelWeaponEffect(s.motion->arrow);
        refundHeldItem(actor, ItemCodeBase + ItemId::Bow);
        finishActorAction(actor, 34);
        if (actor->cameraMode == 40 && (actor->buttons & WhiteButton))
            lockPlayerView(actor->playerIndex);
    } else if (actor->cameraMode == 40)
        drawAimMarker(1, 1, actor->playerIndex);
}
