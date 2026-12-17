#include "actor_profiles.h"
#include "attack_target.h"
#include "body_list.h"
#include "bs10_actions.h"
#include "enemy.h"
#include "gatotu.h"
#include "linkage.h"
#include "screen.h"
#include "weapon_effects.h"

DATA_SECTION ActorFrameEvent bs10SlideEvents[] = {
    {1, FrameVisibility, 1, 1}, {18, FrameEffect, 2, 3}, {18, FrameFootstep, 2, 0},
    {20, FrameEffect, 2, 2}, {23, FrameDamage, 10, 10}, {23, FrameBeginAttack, 2, 0x10000},
    {32, FrameRandomSound, 1, 0}, {34, FrameEffect, 2, 3}, {35, FrameVoice, 17, 0},
    {50, FrameEndAttack, 0, 0}, {50, FrameEffect, 2, 2}, {50, FrameFootstep, 2, 0},
    {60, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void initGatotuPulse(Actor *actor)
{
    Vec4 offset;
    initBody(&actor->attackBody, &actor->lighting.position, &actor->lighting.rotation,
             actor->type->radius, actor->type->height, actor->type->category);
    jointPosition(&actor->attackBody.position, &actor->lighting, 4);
    // Retail leaves Y and W unwritten, even though addPosition reads both.
#ifndef _MSC_VER
    offset.y = 0;
    offset.w = 1;
#endif
    offset.x = -sine(actor->lighting.rotation.y) * 100;
    offset.z = -cosine(actor->lighting.rotation.y) * 100;
    addPosition(&actor->attackBody.position, &offset);
    actor->attackBody.owner = actor;
    actor->attackBody.category = 13000;
    actor->attackBody.bodyType = 0;
    actor->attackBody.shape = 3;
    actor->attackBody.flags9a = 1;
    actor->attackBody.damageFlags = 0;
    actor->attackBody.collisionFlags = 5;
    actor->attackBody.damage = 20;
    actor->attackBody.radius = 30;
    actor->attackBody.height = 0;
    assignActorSerial(&actor->attackBody);
    actor->attackBody.direction.x = -sine(actor->lighting.rotation.y);
    actor->attackBody.direction.z = -cosine(actor->lighting.rotation.y);
    actor->attackBody.direction.y = 0;
    actor->attackBody.direction.w = 1;
    actor->attackBody.speed = gameFlags & Timing50Hz ? 18.0f : 15.0f;
}

void bs10Gatotu(Actor *actor)
{
    int chargingInput;
    Vec4 step;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 0x2020;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        if (!isPlayerActor(actor) && enemyMode != 2) {
            if (randomBelow(100) > 65)
                actor->behaviorTimer = 120;
            else
                actor->behaviorTimer = 0;
        } else {
            actor->behaviorTimer = 0;
        }
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 122, 5);
        actor->slideSpeed = 18;
        playActorVoice(actor, 21);
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        createGatotu(actor, actor->playerIndex);
        actor->flags &= ~ActorInEvent;
        releaseActorAnchors(actor);
        playActorAnimation(actor, 123, 5);
        ++actor->phase;
    case 2:
        if (!isPlayerActor(actor)) {
            turnTowardTarget(actor);
            chargingInput = actor->buttons & ButtonX;
        } else {
            chargingInput = (actor->buttons & ButtonB) && (actor->buttons & ButtonA) ? 1 : 0;
        }
        ++actor->attack.timer;
        if (actor->attack.timer < 120 && (chargingInput || actor->behaviorTimer-- > 0))
            break;
        if (actor->attack.timer < 120) {
            playActorVoice(actor, 22);
            releaseGatotu(actor->playerIndex);
            actor->damage = 20;
            actor->impactTime = 20;
            beginAttack(actor, actor->damage, 80, 0x10000, actor->impactTime);
        } else {
            playActorVoice(actor, 23);
            actor->damage = 30;
            actor->impactTime = 30;
            beginAttack(actor, actor->damage, 144, 0x10000, actor->impactTime);
        }
        playActorAnimation(actor, 124, 5);
        ++actor->phase;
    case 3:
        playFrameEvents(actor, actor->type->eventLists[12]);
        if (actor->attack.timer >= 120) {
            if (actor->lighting.frame < 23) {
                if (actor->lighting.frame == 10) {
                    initGatotuPulse(actor);
                    registerActor(&actor->attackBody);
                } else if (actor->lighting.frame > 10) {
                    scaleXYZ(&step, &actor->attackBody.direction, actor->attackBody.speed);
                    addPosition(&actor->attackBody.position, &step);
                }
            } else if (actor->lighting.frame == 23) {
                unregisterActor(&actor->attackBody);
            }
        }
        if (actor->lighting.frame > 6) {
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
            actor->slideSpeed -= 0.9f;
            if (actor->slideSpeed < 0)
                actor->slideSpeed = 0;
        }
        if (actor->lighting.frame == 23)
            endAttack(actor);
        if (!(actor->flags & AnimationEnded))
            break;
        unregisterActor(&actor->attackBody);
        endAttack(actor);
        releaseActorAnchors(actor);
        finishActorAction(actor, 69);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
    }
}

void bs10Attack59(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 128, 8);
        actor->events = actor->type->eventLists[7];
        actor->landingBlend = 53;
        playModelChannel(&actor->lighting, 1, 4, 1);
        actor->slideSpeed = 7;
        ++actor->phase;
        break;
    case 1:
        actor->slideSpeed -= 0.1f;
        if (actor->slideSpeed < 0)
            actor->slideSpeed = 0;
        if (actor->lighting.frame >= 30 && actor->lighting.frame <= 45)
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        playFrameEvents(actor, bs10SlideEvents);
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            playModelChannel(&actor->lighting, 0, 1, 1);
            playModelChannel(&actor->lighting, 1, 2, 1);
            resetActorAction(actor, 8, 8);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->combatFlags &= ~InhibitPatrolAction;
        }
    }
}

void restoreBs10Bow(void *data)
{
    Bs10BowChange *change = (Bs10BowChange *)data;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    if (change->actor->action != change->action) {
        if (change->actor->animations != bs10Type94Animations)
            change->actor->attachment = replaceAttachment(17, 5, change->actor->attachment);
        else
            change->actor->attachment = replaceAttachment(change->actor->type->attachmentId, 5,
                                                          change->actor->attachment);
        setAttachmentVisibility(&change->actor->lighting, 1, 0);
        change->actor->lighting.renderFlags |= 0x40000000;
        destroyTask((Task *)data);
    }
}

void bs10Bow(Actor *actor)
{
    WeaponEffect *arrow;
    float aim;
    int joint;
    Bs10BowChange *task;
    ItemMotion *action = &actor->itemMotion;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->cameraMode = 6;
        actor->flags |= 32;
        task = (Bs10BowChange *)createTask(restoreBs10Bow, 0x238d, sizeof(Bs10BowChange), "WepChg");
        if (task) {
            task->actor = actor;
            task->action = actor->action;
            actor->attachment = replaceAttachment(18, 4, actor->attachment);
        }
        playActorAnimation(actor, 132, 4);
        ++actor->phase;
        actor->shotsLeft = 3;
        actor->phaseFrame = 1;
        actor->shotsLeft -= actor->phaseFrame;
    case 1:
        action->arrow = allocateWeaponEffect(23, 7, &actor->lighting, actor);
        ++actor->phase;
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 133, 0);
            ++actor->phase;
        }
        break;
    case 3:
        if (actor->lighting.frame >= 30) {
            playActorVoice(actor, 15);
            arrow = action->arrow;
            joint = randomBelow(30);
            aim = randomUnit() * 3.1415927f / 180 * 4 - 0.034906585f;
            aim = wrapAngle(actor->lighting.rotation.y + aim);
            jointPosition(&arrow->target, &actor->lighting, joint);
            arrow->target.x -= sine(aim) * 500;
            arrow->target.z -= cosine(aim) * 500;
            arrow->flags |= 2;
            actor->lighting.renderFlags |= 0x20000000;
            ++actor->phase;
        }
        break;
    case 4:
        if ((actor->pressedButtons & ButtonX) && actor->shotsLeft > 0) {
            --actor->shotsLeft;
            ++actor->phaseFrame;
            ++actor->phase;
        }
    case 5:
        if (actor->flags & AnimationEnded) {
            if (--actor->phaseFrame > 0) {
                actor->phase = 1;
                break;
            }
            resetActorAction(actor, 16, 16);
            actor->combatFlags &= ~InhibitPatrolAction;
            actor->flags &= ~AnchorsSet;
            return;
        }
    }
    turnTowardStick(actor, 0.013962635f);
}

void selectBs10Attack(Actor *actor)
{
    if ((actor->buttons & RightTrigger) && useDirectionalAttack(actor)) {
        actor->updateAction = bs10Bow;
        bs10Bow(actor);
        return;
    }
    switch (actor->attachment->id) {
    default:
        actor->updateAction = bs08Combo;
        bs08Combo(actor);
        break;
    case 17: case 21:
        actor->updateAction = alternateCombo;
        alternateCombo(actor);
    }
}
