#include "defeat.h"
#include "actor_events.h"
#include "enemy.h"
#include "hit_action.h"
#include "item_manager.h"
#include "linkage.h"
#include "screen.h"
#include "vanish.h"

DATA_SECTION ActorFrameEvent defeat47Events[] = {
    {5, FrameBlendMouth, 4, 10}, {80, FrameFootstep, 4, 0}, {138, FrameFootstep, 7, 0},
    {138, FrameEffect, 4, 1}, {-1, FrameEnd, ~0u, ~0u}
};
// Retail puts frame 235 after 253. Keep the sequence consumed by playFrameEvents.
DATA_SECTION ActorFrameEvent defeat48Events[] = {
    {5, FrameBlendMouth, 4, 10}, {160, FrameFootstep, 4, 0}, {253, FrameFootstep, 7, 0},
    {235, FrameEffect, 4, 1}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent defeat49Events[] = {
    {5, FrameBlendMouth, 4, 10}, {80, FrameFootstep, 4, 0}, {132, FrameFootstep, 7, 0},
    {132, FrameEffect, 4, 1}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent defeatType67Events[] = {
    {35, FrameEffect, 4, 1}, {35, FrameFootstep, 6, 0}, {53, FrameFootstep, 7, 0},
    {53, FrameEffect, 4, 1}, {-1, FrameEnd, ~0u, ~0u}
};

void lethalHitAction(Actor *actor)
{
    CollisionBody *source;
    int animation;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->alertState = 0;
        switch (actor->type->character) {
        case 95: case 100: case 103:
            actor->cameraMode = 0;
            break;
        default:
            actor->cameraMode = 49;
        }
        actor->flags |= 0x2020;
        if (actor->flags & AnchorsSet)
            releaseHorizontalAnchors(actor);
        if (actor->flags & 0x400000) {
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            actor->lighting.motionFlags |= 0x100;
        }
        actor->flags &= ~0x81b40;
        clearActorEffect(actor);
        if (actor->combatFlags & 0x8000) {
            if (actor->lighting.modelId != 15)
                setAttachmentVisibility(&actor->lighting, 1, 0);
            endAttack(actor);
        }
        endGuard(actor);
        setActorAnchors(actor, 0);
        actor->shotTarget = actor;
        actor->shotSubject = actor;
        source = actor->impact.source;
        if (actor->impact.reaction) {
            animation = 180;
            actor->events = defeat48Events;
            actor->shotId = 52;
        } else {
            if (actor->combatFlags & 0x40000000) {
                if (randomInt() & 1) {
                    animation = 48;
                    actor->events = defeat48Events;
                    actor->shotId = 48;
                } else {
                    animation = 49;
                    actor->events = defeat49Events;
                    actor->shotId = 49;
                }
            } else {
                animation = 47;
                actor->shotId = 47;
                actor->events = defeat47Events;
            }
            if (actor->type->character == 67)
                actor->events = defeatType67Events;
            playHitEffects(actor, source, 1);
            actor->changeFlags |= 4;
        }
        actor->lighting.motionFlags |= 1;
        if (!(actor->stateFlags & 0x8080)) {
            if (!isPlayerActor(actor)) {
                --stageActors.activeEnemies;
                ++stageActors.defeatedEnemies;
                if (actor->lighting.modelId == 44) {
                    actor->previousHealth = 0;
                    displayActorHealth(actor, 0, 0, actorEffect(actor) ? 1 : 0);
                    if (1)
                        dropAttachedBait(&actor->lighting);
                    createDeathAura(&actor->lighting);
                    actor->removeRequested = 1;
                    break;
                }
            }
            if (!(actor->changeFlags & 64)) {
                if (actor->category >= 9000 && actor->category <= 9200) {
                    if (actor->original && actor->original->health >= 1)
                        playActorVoice(actor, 12);
                } else {
                    playActorVoice(actor, 12);
                }
                actor->changeFlags |= 64;
            }
        }
        actor->stateFlags = 0x80;
        actor->alertState = 16;
        actor->targetDistance = 10000000;
        actor->lighting.flags |= 0x80080;
        clearAttachmentHighlight(actor->attachment);
        if (!isPlayerActor(actor))
            displayActorHealth(actor, actor->lastAttacker, 0, actorEffect(actor) ? 1 : 0);
        else if (onlineSessionActive() && actor->lastAttacker && isPlayerActor(actor->lastAttacker))
            displayActorHealth(actor, actor->lastAttacker, 0, actorEffect(actor) ? 1 : 0);
        actor->preAction = actor->postAction = idleActor;
        startActorDrop(actor);
        actor->combatFlags |= 64;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, animation, 16);
        updateAttackerEffect(actor, source);
        vibrateAttacker(source);
        slowHitPair(actor, source);
        actor->phaseFrame = 0;
        ++actor->phase;
        break;
    case 1:
        if (actor->flags & AnimationBlending)
            break;
        ++actor->phase;
    case 2:
        if ((gameFlags & SplitScreen) && actor->lighting.frame < 10)
            break;
        actor->flags &= ~ActorInEvent;
        ++actor->phase;
    case 3:
        if (actor->lighting.motionFrame > actor->lighting.lastFrame * 0.5f) {
            actor->bodyType = 0;
            actor->phase = 4;
        }
    case 4:
        playFrameEvents(actor, actor->events);
        stepDefeat(actor);
    }
}
