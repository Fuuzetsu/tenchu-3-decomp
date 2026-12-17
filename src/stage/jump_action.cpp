#include "actor_events.h"
#include "actor_fall.h"
#include "enemy.h"
#include "item_use.h"
#include "player_motion.h"

void standingJump(Actor *actor)
{
    ActorAnimation *motion;
    switch (actor->phase) {
    case 0:
        actor->jump.animation = 68;
        actor->jump.profile = playerJumps;
        actor->jump.blendFrames = 4;
        actor->jump.flags = ActorJump::NoForwardDrift;
        actor->landingBlend = 0;
        motion = &actor->animations[actor->jump.animation];
        actor->events = motion->modelId == 6 ? ayameJumpEvents : jumpEvents;
        actor->launchHeading = !actor->stickSpeed ? actor->lighting.rotation.y : actor->stickHeading;
    case 1: case 2:
        if (tryDualButtonSkill(actor)) {
            actor->preAction = actor->postAction = idleActor;
            actor->stateFlags &= ~0x200;
            return;
        }
        break;
    }
    stepJump(actor);
}

void runningJump(Actor *actor)
{
    ActorAnimation *motion;
    switch (actor->phase) {
    case 0:
        actor->jump.animation = 69;
        actor->jump.profile = &playerJumps[1];
        actor->jump.blendFrames = 4;
        actor->jump.flags = 0;
        actor->landingBlend = 1;
        motion = &actor->animations[actor->jump.animation];
        actor->events = motion->modelId == 6 ? ayameJumpEvents : jumpEvents;
        actor->launchHeading = !actor->stickSpeed ? actor->lighting.rotation.y : actor->stickHeading;
    case 1: case 2:
        if (tryDualButtonSkill(actor)) {
            actor->preAction = actor->postAction = idleActor;
            actor->stateFlags &= ~0x200;
            return;
        }
        break;
    }
    stepJump(actor);
}

void doubleJump(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->jump.animation = 79;
        actor->jump.profile = &playerJumps[2];
        actor->jump.blendFrames = 0;
        // Keep the standing or running jump's steering mode.
        actor->launchHeading = actor->lighting.rotation.y;
        playActorSound(1010, actor);
        actor->events = doubleJumpEvents;
        actor->landingBlend = 5;
        stepJump(actor);
        clearActorCeiling(actor);
        return;
    }
    stepJump(actor);
}

void backJump(Actor *actor)
{
    float ground = 300;
    switch (actor->phase) {
    case 0:
        actor->jump.animation = 71;
        actor->jump.profile = &playerJumps[3];
        actor->jump.blendFrames = 4;
        actor->jump.flags = 0;
        actor->events = backJumpEvents;
        actor->landingBlend = 4;
        actor->launchHeading = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
        stepJump(actor);
        clearFallCeiling(actor, -actor->type->height * 0.5f + 30);
        return;
    }
    stepJump(actor);
    actor->cameraMode = 12;
    actor->flags &= ~0x100000;
}

void flipJump(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->jump.animation = 81;
        actor->jump.profile = &playerJumps[4];
        actor->jump.blendFrames = 0;
        actor->jump.flags = 0;
        actor->jump.turnPhase = 0;
        actor->flags |= 0x80;
        actor->landingBlend = 6;
        actor->events = flipEvents;
        actor->launchHeading = actor->lighting.rotation.y;
    case 1: case 2:
        if (tryDualButtonSkill(actor)) {
            actor->preAction = actor->postAction = idleActor;
            actor->stateFlags &= ~0x200;
            actor->flags &= ~0x400000;
            return;
        }
        break;
    case 3: case 4:
        switch (actor->jump.turnPhase) {
        case 0:
            if (actor->lighting.frame > 38) {
                reverseView(actor);
                ++actor->jump.turnPhase;
            }
            break;
        }
        break;
    }
    stepJump(actor);
}

void enemyStandingJump(Actor *actor)
{
    ActorAnimation *motion;
    switch (actor->phase) {
    case 0:
        actor->jump.animation = 68;
        actor->jump.blendFrames = 4;
        if (actor->buttons & Up) {
            actor->jump.profile = &enemyJumps[1];
            actor->jump.flags = 0;
        } else {
            actor->jump.profile = enemyJumps;
        }
        actor->landingBlend = 0;
        motion = &actor->animations[actor->jump.animation];
        actor->events = motion->modelId == 6 ? ayameJumpEvents : jumpEvents;
        actor->launchHeading = actor->lighting.rotation.y;
        break;
    }
    stepJump(actor);
}

void enemyRunningJump(Actor *actor)
{
    ActorAnimation *motion;
    switch (actor->phase) {
    case 0:
        actor->jump.animation = 69;
        actor->jump.profile = &enemyJumps[1];
        actor->jump.blendFrames = 4;
        actor->jump.flags = 0;
        actor->landingBlend = 0;
        motion = &actor->animations[actor->jump.animation];
        actor->events = motion->modelId == 6 ? ayameJumpEvents : jumpEvents;
        actor->launchHeading = actor->lighting.rotation.y;
        break;
    }
    stepJump(actor);
}

void sideJump(Actor *actor)
{
    enemyRunningJump(actor);
}

void enemyDoubleJump(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->jump.animation = 79;
        actor->jump.profile = &enemyJumps[2];
        actor->jump.blendFrames = 4;
        actor->jump.flags = 0;
        actor->launchHeading = actor->lighting.rotation.y;
        actor->events = enemyDoubleJumpEvents;
        actor->landingBlend = 5;
        break;
    }
    stepJump(actor);
}

void enemyBackJump(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->jump.animation = 71;
        actor->jump.profile = &enemyJumps[3];
        actor->jump.blendFrames = 4;
        actor->jump.flags = 0;
        actor->events = backJumpEvents;
        actor->landingBlend = 4;
        actor->launchHeading = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
        break;
    }
    stepJump(actor);
}

void enemyFlipJump(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->jump.animation = 81;
        actor->jump.profile = &playerJumps[4];
        actor->jump.blendFrames = 0;
        actor->jump.flags = 0;
        actor->jump.turnPhase = 0;
        actor->flags |= 0x80;
        actor->landingBlend = 6;
        actor->events = flipEvents;
        actor->launchHeading = actor->lighting.rotation.y;
        break;
    case 1: case 2: case 3: case 4:
        switch (actor->jump.turnPhase) {
        case 0:
            if (actor->lighting.frame > 38) {
                reverseView(actor);
                ++actor->jump.turnPhase;
            }
            break;
        }
        break;
    }
    stepJump(actor);
}
