#include "actor_events.h"
#include "actor_fall.h"
#include "attack_selection.h"
#include "camera_control.h"
#include "enemy.h"
#include "item_use.h"
#include "linkage.h"
#include "math_api.h"

DATA_SECTION ActorFrameEvent airStrikeEvents[] = {
    {8, FrameVoice, 17, 0}, {10, FrameRandomSound, 1, 0}, {12, FrameDamage, 10, 10},
    {12, FrameBeginAttack, 9, 0x10000}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent heavyAirStrikeEvents[] = {
    {8, FrameVoice, 17, 0}, {10, FrameRandomSound, 5, 0}, {12, FrameDamage, 18, 30},
    {12, FrameBeginAttack, 73, 0x10000}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent doubleAirStrikeEvents[] = {
    {9, FrameVoice, 16, 0}, {9, FrameModelEffect, 1, 0}, {11, FrameSound, 63, 0},
    {11, FrameDamage, 15, 20}, {11, FrameBeginAttack, 0xa10001, 0xc0000},
    {17, FrameModelEffect, 0, 0}, {17, FrameSound, 63, 0}, {17, FrameDamage, 25, 30},
    {17, FrameBeginAttack, 0xa10001, 0x40000}, {18, FrameModelEffect, 0, 1},
    {32, FrameModelEffect, 0, 0}, {34, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent tesshuAirStrikeEvents[] = {
    {8, FrameVoice, 17, 0}, {10, FrameRandomSound, 1, 0}, {12, FrameDamage, 10, 10},
    {12, FrameBeginAttack, 0xa10009, 0x40000}, {-1, FrameEnd, ~0u, ~0u}
};

void airAttack(Actor *actor)
{
    int anim;
    ActorJump *air = &actor->jump;
    int index = 0; // Retail initializes this local and leaves the jump pointer unused.
    Vec4 body, joint;
    switch (actor->phase) {
    case 0:
        if (actor->flags & 0x400000)
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        actor->lighting.rotation.x = 0;
        actor->stateFlags |= 0x100;
        actor->flags |= 0x100180;
        actor->flags &= ~0x60100;
        actor->lighting.motionFlags |= 1;
        anim = 105;
        switch (actor->type->appearance) {
        default:
            actor->events = airStrikeEvents;
            break;
        case 0: case 1: case 2:
            if (actor->attachment->id == 5) {
                anim = 127;
                actor->events = heavyAirStrikeEvents;
            } else {
                actor->events = airStrikeEvents;
            }
            break;
        case 5: case 6: case 7: case 30: case 37: case 51: case 52: case 103:
            actor->events = airStrikeEvents;
            break;
        case 8: case 9: case 10: case 11:
            actor->events = tesshuAirStrikeEvents;
            break;
        case 16: case 17:
            actor->events = doubleAirStrikeEvents;
            break;
        case 59: case 60:
            actor->events = actor->type->eventLists[13];
            actor->lighting.motionFlags &= ~1;
            break;
        case 36: case 38: case 39:
            actor->events = actor->type->eventLists[16];
            break;
        case 102:
            actor->events = actor->type->eventLists[12];
            break;
        }
        playActorAnimation(actor, anim, 0);
        if (actor->lighting.modelId == 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        vectorToApi((ApiVector3 *)&actor->lighting.position, &actor->stagePosition);
        if (actor->previousAction != 22) {
            jointPosition(&joint, &actor->lighting, 1);
            jointPosition(&body, &actor->lighting, 0);
            actor->lighting.position.y -= body.y - joint.y;
            correctActorCeiling(actor, &actor->lighting.position, 1);
        }
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.motionFrame >= 5) {
            setAttachmentVisibility(&actor->lighting, 1, 1);
            actor->phase = 2;
        }
    case 2:
        if (!(actor->flags & AnimationEnded))
            clearActorCeiling(actor);
        playFrameEvents(actor, actor->events);
        if (actor->flags & ActorLanded) {
            shakeCamera(-1, 1, 0, &actor->lighting.position);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->stateFlags &= ~0x200;
            actor->flags &= ~0x60100;
            anim = 106;
            // Ensure a short jump can still hit on the landing frame.
            switch (actor->type->appearance) {
            case 0: case 1: case 2:
                if (actor->attachment->id == 5) {
                    anim = 128;
                    if (!(actor->flags & AttackActive))
                        beginAttack(actor, 10, 73, 0x10000, 30);
                } else {
                    if (!(actor->flags & AttackActive))
                        beginAttack(actor, 10, 0, 0x10000, 10);
                }
                break;
            case 3: case 5: case 6: case 7: case 15: case 20: case 23: case 25:
            case 30: case 31: case 36: case 37: case 38: case 39:
                if (!(actor->flags & AttackActive))
                    beginAttack(actor, 10, 9, 0x10000, 10);
                break;
            }
            actor->lighting.position.y = actor->landingPosition.y;
            playActorAnimation(actor, anim, 5);
            actor->phase = 3;
            actor->lighting.motionFlags &= ~1;
            actor->preAction = actor->postAction = idleActor;
            if (actor->anchorB.y - actor->lighting.position.y < -180.0f)
                actor->events = longFallEvents;
            else
                actor->events = landingEvents;
        }
        break;
    case 3:
        if (!(actor->flags & AnimationBlending)) {
            endAttack(actor);
            ++actor->phase;
        }
    case 4:
        switch (actor->lighting.modelId) {
        case 15:
            if (actor->lighting.motionFrame >= 51)
                setAttachmentVisibility(&actor->lighting, 0, 0);
            break;
        case 17:
            setModelEffect(&actor->lighting, 0, 0);
            break;
        }
        playFrameEvents(actor, actor->events);
        if (actor->flags & AnimationEnded) {
            actor->flags &= ~0x80;
            finishActorAction(actor, 8);
        }
        break;
    }
}
