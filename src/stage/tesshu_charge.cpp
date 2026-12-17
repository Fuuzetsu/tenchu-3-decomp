#include "actor_events.h"
#include "attack_target.h"
#include "charge.h"
#include "item_use.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION ActorFrameEvent tesshuQuickStrike[] = {
    {12, FrameSound, 65, 0}, {14, FrameEffect, 2, 3}, {14, FrameFootstep, 2, 0},
    {14, FrameSound, 57, 0}, {14, FrameVoice, 17, 0},
    {17, FrameBeginAttack, 0xac0001, 0x20000},
    {21, FrameShake, 1, 0}, {21, FrameVibrate, 100, 30}, {25, FrameEndAttack, 0, 0},
    {28, FrameEffect, 2, 2}, {28, FrameFootstep, 2, 0}, {29, FrameEffect, 2, 3},
    {-1, FrameEnd, ~0u, ~0u}
};

// The two longer charges have distinct event lists with the same contents.
#define CHARGED_STRIKE_EVENTS \
    {11, FrameBeginAttack, 0xac0010, 0x20000}, {12, FrameSound, 65, 0}, \
    {14, FrameEffect, 2, 3}, {14, FrameFootstep, 2, 0}, {14, FrameSound, 57, 0}, \
    {14, FrameVoice, 17, 0}, {18, FrameShake, 1, 0}, {18, FrameVibrate, 100, 30}, \
    {22, FrameEndAttack, 0, 0}, {26, FrameEffect, 2, 2}, {26, FrameFootstep, 2, 0}, \
    {44, FrameEffect, 2, 3}, {44, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}

DATA_SECTION ActorFrameEvent tesshuChargedStrike[] = {CHARGED_STRIKE_EVENTS};
DATA_SECTION ActorFrameEvent tesshuFullStrike[] = {CHARGED_STRIKE_EVENTS};

#define SLIDE_LIMIT (gameFlags & Timing50Hz ? 35.0f : 45.0f)

void tesshuChargeAction(Actor *actor)
{
    float speed, amount;
    int animation;
    switch (actor->phase) {
    case 0:
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 118, 2);
        if (actor->attack.target) {
            if (actor->attack.turn < 0)
                actor->postAction = turnAttackNegative;
            else
                actor->postAction = turnAttackPositive;
        }
        createCharge(actor->playerIndex);
        startActorDrop(actor);
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->lighting.motionFlags &= ~1;
        playActorAnimation(actor, 119, 2);
        actor->damage = 10;
        actor->attack.impactTime = 50;
        actor->chargeTime = 0;
        actor->slideSpeed = 12;
        ++actor->phase;
        actor->phaseFrame = 0;
    case 2:
        if (!(actor->buttons & ButtonX) || actor->phaseFrame >= 3) {
            switch (actor->phaseFrame) {
            case 0:
                animation = 120;
                actor->events = tesshuQuickStrike;
                break;
            case 1:
                animation = 121;
                actor->events = tesshuChargedStrike;
                break;
            default:
                animation = 121;
                actor->events = tesshuFullStrike;
            }
            playActorAnimation(actor, animation, 2);
            actor->impactTime = (short)truncateFloat(actor->attack.impactTime);
            actor->flags |= 0x200;
            aimPlayerAttack(actor);
            releaseCharge(actor->playerIndex);
            ++actor->phase;
            break;
        }
        speed = gameFlags & Timing50Hz ? 1.2f : 1.0f;
        // Reaching a threshold starts the next tier on the same update.
        switch (actor->phaseFrame) {
        case 0:
            if (actor->chargeTime < 15)
                break;
            actor->slideSpeed += 3;
            ++actor->phaseFrame;
        case 1:
            actor->slideSpeed += 0.5f * speed;
            actor->damage += (1.0f / 3) * speed;
            actor->attack.impactTime += 0.5f * speed;
            if (actor->chargeTime < 60)
                break;
            ++actor->phaseFrame;
        case 2:
            actor->slideSpeed += 0.5f * speed;
            actor->damage += 0.5f * speed;
            actor->attack.impactTime += 0.5f * speed;
            if (actor->chargeTime < 180)
                break;
            actor->damage += 20;
            actor->attack.impactTime += 20;
            ++actor->phaseFrame;
        case 3:
            return;
        }
        actor->chargeTime += speed;
        break;
    case 3:
        playFrameEvents(actor, actor->events);
        if (actor->lighting.frame >= 10 && actor->lighting.frame <= 19) {
            amount = actor->slideSpeed > SLIDE_LIMIT ? SLIDE_LIMIT : actor->slideSpeed;
            scaleActorMovement(actor, actor->lighting.rotation.y, amount, 0.2f);
            actor->slideSpeed *= 0.7f;
        }
        if (!(actor->stateFlags & 0x200)) {
            if (!actor->phaseFrame && actor->lighting.frame >= 23 && actor->lighting.frame <= 26 &&
                tryQueuedAttack58(actor))
                break;
            if (isPlayerActor(actor))
                checkAttackContact(actor);
        }
        switch (stepJumpDrop(actor, 10, 0.2f)) {
        case 1:
            finishActorDrop(actor);
            releaseHorizontalAnchors(actor);
            resetActorAction(actor, actor->attack.blend, actor->attack.blend);
            break;
        case 2:
            setActorAction(actor, 28);
        }
    }
}
