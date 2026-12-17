#include "actor_contact.h"
#include "actor_fall.h"
#include "attack_selection.h"
#include "attack_target.h"
#include "charm_shots.h"
#include "combo.h"
#include "enemy.h"
#include "item_use.h"
#include "linkage.h"
#include "math_api.h"
#include "replay_effects.h"
#include "wall_cling.h"

DATA_SECTION AttackWindow bs06Windows[] = {{17, 27, 2}, {42, 50, 2}};

void readBs06Chain(Actor *actor)
{
    if (!tryChainButtons(actor) && (actor->pressedButtons & ButtonX)) {
        actor->attack.animation = 117;
        actor->attack.readInput = pollChainButtons;
        actor->attack.nextInput = readChainButtons;
        actor->attack.nextWindow = &bs06Windows[1];
        actor->attack.nextPhase = 2;
        actor->attack.followup = ChainContinue;
        actor->attack.blend = 10;
        actor->attack.hitPlayer = 0;
    }
}

void readBs06GuardChain(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 117;
        actor->attack.nextInput = idleActor;
        actor->attack.nextWindow = bs06Windows;
        actor->attack.nextPhase = 2;
        actor->attack.followup = ChainContinue;
        actor->attack.blend = 10;
        actor->attack.hitPlayer = 0;
    }
}

void bs06Combo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->attack.animation = 116;
        actor->attack.readInput = !isPlayerActor(actor) ? readBs06GuardChain : readBs06Chain;
        actor->attack.nextWindow = bs06Windows;
        actor->attack.window = bs06Windows;
        actor->attack.counters[3] = 0;
        actor->attack.counters[2] = 0;
        actor->attack.counters[1] = 0;
        actor->attack.counters[0] = 0;
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        actor->attack.holdTime = 0;
        actor->attack.hitPlayer = 0;
        actor->attack.blend = 6;
        actor->attack.followup = ChainContinue;
        actor->events = actor->type->eventLists[8];
        break;
    case 2:
        switch (actor->animation) {
        case 116:
            actor->events = actor->type->eventLists[8];
            break;
        case 117:
            actor->events = actor->type->eventLists[9];
        }
    }
    playFrameEvents(actor, actor->events);
    if (isPlayerActor(actor))
        stepAttackChain(actor);
    else
        stepGuardChain(actor);
}

#define START_CAST() \
    actor->stateFlags |= 0x100; \
    actor->flags |= 0x20; \
    actor->combatFlags |= 0x10000; \
    actor->attack.timer = 0; \
    actor->attack.step = 0; \
    actor->phaseFrame = 0

#define END_CAST() \
    if (!(actor->flags & AnimationEnded)) \
        break; \
    actor->stateFlags &= ~0x100; \
    actor->flags &= ~0x20; \
    actor->combatFlags &= ~0x10000; \
    finishActorAction(actor, 52)

void bs06Attack58(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_CAST();
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        playActorAnimation(actor, 122, 8);
        ++actor->phase;
    case 1:
        ++actor->phase;
    case 2:
        turnTowardTarget(actor);
        playFrameEvents(actor, actor->type->eventLists[10]);
        if (actor->lighting.frame == 50) {
            shootCharm(actor, CharmSpread, actor->lighting.rotation.y);
            shootCharm(actor, CharmSpread, wrapAngle(actor->lighting.rotation.y + 0.3926991f));
            shootCharm(actor, CharmSpread, wrapAngle(actor->lighting.rotation.y - 0.3926991f));
        }
        END_CAST();
    }
}

void bs06DelayedShot(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_CAST();
        playActorAnimation(actor, 122, 8);
        ++actor->phase;
    case 1:
        ++actor->phase;
    case 2:
        turnTowardTarget(actor);
        playFrameEvents(actor, actor->type->eventLists[11]);
        if (actor->lighting.frame == 50)
            shootCharm(actor, CharmDelayed, actor->lighting.rotation.y);
        END_CAST();
    }
}
#undef START_CAST
#undef END_CAST

void bs06Warp(Actor *actor)
{
    WarpMotion *warp = &actor->warp;
    float direction;
    Vec4 step, origin;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 0);
        actor->stateFlags = 0;
        actor->cameraMode = 0;
        actor->flags |= ActorInEvent | 0x20;
        actor->combatFlags |= 0x10040;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        playActorAnimation(actor, 123, 8);
        playActorVoice(actor, 24);
        playActorSound(0xd5c, actor);
        createKWarp(&actor->lighting);
        ++actor->phase;
        warp->heading = actor->stickHeading;
        warp->offset = wrapAngle(warp->heading - actor->lighting.rotation.y);
        warp->lock = actor->buttons & RightTrigger;
        copyVector(&warp->destination, &actor->stagePosition);
        zeroVector(&warp->displacement);
        warp->facing = actor->lighting.rotation.y;
        warp->speed = 12;
        break;
    case 1:
        // Aim from the projected position while the actor is still hidden.
        addVector(&origin, &actor->position, &warp->displacement);
        aimAtLockTarget(actor, 0.10471976f, &warp->facing, &origin);
        direction = wrapAngle(warp->offset + warp->facing);
        step.x = -sine(direction) * warp->speed;
        step.z = -cosine(direction) * warp->speed;
        step.y = step.w = 0;
        warp->speed *= 0.96f;
        clipActorStep(actor, &warp->destination, &step);
        warp->destination.x += step.x;
        warp->destination.y += step.y;
        warp->destination.z += step.z;
        warp->displacement.x += step.x;
        warp->displacement.y += step.y;
        warp->displacement.z += step.z;
        if (!(actor->flags & AnimationEnded))
            break;
        copyVector(&actor->previousPosition, &warp->destination);
        copyVector(&actor->stagePosition, &warp->destination);
        copyVector(&actor->lighting.position, &warp->destination);
        actor->lighting.rotation.y = warp->facing;
        playActorAnimation(actor, 120, 8);
        playActorSound(0xd5d, actor);
        actor->flags &= ~ActorInEvent;
        ++actor->phase;
        startActorDrop(actor);
        break;
    case 2:
        if (actor->lighting.motionFrame > actor->lighting.lastFrame * 0.5f) {
            actor->flags &= ~ActorInEvent;
            ++actor->phase;
        }
    case 3:
        if (actor->lighting.frame >= 32 && !(actor->stateFlags & 0x200)) {
            actor->flags &= ~0x20;
            if ((actor->recentButtons & ButtonA) && (actor->recentButtons & ButtonB)) {
                setActorAction(actor, 57);
                return;
            }
            if ((actor->buttons & RightTrigger) && actor->stickSpeed > 0 && (actor->buttons & ButtonA)) {
                setActorAction(actor, 19);
                return;
            }
            if (actor->pressedButtons & ButtonX) {
                setActorAction(actor, 60);
                return;
            }
        }
        if (stepActorDrop(actor, 0, 0.2f)) {
            finishActorDrop(actor);
            actor->flags &= ~0x2820;
            actor->combatFlags &= ~0x10040;
            finishActorAction(actor, 70);
        }
    }
}

void bs06Special(Actor *actor)
{
    float direction;
    int index;
    float offset;
    Vec4 origin, dir;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 0);
        actor->stateFlags |= 0x100;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        aimPlayerAttack(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 141, 4);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame > 28) {
            playActorVoice(actor, 15);
            dir.x = -sine(actor->lighting.rotation.y);
            dir.z = -cosine(actor->lighting.rotation.y);
            dir.y = -1;
            offset = 0.2617994f;
            for (index = 0; index < 2; ++index) {
                copyVector(&origin, &actor->stagePosition);
                direction = wrapAngle(actor->lighting.rotation.y + offset);
                offset -= 0.5235988f;
                origin.x -= sine(direction) * 100.0f;
                origin.z -= cosine(direction) * 100.0f;
                origin.y -= index * 40.0f + 70.0f;
                launchCharm(actor, CharmDive, &origin, &dir);
            }
            playActorSound(52, actor);
            ++actor->phase;
        }
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
            actor->stateFlags = 2;
            releaseActorAnchors(actor);
            playActorAnimation(actor, 135, actor->type->actionBlends[actor->landingBlend].alternate);
            setActorAction(actor, 16);
        }
    }
}

void bs06AirAttack(Actor *actor)
{
    ActorJump *air = &actor->jump;
    int i = 0;
    Vec4 origin, dir;
    switch (actor->phase) {
    case 0:
        if (actor->flags & 0x400000)
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        actor->stateFlags |= 0x100;
        actor->flags |= 0x140180;
        actor->flags &= ~0x20100;
        playActorAnimation(actor, 105, 0);
        actor->lighting.motionFlags |= 1;
        vectorToApi((ApiVector3 *)&actor->lighting.position, &actor->stagePosition);
        correctActorCeiling(actor, &actor->lighting.position, 1);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.motionFrame >= 8) {
            dir.x = -sine(actor->lighting.rotation.y);
            dir.z = -cosine(actor->lighting.rotation.y);
            dir.y = 1;
            copyVector(&origin, &actor->stagePosition);
            origin.x -= sine(actor->lighting.rotation.y) * 50.0f;
            origin.z -= cosine(actor->lighting.rotation.y) * 50.0f;
            origin.y -= 120;
            launchCharm(actor, CharmDive, &origin, &dir);
            playActorSound(52, actor);
            actor->phase = 2;
            playActorVoice(actor, 16);
        }
    case 2:
        if (actor->flags & ActorLanded) {
            actor->stateFlags &= ~0x200;
            actor->flags &= ~0x60100;
            actor->lighting.position.y = actor->landingPosition.y;
            playActorAnimation(actor, 106, 5);
            actor->phase = 3;
            actor->lighting.motionFlags &= ~1;
            actor->preAction = actor->postAction = idleActor;
            if (actor->anchorB.y - actor->lighting.position.y < -180.0f) {
                actor->cameraMode = 45;
                actor->events = longFallEvents;
            } else
                actor->events = landingEvents;
        }
        break;
    case 3:
        playFrameEvents(actor, actor->events);
        if (actor->flags & AnimationEnded) {
            actor->flags &= ~0x80;
            finishActorAction(actor, 8);
        }
    }
}

void selectBs06Combo(Actor *actor)
{
    if ((actor->buttons & RightTrigger) && useDirectionalAttack(actor)) {
        actor->updateAction = bs06DelayedShot;
        bs06DelayedShot(actor);
        return;
    }
    switch (actor->attachment->id) {
    default:
        actor->updateAction = bs06Combo;
        bs06Combo(actor);
        break;
    case 17: case 21:
        actor->updateAction = alternateCombo;
        alternateCombo(actor);
    }
}
