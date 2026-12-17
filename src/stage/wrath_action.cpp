#include "item_use.h"
#include "body_list.h"
#include "defeat.h"
#include "revival.h"
#include "attack_selection.h"
#include "enemy.h"
#include "linkage.h"
#include "player_camera.h"
#include "replay_effects.h"
#include "screen.h"
#include "stealth.h"

DATA_SECTION ActorFrameEvent wrathPrayerEvents[] = {
    {15, FrameSound, 58, 0}, {40, FrameSound, 0xc65, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent wrathDashEvents[] = {
    {1, FrameSound, 29, 0}, {2, FrameVisibility, 1, 1}, {3, FrameDamage, 1000, 1000},
    {3, FrameBeginAttack, 705, 0x10000}, {14, FrameSound, 65, 0}, {14, FrameVoice, 17, 0},
    {15, FrameSound, 57, 0}, {26, FrameEndAttack, 0, 0}, {26, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent wrathBindEvents[] = {
    {1, FrameSound, 49, 0}, {1, FrameBlendEyes, 7, 10}, {1, FrameBlendMouth, 1, 10},
    {1, FrameVoice, 9, 0}, {74, FrameSound, 3, 0}, {74, FrameVoice, 8, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent wrathFallEvents[] = {
    {22, FrameSound, 30, 0}, {25, FrameSound, 59, 0}, {25, FrameVoice, 9, 0},
    {25, FrameSound, 59, 0}, {29, FrameEffect, 5, 5}, {161, FrameSound, 58, 0},
    {165, FrameSound, 29, 0}, {165, FrameSound, 75, 0}, {170, FrameVoice, 14, 0},
    {190, FrameFootstep, 8, 0}, {250, FrameEffect, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

#define DASH_LIMIT (gameFlags & Timing50Hz ? 35.0f : 45.0f)

void wrathPrayer(Actor *actor)
{
    float speed;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x100;
        actor->cameraMode = 0;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 130, 2);
        createRfsPrayer(&actor->lighting, &actor->action);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, wrathPrayerEvents);
        if (actor->flags & AnimationEnded) {
            releaseActorAnchors(actor);
            setActorAnchors(actor, 0);
            playActorAnimation(actor, 131, 0);
            actor->previousHealth = actor->health;
            actor->health = 1.0f;
            if (isPlayerActor(actor)) {
                healthAfterChange[actor->playerIndex] = actor->health;
                healthBeforeChange[actor->playerIndex] = actor->previousHealth;
            }
            actor->speedDecay = 33.0f;
            actor->slideSpeed = 0.98f;
            ++actor->phase;
        }
        break;
    case 2:
        if (actor->lighting.frame >= 10) {
            createRfsDash(&actor->lighting);
            ++actor->phase;
        }
        // The dash can move on the same frame as the effect.
    case 3:
        if (actor->lighting.frame >= 10 && actor->lighting.frame <= 20) {
            speed = actor->speedDecay > DASH_LIMIT ? DASH_LIMIT : actor->speedDecay;
            addActorMovement(actor, actor->lighting.rotation.y, speed);
            actor->speedDecay *= actor->slideSpeed;
        }
        playFrameEvents(actor, wrathDashEvents);
        if (actor->flags & AnimationEnded) {
            releaseActorAnchors(actor);
            resetActorAction(actor, 0, 0);
        }
        break;
    }
}

void wrathCharge(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 49;
        actor->shotId = 11;
        actor->stateFlags = 64;
        setActorBehavior(actor, 6);
        actor->lighting.viewDetail[1] = 0;
        actor->lighting.viewDetail[0] = 0;
        actor->lighting.position.x = actor->shotSubject->position.x;
        actor->lighting.position.z = actor->shotSubject->position.z;
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
        actor->flags |= 0x400020;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 171, 0);
        endAttack(actor);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        actor->combatFlags |= 64;
        actor->lighting.motionFlags &= ~1;
        actor->appearanceTimer = 0;
        pairActors(actor, actor->shotSubject);
        ++actor->phase;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            createRfsCharge(&actor->lighting);
            playActorAnimation(actor, 172, 0);
            actor->wrathTimer = gameFlags & Timing50Hz ? 100 : 120;
            playActorSound(51, actor);
            ++actor->phase;
        }
        break;
    case 2:
        if (actor->wrathTimer == (gameFlags & Timing50Hz ? 50 : 60))
            playActorSound(51, actor);
        if (--actor->wrathTimer < 0) {
            actor->lighting.motionFlags |= 1;
            playActorAnimation(actor, 98, 0);
            unpairActors(actor);
            refreshPlayerCamera(actor->playerIndex);
            actor->shotId = 12;
            actor->flags &= ~0x400000;
            ++actor->phase;
        }
        break;
    case 3:
        if (actor->flags & AnimationEnded) {
            actor->wrathTimer = gameFlags & Timing50Hz ? 50 : 60;
            ++actor->phase;
        }
        break;
    case 4:
        if (--actor->wrathTimer < 0) {
            actor->combatFlags &= ~64;
            releaseActorAnchors(actor);
            resetActorAction(actor, 16, 16);
        }
        break;
    }
}

void wrathVictim(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->stateFlags = 0x80000;
        actor->combatFlags |= 0x30000;
        actor->targetDistance = 10000000.0f;
        actor->lighting.frame = 0;
        actor->combatFlags |= 64;
        actor->lighting.rotation.y = wrapAngle(actor->shotTarget->rotation.y + 3.1415927f);
        clearActorEffect(actor);
        if (actor->flags & AnchorsSet)
            releaseHorizontalAnchors(actor);
        actor->movement.y = actor->shotTarget->position.y - actor->lighting.position.y;
        actor->lighting.motionFlags &= ~1;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 99, 0);
        startActorDrop(actor);
        actor->releasePhase = 0;
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, wrathBindEvents);
        if (actor->flags & AnimationEnded) {
            actor->lighting.motionFlags &= ~1;
            playSharedAnimation(actor, 100, 0);
            actor->wrathTimer = gameFlags & Timing50Hz ? 100 : 120;
            ++actor->phase;
        }
        break;
    case 2:
        if (--actor->wrathTimer < 0) {
            actor->lighting.motionFlags |= 1;
            playSharedAnimation(actor, 101, 0);
            ++actor->phase;
        }
        break;
    case 3:
        if (actor->lighting.frame >= 165) {
            createWrathOfHeaven(&actor->lighting, 0, 0);
            ++actor->phase;
        }
        // Continue to test the landing while waiting for the flash.
    case 4:
        playFrameEvents(actor, wrathFallEvents);
        if (!stepActorDrop(actor, 0.77f, 0.2f))
            break;
        finishActorDrop(actor);
        actor->lighting.viewDetail[1] = 1;
        actor->lighting.viewDetail[0] = 1;
        damageActor(actor, 2000, actor->shotTarget, 16);
        if (isPlayerActor(actor)) {
            healthAfterChange[actor->playerIndex] = actor->health;
            healthBeforeChange[actor->playerIndex] = actor->previousHealth;
            if (onlineSessionActive() && actor->lastAttacker && isPlayerActor(actor->lastAttacker))
                displayActorHealth(actor, actor->lastAttacker, 1, actorEffect(actor) ? 1 : 0);
        } else {
            displayActorHealth(actor, actor->lastAttacker, 1, actorEffect(actor) ? 1 : 0);
        }
        actor->phase = 5;
    case 5:
        actor->combatFlags &= ~64;
        if (1.0f > actor->health) {
            actor->stateFlags = 0x80;
            setActorAction(actor, 24);
        } else {
            actor->stateFlags = 0x801000;
            releaseActorAnchors(actor);
            actor->impact.downAnimation = 43;
            actor->impact.getUpAnimation = 44;
            actor->impact.knockedDown = 1;
            actor->impact.drift = 0;
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 0.43633232f);
            playActorAnimation(actor, actor->impact.downAnimation, 0);
            actor->wrathTimer = gameFlags & Timing50Hz ? 50 : 60;
            actor->phaseFrame = 0;
            actor->phase = 6;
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

DATA_SECTION ActorFrameEvent ayameDashEvents[] = {
    {1, FrameSound, 29, 0}, {2, FrameVisibility, 1, 1}, {3, FrameDamage, 89, 89},
    {3, FrameBeginAttack, 706, 0x10000}, {14, FrameSound, 65, 0}, {14, FrameVoice, 17, 0},
    {15, FrameSound, 57, 0}, {26, FrameEndAttack, 0, 0}, {26, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

// Stop at the first eligible body in the list, regardless of whether
// another actor is closer to Ayame.
Actor *findAyameDashTarget(Actor *actor)
{
    float combined;
    Actor *enemy;
    float radius;
    CollisionBody *body = 0;
    float toZ, distance;
    CollisionBody **list;
    Actor *valid = 0;
    int i;
    float x;
    int count;
    count = actorBodyCount;
    list = actorBodies;
    radius = actor->radius + 500.0f;
    for (i = 0; i < count; ++i) {
        body = list[i];
        if (!body)
            continue;
        if (!(body->category >= 1000 && body->category < 10000) &&
            !(body->category >= 1 && body->category <= 4))
            continue;
        enemy = (Actor *)body;
        if (enemy->stateFlags & 0x889480)
            continue;
        if (enemy->flags & ActorInEvent)
            continue;
        if (absoluteValue(body->position.y - actor->position.y) > 200.0f)
            continue;
        x = body->position.x - actor->position.x;
        toZ = body->position.z - actor->position.z;
        distance = x * x + toZ * toZ;
        combined = radius + body->radius;
        combined *= combined;
        if (distance > combined)
            continue;
        valid = enemy;
        break;
    }
    return valid;
}

void ayameWrath(Actor *actor)
{
    float speed;
    Actor *target;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x100;
        actor->cameraMode = 0;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 130, 2);
        createAfsPrayer(&actor->lighting, &actor->action);
        actor->shotSubject = 0;
        actor->dashCount = 0;
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, ayamePrayerEvents);
        if (actor->flags & AnimationEnded) {
            actor->previousHealth = actor->health;
            actor->health = 1.0f;
            if (isPlayerActor(actor)) {
                healthAfterChange[actor->playerIndex] = actor->health;
                healthBeforeChange[actor->playerIndex] = actor->previousHealth;
            } else {
                displayActorHealth(actor, actor->lastAttacker, 1, actorEffect(actor) ? 1 : 0);
            }
            createRfsDash(&actor->lighting);
            playActorAnimation(actor, 131, 0);
            actor->combatFlags |= 64;
            actor->speedDecay = 80;
            actor->slideSpeed = 0.82f;
            actor->phaseFrame = 0;
            actor->phase = 3;
        }
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 131, 0);
            actor->combatFlags |= 64;
            createRfsDash(&actor->lighting);
            actor->speedDecay = 80;
            actor->slideSpeed = 0.82f;
            actor->phaseFrame = 0;
            ++actor->phase;
        }
        break;
    case 3:
        if (actor->lighting.frame >= 10 && actor->lighting.frame <= 20) {
            speed = actor->speedDecay > DASH_LIMIT ? DASH_LIMIT : actor->speedDecay;
            addActorMovement(actor, actor->lighting.rotation.y, speed);
            actor->speedDecay *= actor->slideSpeed;
        }
        if (actor->contact && actorDamageCategory(actor->contact->category) &&
            !(((Actor *)actor->contact)->stateFlags & 0x80000))
            actor->phaseFrame = 1;
        playFrameEvents(actor, ayameDashEvents);
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 171, 0);
            actor->enemyTarget = 0;
            ++actor->dashCount;
            if (actor->dashCount < 5 && actor->phaseFrame) {
                target = findAyameDashTarget(actor);
                if (target) {
                    actor->enemyTarget = target;
                    actor->lighting.rotation.y = headingXZ(actor->stagePosition.x - actor->enemyTarget->position.x,
                                                            actor->stagePosition.z - actor->enemyTarget->position.z);
                }
            }
            if (actor->enemyTarget) {
                actor->phase = 2;
                actor->phaseFrame = 0;
            } else {
                actor->phase = actor->shotSubject ? 5 : 4;
            }
            endAttack(actor);
            setAttachmentVisibility(&actor->lighting, 1, 0);
        }
        break;
    case 4:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 172, 0);
            actor->phase = 7;
        }
        break;
    case 5:
        if (actor->flags & AnimationEnded) {
            actor->cameraMode = 49;
            actor->shotId = 12;
            playActorAnimation(actor, 98, 0);
            actor->lighting.motionFlags |= 1;
            actor->chargeTime = 60;
            ++actor->phase;
        }
        break;
    case 6:
        actor->chargeTime -= 1.0f;
        if (0.0f > actor->chargeTime) {
            playActorAnimation(actor, 172, 0);
            actor->combatFlags &= ~64;
            actor->lighting.motionFlags &= ~1;
            ++actor->phase;
        }
        break;
    case 7:
        if (actor->flags & AnimationEnded) {
            releaseActorAnchors(actor);
            resetActorAction(actor, 0, 0);
        }
        break;
    }
}

int ayameWrathReleased(Actor *actor)
{
    Actor *attacker = actor->shotTarget;
    if (attacker->action != 57 || attacker->animation == 98)
        return 1;
    return 0;
}

void ayameWrathVictim(Actor *actor)
{
    Vec4 direction;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x80000;
        actor->combatFlags |= 0x30000;
        actor->combatFlags |= 64;
        actor->flags |= ActorInEvent;
        clearActorEffect(actor);
        if (actor->flags & AnchorsSet)
            releaseHorizontalAnchors(actor);
        actor->lighting.motionFlags |= 1;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 99, 4);
        startActorDrop(actor);
        actor->releasePhase = 0;
        ++actor->phase;
        playActorVoice(actor, 8);
        playActorSound(soundGroups[0][randomInt() & 3], actor);
        break;
    case 1:
        if (ayameWrathReleased(actor)) {
            createWrathOfHeaven(&actor->lighting, 1, 0);
            playSharedAnimation(actor, 100, 0);
            applyActorDamage(actor, 2000, actor->shotTarget, 16);
            if (isPlayerActor(actor)) {
                healthAfterChange[actor->playerIndex] = actor->health;
                healthBeforeChange[actor->playerIndex] = actor->previousHealth;
                if (onlineSessionActive() && actor->lastAttacker && isPlayerActor(actor->lastAttacker))
                    displayActorHealth(actor, actor->lastAttacker, 1, actorEffect(actor) ? 1 : 0);
            } else {
                displayActorHealth(actor, actor->lastAttacker, 1, actorEffect(actor) ? 1 : 0);
            }
            direction.x = direction.y = direction.w = 0.0f;
            direction.z = 1.0f;
            createCutEffect(actor, &actor->lighting, 10, &direction, 1);
            playActorSound(1, actor);
            playActorVoice(actor, 12);
            startActorDrop(actor);
            actor->combatFlags &= ~64;
            ++actor->phase;
        }
        break;
    case 2:
        playFrameEvents(actor, defeat48Events);
        if (stepActorDrop(actor, 0.77f, 0.2f)) {
            finishActorDrop(actor);
            if (1.0f > actor->health) {
                setActorAction(actor, 24);
                actor->stateFlags = 0x80;
            } else {
                actor->stateFlags = 0x801000;
                releaseHorizontalAnchors(actor);
                actor->impact.downAnimation = 43;
                actor->impact.getUpAnimation = 44;
                actor->impact.knockedDown = 1;
                actor->impact.drift = 0;
                actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 0.43633232f);
                playActorAnimation(actor, actor->impact.downAnimation, 0);
                actor->wrathTimer = gameFlags & Timing50Hz ? 50 : 60;
                actor->phaseFrame = 0;
                actor->phase = 3;
            }
        }
        break;
    case 3:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
        break;
    }
}
