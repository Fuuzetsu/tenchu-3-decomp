#include "actor_contact.h"
#include "actor_events.h"
#include "screen.h"
#include "stealth.h"
#include "timed_flash.h"

void watchClash(void *data)
{
    ClashWatch *task = (ClashWatch *)data;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    if (task->owner->animation != 181) {
        requestAlternateEffect(&task->owner->lighting, 0);
        destroyTask((Task *)data);
    }
}

void stepClashFlash(Actor *actor)
{
    BladeClash *clash = &actor->clash;
    switch (clash->flashPhase) {
    case 0:
        clash->flashDelay = 5;
        ++clash->flashPhase;
    case 1:
        if (clash->flashDelay-- < 0) {
            requestAlternateEffect(&actor->lighting, 1);
            ++clash->flashPhase;
        }
    }
}

void leadBladeClash(Actor *actor)
{
    struct {
        ClashWatch *watch;
        BladeClash *clash, *rival;
        int margin, chance, difference;
    } s;
    Actor *other;
    s.clash = &actor->clash;
    s.rival = &actor->clash.opponent->clash;
    switch (actor->phase) {
    case 0:
        actor->flags |= 32;
        actor->lighting.motionFlags &= ~1;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        endAttack(actor);
        actor->cameraMode = 49;
        actor->shotId = 16;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 181, 0);
        actor->stateFlags = 0x400000;
        actor->combatFlags |= 64;
        s.clash->unknown0c = 40;
        startTimedFlash(4, 10);
        s.watch = (ClashWatch *)createTask(watchClash, 9101, sizeof(ClashWatch), "TubChk");
        if (s.watch)
            s.watch->owner = actor;
        playActorSound(56, actor);
        pairActors(actor, s.clash->opponent);
        other = s.clash->opponent;
        actor->lighting.rotation.y = headingXZ(actor->stagePosition.x - other->stagePosition.x,
                                              actor->stagePosition.z - other->stagePosition.z);
        ++actor->phase;
        s.clash->soundDelay = 30;
        break;
    case 1:
        actor->clash.flashPhase = 0;
        s.clash->presses = 0;
        s.clash->frames = gameFlags & Timing50Hz ? 100 : 120;
        ++actor->phase;
    case 2:
        if (s.clash->soundDelay-- < 0) {
            playActorSound(66, actor);
            s.clash->soundDelay = randomBelow(8) + 70;
        }
        stepClashFlash(actor);
        if (!(actorState(s.clash->opponent) & 0x400000)) {
            playActorAnimation(actor, 183, 0);
            actor->stateFlags &= ~0x400000;
            actor->landingBlend = 19;
            requestAlternateEffect(&actor->lighting, 0);
            actor->phase = 6;
            break;
        }
        if (s.clash->frames-- > 0) {
            if (actor->pressedButtons & ButtonX)
                ++s.clash->presses;
            break;
        }
        ++actor->phase;
    case 3:
        s.difference = s.clash->presses - s.rival->presses;
        s.margin = s.difference >= 0 ? s.difference : -s.difference;
        if (s.margin <= 2)
            s.chance = 50;
        else if (s.margin <= 5)
            s.chance = s.difference >= 0 ? 60 : 40;
        else if (s.margin <= 8)
            s.chance = s.difference >= 0 ? 70 : 30;
        else if (s.margin <= 11)
            s.chance = s.difference >= 0 ? 80 : 20;
        else
            s.chance = s.difference >= 0 ? 90 : 10;
        if (randomBelow(100) < s.chance) {
            playActorAnimation(actor, 182, 0);
            actor->stateFlags &= ~0x400000;
            s.rival->outcome = 3;
            actor->landingBlend = 18;
            unpairActors(actor);
            actor->phase = 4;
        } else {
            playActorAnimation(actor, 183, 0);
            actor->stateFlags &= ~0x400000;
            s.rival->outcome = 2;
            actor->landingBlend = 19;
            unpairActors(actor);
            actor->phase = 6;
        }
        break;
    case 4:
        actor->cameraMode = 0;
        if (actor->lighting.frame >= 16) {
            playActorSound(27, actor);
            ++actor->phase;
        }
    case 5:
        if (actor->lighting.frame >= actor->type->clashFollowFrame && (actor->recentButtons & ButtonX)) {
            actor->combatFlags &= ~64;
            setActorAction(actor, 60);
            break;
        }
    case 6:
        actor->cameraMode = 0;
        if (actor->flags & AnimationEnded) {
            actor->combatFlags &= ~64;
            releaseActorAnchors(actor);
            finishActorAction(actor, actor->landingBlend);
        }
    }
}

void followBladeClash(Actor *actor)
{
    BladeClash *clash = &actor->clash;
    Actor *opponent;
    switch (actor->phase) {
    case 0:
        actor->flags |= 0xa0;
        actor->lighting.motionFlags &= ~1;
        setActorBehavior(actor, 9);
        endAttack(actor);
        actor->cameraMode = 49;
        actor->shotId = 16;
        actor->stateFlags = 0x400000;
        opponent = clash->opponent;
        copyVector(&actor->lighting.position, &opponent->lighting.position);
        actor->lighting.rotation.y = wrapAngle(opponent->lighting.rotation.y + 3.1415927f);
        actor->lighting.position.x += sine(actor->lighting.rotation.y) * 110.0f;
        actor->lighting.position.z += cosine(actor->lighting.rotation.y) * 110.0f;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 181, 0);
        actor->flags &= ~ActorInEvent;
        ++actor->phase;
        break;
    case 1:
        clash->outcome = 0;
        clash->presses = 0;
        ++actor->phase;
    case 2:
        switch (clash->outcome) {
        case 0:
            if (actor->pressedButtons & ButtonX)
                ++clash->presses;
            break;
        case 1:
            actor->phase = 1;
            return;
        case 2:
            playActorAnimation(actor, 182, 0);
            actor->combatFlags &= ~64;
            actor->landingBlend = 18;
            clash->recovery = 5;
            actor->phase = 3;
            return;
        case 3:
            playActorAnimation(actor, 183, 0);
            actor->combatFlags &= ~64;
            actor->landingBlend = 19;
            clash->recovery = 16;
            actor->phase = 5;
            return;
        }
        if (!(actorState(clash->opponent) & 0x400000)) {
            playActorAnimation(actor, 183, 0);
            actor->combatFlags &= ~64;
            actor->landingBlend = 19;
            clash->recovery = 16;
            actor->phase = 5;
            break;
        }
        break;
    case 3:
        if (actor->lighting.frame >= 16) {
            playActorSound(27, actor);
            ++actor->phase;
        }
    case 4:
        if (actor->lighting.frame >= actor->type->clashFollowFrame && (actor->recentButtons & ButtonX)) {
            actor->lighting.motionFlags |= 0x100;
            setActorAction(actor, 60);
            break;
        }
    case 5:
        if (actor->flags & AnimationEnded) {
            releaseActorAnchors(actor);
            actor->lighting.motionFlags |= 0x100;
            finishActorAction(actor, actor->landingBlend);
        }
    }
}

void bladeClashAction(Actor *actor)
{
    if (actor->playerIndex) {
        actor->updateAction = followBladeClash;
        followBladeClash(actor);
    } else {
        actor->updateAction = leadBladeClash;
        leadBladeClash(actor);
    }
}
