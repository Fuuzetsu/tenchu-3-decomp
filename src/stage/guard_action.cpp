#include "actor_events.h"
#include "enemy.h"
#include "guard.h"
#include "hit_action.h"
#include "replay_effects.h"
#include "screen.h"
#include "view.h"

void parryAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        playModelChannel(&actor->lighting, 1, 3, 1);
        actor->stateFlags = 0x1000000;
        actor->cameraMode = 0;
        playActorAnimation(actor, 66, 0);
        ++actor->phase;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            actor->stateFlags &= ~0x1000000;
            resetActorAction(actor, 4, 4);
            playModelChannel(&actor->lighting, 1, 2, 1);
        }
    }
}

void deflectedAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        playModelChannel(&actor->lighting, 1, 3, 1);
        actor->stateFlags = 0;
        actor->cameraMode = 0;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 67, 0);
        endAttack(actor);
        if (actor->lighting.modelId != 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        endGuard(actor);
        actor->slideSpeed = -13;
        playActorSound(27, actor);
        ++actor->phase;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            actor->stateFlags &= ~0x1000000;
            releaseActorAnchors(actor);
            resetActorAction(actor, 8, 8);
            playModelChannel(&actor->lighting, 1, 2, 1);
        }
    }
    addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
    actor->slideSpeed *= 0.8f;
}

void guardBreakAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->flags |= 32;
        actor->stateFlags = 0x1000;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 67, 0);
        playActorSound(27, actor);
        actor->speedDecay = actor->impact.source->damageFlags & 1 ? -20.0f : -16.0f;
        actor->impact.reactionDelay = gameFlags & Timing50Hz ? 6 : 8;
        ++actor->phase;
        break;
    case 1:
        --actor->impact.reactionDelay;
        actor->speedDecay += 2;
        if (actor->speedDecay > 0)
            actor->speedDecay = 0;
        addActorMovement(actor, actor->lighting.rotation.y, actor->speedDecay);
        if (actor->flags & AnimationEnded) {
            releaseActorAnchors(actor);
            finishActorAction(actor, 20);
            actor->stateFlags &= ~0x4000;
        }
    }
}

void guardHitAction(Actor *actor)
{
    Vec4 point;
    Matrix4 rotation;
    point.x = 0;
    point.y = 0;
    point.z = 0;
    point.w = 1;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        playModelChannel(&actor->lighting, 1, 3, 1);
        actor->cameraMode = 0;
        actor->flags |= 32;
        actor->stateFlags = 0x4000;
        playActorAnimation(actor, 64, 0);
        if (actor->lighting.modelId != 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        ++actor->phase;
        actor->slideSpeed = actor->impact.source->damageFlags & 1 ? -15.0f : -7.0f;
        playActorSound(27, actor);
        if (onlineSessionActive()) {
            if (actor->impact.attacker && isPlayerActor(actor->impact.attacker)) {
                actor->previousHealth = actor->health;
                displayActorHealth(actor, actor->impact.attacker, 1, actorEffect(actor) ? 1 : 0);
            }
        } else if (!isPlayerActor(actor)) {
            actor->previousHealth = actor->health;
            displayActorHealth(actor, actor->impact.attacker, 1, actorEffect(actor) ? 1 : 0);
        }
        slowHitPair(0, actor->impact.source);
        switch (actor->lighting.modelId) {
        case 12: case 21:
            point.y = -120;
            point.z = -45;
            rotateY(&rotation, &identity, actor->lighting.rotation.y);
            rotateX(&rotation, &rotation, actor->lighting.rotation.x);
            applyMatrix(&point, &rotation, &point);
            addDisplacement(&point, &point, &actor->position);
            createMagicGuard(&actor->lighting, &point, 80);
        }
        break;
    case 1:
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        if (actor->flags & AnimationEnded) {
            actor->stateFlags &= ~0x4000;
            playModelChannel(&actor->lighting, 1, 2, 1);
            if (isPlayerActor(actor) && (actor->buttons & ButtonB))
                setActorAction(actor, 1);
            else
                finishActorAction(actor, 20);
        }
    }
    addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
    actor->slideSpeed *= 0.8f;
}
