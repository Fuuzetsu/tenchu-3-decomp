#include "actor_events.h"
#include "guard_stance.h"
#include "knockdown.h"
#include "revival.h"

void guardIdleStance(Actor *actor)
{
    StanceFrames *frames = &stanceFrames[actor->type->character];
    switch (actor->phase) {
    case 0:
        resetActionState(actor);
        setActorBehavior(actor, 0);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        actor->stateFlags = 0;
        ++actor->phase;
    case 1:
        if (actor->combatFlags & AlertStance) {
            playModelChannel(&actor->lighting, 0, 0, 1);
            playActorAnimation(actor, 10, 10);
            actor->phase = 50;
            break;
        }
        ++actor->phase;
    case 2:
        if (actor->flags & AnimationBlending)
            break;
        actor->combatFlags &= ~(InhibitPatrolAction | MovementChanging);
        ++actor->phase;
    case 3:
        if (tryPatrolGesture(actor))
            break;
        if (tryPatrolInput(actor))
            actor->combatFlags |= MovementChanging;
        break;
    case 4:
        if (tryPatrolGesture(actor))
            break;
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 12, 8);
            playModelChannel(&actor->lighting, 0, 0, 1);
            playModelChannel(&actor->lighting, 1, 2, 1);
            actor->phase = 2;
        }
        break;
    case 50:
        switch (actor->type->attachmentId) {
        case 17: case 21: case 22: case 24:
            ++actor->phase;
            break;
        default:
            if (actor->lighting.frame < frames->hideWeapon || (actor->flags & AnimationBlending))
                break;
            actor->combatFlags &= ~AlertStance;
            if (hasWeaponSound(actor))
                playActorSound(45, actor);
            setAttachmentVisibility(&actor->lighting, 0, 0);
            ++actor->phase;
        }
    case 51:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags &= ~AlertStance;
            releaseActorAnchors(actor);
            playActorAnimation(actor, 12, 8);
            actor->phase = 2;
        }
    }
}

void guardAlertStance(Actor *actor)
{
    StanceFrames *frames = &stanceFrames[actor->type->character];
    switch (actor->phase) {
    case 0:
        resetActionState(actor);
        setActorBehavior(actor, 0);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        actor->stateFlags = 0;
        ++actor->phase;
    case 1:
        if (!(actor->combatFlags & AlertStance)) {
            playModelChannel(&actor->lighting, 0, 1, 1);
            setActorAnchors(actor, 12);
            playActorAnimation(actor, 9, 8);
            recordNoise(&actor->position, 2250000.0f);
            actor->phase = 50;
            break;
        }
        ++actor->phase;
    case 2:
        if (actor->flags & AnimationBlending)
            break;
        if (actor->combatFlags & 1) {
            actor->combatFlags &= ~1;
            if (actor->playerDistance[0] >= 100.0f) {
                playActorAnimation(actor, 223, 8);
                actor->phase = 60;
                break;
            }
        }
        actor->combatFlags &= ~(InhibitPatrolAction | MovementChanging);
        ++actor->phase;
    case 3:
        if (tryAlertGesture(actor))
            break;
        if (tryAlertInput(actor)) {
            actor->combatFlags |= MovementChanging;
            break;
        }
        break;
    case 4:
        if (tryAlertGesture(actor))
            break;
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            playActorAnimation(actor, 0, 8);
            playModelChannel(&actor->lighting, 1, 2, 1);
            actor->phase = 2;
        }
        break;
    case 10:
        playFrameEvents(actor, actor->type->eventLists[16]);
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            playActorAnimation(actor, 0, 8);
            playModelChannel(&actor->lighting, 1, 2, 1);
            actor->phase = 2;
        }
        break;
    case 50:
        switch (actor->type->attachmentId) {
        case 17: case 21: case 22: case 24:
            ++actor->phase;
            break;
        default:
            if (actor->lighting.modelId == 40) {
                ++actor->phase;
                break;
            }
            if (actor->lighting.frame < frames->showWeapon || (actor->flags & AnimationBlending))
                break;
            actor->combatFlags |= AlertStance;
            if (hasWeaponSound(actor))
                playActorSound(41, actor);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            ++actor->phase;
        }
    case 51:
        approachEnemyHeading(actor, 4.712389f);
        if (actor->lighting.frame >= frames->alert)
            actor->combatFlags |= AlertStance;
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            playActorAnimation(actor, 0, 10);
            actor->phase = 2;
        }
        break;
    case 60:
        if (actor->lighting.frame < spottingSoundFrame(actor))
            break;
        playActorSound(78, actor);
        ++actor->phase;
        break;
    case 61:
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            playActorAnimation(actor, 0, 10);
            actor->phase = 2;
        }
    }
}
