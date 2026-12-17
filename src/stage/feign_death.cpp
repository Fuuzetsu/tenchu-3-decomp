#include "player_motion.h"
#include "actor_events.h"
#include "damage_contact.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION ActorFrameEvent feignEvents[] = {
    {30, FrameRandomSound, 1, 0}, {38, FrameDamage, 20, 20},
    {38, FrameBeginAttack, 129, 0x10000}, {40, FrameSound, 49, 0}, {42, FrameVoice, 9, 0},
    {51, FrameEndAttack, 0, 0}, {157, FrameEffect, 4, 1}, {157, FrameFootstep, 6, 0},
    {170, FrameEffect, 4, 1}, {170, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameFeignEvents[] = {
    {46, FrameRandomSound, 1, 0}, {47, FrameDamage, 20, 20},
    {47, FrameBeginAttack, 129, 0x10000}, {50, FrameRandomSound, 0, 0}, {52, FrameVoice, 9, 0},
    {60, FrameEndAttack, 0, 0}, {155, FrameEffect, 4, 1}, {155, FrameFootstep, 6, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent feignStrikeEvents[] = {
    {43, FrameEffect, 1, 2}, {43, FrameFootstep, 2, 0}, {49, FrameEffect, 1, 3},
    {49, FrameFootstep, 2, 0}, {50, FrameVisibility, 1, 1}, {51, FrameDamage, 5, 5},
    {51, FrameBeginAttack, 0, 0x10000}, {65, FrameVoice, 17, 0}, {66, FrameRandomSound, 1, 0},
    {74, FrameVisibility, 1, 0}, {75, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent ayameFeignStrikeEvents[] = {
    {43, FrameEffect, 1, 2}, {43, FrameFootstep, 2, 0}, {49, FrameEffect, 1, 3},
    {49, FrameFootstep, 2, 0}, {50, FrameVisibility, 1, 1}, {51, FrameDamage, 5, 5},
    {51, FrameBeginAttack, 0, 0x10000}, {65, FrameVoice, 17, 0}, {66, FrameRandomSound, 1, 0},
    {74, FrameVisibility, 1, 0}, {75, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void feignDeath(Actor *actor)
{
    ActorAnimation *anim, *fall, *jump;
    float amount;
    Vec4 offset, origin;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0;
        actor->cameraMode = 49;
        actor->shotId = 8;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 164, 0);
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        anim = &actor->animations[actor->animation];
        switch (anim->bank) {
        default:
            actor->events = feignEvents;
            break;
        case 6:
            actor->events = ayameFeignEvents;
            break;
        case 9:
            actor->events = feignEvents;
            break;
        }
        startActorDrop(actor);
        break;
    case 1:
        if (actor->lighting.frame >= 42) {
            // Treat the actor as the source so ordinary damage protection applies.
            actor->impact.source = actor;
            actor->impact.source->damageFlags = 0;
            actor->impact.source->damage = 15;
            amount = protectedDamage(actor, actor->impact.source);
            damageActor(actor, amount, actor);
            offset.x = -sine(actor->lighting.rotation.y);
            offset.z = -cosine(actor->lighting.rotation.y);
            offset.y = offset.w = 0;
            createCutEffect(actor, &actor->lighting, 9, &offset, 2);
            playActorSound(1, actor);
            actor->phase = 2;
        }
    case 2:
        if (actor->lighting.frame >= 151) {
            actor->stateFlags = 0x80000000;
            actor->phase = 3;
        }
    case 3:
        playFrameEvents(actor, actor->events);
        if (stepActorDrop(actor, 2, 0.7f)) {
            finishActorDrop(actor);
            actor->cameraMode = 0;
            fall = &actor->animations[actor->animation];
            switch (fall->bank) {
            default:
                actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y - 2.268928f);
                actor->events = feignStrikeEvents;
                break;
            case 6:
                actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y - 2.268928f);
                actor->events = ayameFeignStrikeEvents;
                break;
            case 9:
                actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 2.7052605f);
                actor->events = feignStrikeEvents;
                break;
            }
            releaseHorizontalAnchors(actor);
            jointPosition(&origin, &actor->lighting, 1);
            actor->lighting.position.x = origin.x;
            actor->lighting.position.z = origin.z;
            setActorAnchors(actor, 0);
            playActorAnimation(actor, 41, 0);
            actor->phase = 4;
        }
        break;
    case 4:
        if ((actor->recentButtons & ButtonB) || actor->health < 1) {
            actor->enemyDelay = 0;
            actor->impact.downAnimation = 41;
            actor->impact.getUpAnimation = 42;
            actor->impact.knockedDown = 0;
            actor->impact.drift = 0;
            actor->stateFlags &= ~0x80000000;
            actor->phase = 6;
        } else if (actor->recentButtons & ButtonX) {
            setActorAnchors(actor, 0);
            playActorAnimation(actor, 165, 0);
            actor->lighting.motionFlags &= ~1;
            startActorDrop(actor);
            actor->phase = 5;
        }
        if (actor->health > 1) {
            actor->previousHealth = actor->health;
            actor->health -= gameFlags & Timing50Hz ? 0.04f : 0.033333335f;
            if (actor->health < 1)
                actor->health = 1;
            healthBeforeChange[actor->playerIndex] = actor->previousHealth;
            healthAfterChange[actor->playerIndex] = actor->health;
        }
        break;
    case 5:
        playFrameEvents(actor, actor->events);
        switch (stepJumpDrop(actor, 10, 0.2f)) {
        case 1:
            finishActorDrop(actor);
            actor->stateFlags &= ~0x80000000;
            jump = &actor->animations[actor->animation];
            switch (jump->bank) {
            default:
                actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 2.2299898f);
                break;
            case 9:
                actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + -2.7052605f);
                break;
            }
            releaseHorizontalAnchors(actor);
            resetActorAction(actor, 0, 0);
            break;
        case 2:
            setActorAction(actor, 28);
            break;
        }
        break;
    case 6:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
        break;
    }
}
