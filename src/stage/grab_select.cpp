#include "actor_contact.h"
#include "effect_surface.h"
#include "enemy.h"
#include "revival.h"

#define UNGRABBABLE_MODELS                        \
    case 13: case 14: case 18: case 19: case 27: \
    case 41: case 43: case 47: case 48: case 49: \
    case 50: case 55: case 56: case 58: case 66

int grabStandingActor(Actor *actor, CollisionBody **bodies, int count)
{
    struct {
        Actor *held, *holder;
        float limit;
        Actor *candidate;
        float reach;
        CollisionBody *body;
        float z;
        int sightMode;
        float distance, angle;
        Actor *attacker, *target;
        int reversible;
        int index;
        float x, height;
    } s;
    s.reversible = 0;
    s.reach = actor->radius + actor->type->grabReach;
    s.sightMode = actor->type->appearance != 5 && actor->type->appearance != 6 ? 1 : 5;
    for (s.index = 0; s.index < count; ++s.index) {
        s.body = bodies[s.index];
        if (!s.body)
            continue;
        if (!actorDamageCategory(s.body->category))
            continue;
        s.candidate = (Actor *)s.body;
        switch (s.candidate->lighting.modelId) {
        UNGRABBABLE_MODELS:
            continue;
        case 21: case 69: case 70: case 78: case 79:
            s.reversible = 0;
            break;
        default:
            s.reversible = grabCanBeReversed(actor) ? 1 : 0;
        }
        if (cannotGrab(s.candidate))
            continue;
        s.height = actor->position.y - s.body->position.y;
        if (s.height < -20 || s.height > 20)
            continue;
        s.x = s.body->position.x - actor->position.x;
        s.z = s.body->position.z - actor->position.z;
        s.distance = s.x * s.x + s.z * s.z;
        s.limit = s.reach + s.body->radius;
        s.limit *= s.limit;
        if (s.distance > s.limit)
            continue;
        s.angle = turnHeading(s.candidate->lighting.rotation.y, -actor->lighting.rotation.y);
        if (!(s.angle <= -2.0943952f || s.angle >= 2.0943952f))
            continue;
        s.angle = relativeHitAngle(s.x, s.z, actor->lighting.rotation.y);
        if (!(s.angle >= -1.0471976f && s.angle <= 1.0471976f))
            continue;
        if (actorSightBlocked(actor, s.candidate, s.sightMode))
            continue;
        if (isPlayerActor(actor)) {
            if (playerActors[0] == s.body || playerActors[1] == s.body ||
                randomBelow(100) < 70 || !s.reversible) {
                s.attacker = actor;
                s.target = s.candidate;
                if (onlineSessionActive() && isPlayerActor(s.candidate))
                    displayActorHealth(actor, s.candidate, 1, actorEffect(actor) ? 1 : 0);
            } else {
                s.attacker = s.candidate;
                s.target = actor;
            }
        } else {
            s.attacker = actor;
            s.target = s.candidate;
            actor->previousHealth = actor->health;
            displayActorHealth(actor, s.candidate, 1, actorEffect(actor) ? 1 : 0);
        }
        s.holder = s.attacker;
        s.held = s.target;
        setActorBehavior(s.holder, 6);
        setActorAction(s.holder, 76);
        s.holder->grabPartner = s.target;
        s.holder->combatFlags |= 64;
        s.holder->stateFlags = 0x4000000;
        s.holder->flags &= ~0x400;
        s.holder->flags &= ~64;
        endAttack(s.holder);
        if (s.holder->lighting.modelId != 15)
            setAttachmentVisibility(&s.holder->lighting, 1, 0);
        beginGrabbedAction(s.held, s.attacker);
        actor->shotSubject = s.target;
        actor->shotTarget = s.attacker;
        s.candidate->shotSubject = s.target;
        s.candidate->shotTarget = s.attacker;
        if (isPlayerActor(s.held))
            s.held->whiteButtonLatched = 0;
        return 1;
    }
    return 0;
}

int grabFallenActor(Actor *actor, Actor **bodies, int count, float *squared)
{
    struct {
        Actor *owner, *dragged, *held, *holder;
        int ground;
        Actor *candidate;
        CollisionBody *body;
        int sightMode;
        Vec4 normal;
        float floor;
        Actor *attacker, *target;
        float limit;
        int index;
        float height;
    } s;
    Actor *source;
    s.sightMode = 1;
    s.attacker = s.target = 0;
    s.limit = 10000;
    for (s.index = 0; s.index < count; ++s.index) {
        s.body = bodies[s.index];
        if (!s.body)
            continue;
        if (!actorDamageCategory(s.body->category))
            continue;
        s.candidate = (Actor *)s.body;
        switch (s.candidate->lighting.modelId) {
        UNGRABBABLE_MODELS:
            continue;
        }
        if (s.candidate->combatFlags & OutsideActiveArea)
            continue;
        if (!(s.candidate->stateFlags & 0x8000))
            continue;
        if (s.candidate->phaseFrame != 100)
            continue;
        if (s.candidate->lighting.renderFlags & 0x800)
            continue;
        s.height = actor->position.y - s.body->position.y;
        if (s.height < -20 || s.height > 20)
            continue;
        s.ground = traceEffectGround(&s.floor, actor->position.x, actor->position.y, actor->position.z, &s.normal);
        if (s.normal.y < 0.99f)
            continue;
        if (actorSightBlocked(actor, s.candidate, s.sightMode))
            continue;
        // The threshold is never reduced, so the last qualifying actor wins.
        if (squared[s.index] < s.limit) {
            s.attacker = actor;
            s.target = s.candidate;
        }
    }
    if (s.attacker && s.target) {
        s.holder = s.attacker;
        s.held = s.target;
        setActorBehavior(s.holder, 6);
        setActorAction(s.holder, 100);
        s.holder->grabPartner = s.target;
        s.holder->combatFlags |= 64;
        s.holder->stateFlags = 0x4000000;
        s.holder->flags &= ~0x400;
        s.holder->flags &= ~64;
        endAttack(s.holder);
        s.dragged = s.held;
        source = s.attacker;
        s.owner = source;
        s.dragged->updateAction = s.owner->type->actions[101];
        s.dragged->previousAction = s.dragged->action;
        s.dragged->action = 101;
        s.dragged->phase = 0;
        s.dragged->phaseFrame = 0;
        s.dragged->sharedAnimations = s.owner->animations;
        s.dragged->grabPartner = source;
        s.dragged->shotTarget = source;
        s.dragged->lastAttacker = source;
        setActorBehavior(s.dragged, 6);
        actor->shotSubject = s.target;
        actor->shotTarget = s.attacker;
        // The retail callback writes the final candidate even if it failed a later check.
        s.candidate->shotSubject = s.target;
        s.candidate->shotTarget = s.attacker;
        return 1;
    }
    return 0;
}
