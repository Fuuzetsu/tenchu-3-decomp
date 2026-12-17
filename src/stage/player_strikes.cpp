#include "attack_selection.h"
#include "attack_target.h"
#include "character.h"
#include "item_use.h"
#include "linkage.h"
#include "player_frame.h"
#include "revival.h"

DATA_SECTION ActorFrameEvent enemyAttack57Events[] = {
    {1, FrameVisibility, 1, 1}, {5, FrameEffect, 1, 2}, {10, FrameRandomSound, 1, 0},
    {18, FrameDamage, 7, 7}, {18, FrameBeginAttack, 1, 0x10000}, {22, FrameEffect, 1, 3},
    {22, FrameFootstep, 2, 0}, {25, FrameVisibility, 1, 0}, {25, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruRise[] = {
    {20, FrameVisibility, 1, 1}, {20, FrameDamage, 10, 10}, {20, FrameBeginAttack, 3, 0x10000},
    {22, FrameRandomSound, 2, 0}, {22, FrameEffect, 1, 2}, {22, FrameFootstep, 2, 0},
    {28, FrameEffect, 1, 2}, {30, FrameVoice, 17, 0}, {34, FrameEffect, 1, 3},
    {42, FrameEndAttack, 0, 0}, {42, FrameVisibility, 1, 0}, {65, FrameEffect, 1, 2},
    {65, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruHookRise[] = {
    {20, FrameVisibility, 1, 1}, {20, FrameDamage, 10, 10}, {20, FrameBeginAttack, 5, 0x10000},
    {22, FrameRandomSound, 2, 0}, {22, FrameEffect, 1, 2}, {22, FrameFootstep, 2, 0},
    {28, FrameEffect, 1, 2}, {30, FrameVoice, 17, 0}, {34, FrameEffect, 1, 3},
    {42, FrameEndAttack, 0, 0}, {42, FrameVisibility, 1, 0}, {65, FrameEffect, 1, 2},
    {65, FrameFootstep, 2, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameHookRise[] = {
    {15, FrameEffect, 4, 1}, {15, FrameFootstep, 6, 0}, {23, FrameVoice, 17, 0},
    {24, FrameDamage, 8, 8}, {24, FrameBeginAttack, 0x10005, 0x40000}, {30, FrameSound, 63, 0},
    {36, FrameEndAttack, 0, 0}, {81, FrameEffect, 1, 3}, {84, FrameFootstep, 2, 0},
    {88, FrameEffect, 1, 2}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameRise[] = {
    {15, FrameEffect, 4, 1}, {15, FrameFootstep, 6, 0}, {23, FrameVoice, 17, 0},
    {24, FrameDamage, 8, 8}, {24, FrameBeginAttack, 0x10003, 0x40000}, {30, FrameSound, 63, 0},
    {36, FrameEndAttack, 0, 0}, {81, FrameEffect, 1, 3}, {84, FrameFootstep, 2, 0},
    {88, FrameEffect, 1, 2}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruSlide[] = {
    {1, FrameVisibility, 1, 1}, {18, FrameEffect, 2, 3}, {18, FrameFootstep, 2, 0},
    {20, FrameEffect, 2, 2}, {23, FrameDamage, 10, 10}, {23, FrameBeginAttack, 1, 0x10000},
    {32, FrameRandomSound, 1, 0}, {34, FrameEffect, 2, 3}, {35, FrameVoice, 17, 0},
    {50, FrameEndAttack, 0, 0}, {50, FrameEffect, 2, 2}, {50, FrameFootstep, 2, 0},
    {60, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent weapon5Slide[] = {
    {10, FrameEffect, 2, 3}, {11, FrameFootstep, 2, 0}, {13, FrameEffect, 2, 2},
    {32, FrameEffect, 2, 3}, {33, FrameFootstep, 2, 0}, {35, FrameEffect, 2, 2},
    {36, FrameVisibility, 1, 1}, {39, FrameDamage, 20, 20}, {39, FrameBeginAttack, 80, 0x10000},
    {40, FrameVoice, 17, 0}, {41, FrameRandomSound, 5, 0}, {43, FrameEndAttack, 0, 0},
    {44, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent weapon5Special[] = {
    {1, FrameVisibility, 1, 1}, {5, FrameEffect, 1, 2}, {5, FrameFootstep, 2, 0},
    {20, FrameRandomSound, 5, 0}, {24, FrameDamage, 20, 50}, {24, FrameBeginAttack, 4, 0x10000},
    {25, FrameVoice, 17, 0}, {26, FrameEffect, 1, 3}, {26, FrameFootstep, 2, 0},
    {32, FrameVisibility, 1, 0}, {32, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruSpecial[] = {
    {1, FrameVisibility, 1, 1}, {5, FrameEffect, 1, 2}, {5, FrameFootstep, 2, 0},
    {20, FrameRandomSound, 1, 0}, {24, FrameDamage, 10, 10}, {24, FrameBeginAttack, 4, 0x10000},
    {25, FrameVoice, 17, 0}, {26, FrameEffect, 1, 3}, {26, FrameFootstep, 2, 0},
    {32, FrameVisibility, 1, 0}, {32, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameSpecial[] = {
    {1, FrameVisibility, 1, 1}, {5, FrameEffect, 1, 2}, {5, FrameFootstep, 2, 0},
    {20, FrameRandomSound, 1, 0}, {22, FrameVoice, 17, 0}, {24, FrameDamage, 10, 10},
    {24, FrameBeginAttack, 4, 0x10000}, {36, FrameVisibility, 1, 0}, {38, FrameEndAttack, 0, 0},
    {52, FrameEffect, 4, 1}, {52, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuSpecial[] = {
    {5, FrameEffect, 1, 2}, {5, FrameFootstep, 2, 0}, {25, FrameVoice, 17, 0},
    {26, FrameEffect, 1, 3}, {26, FrameFootstep, 2, 0}, {26, FrameDamage, 10, 10},
    {26, FrameBeginAttack, 0xc0004, 0xb0000}, {33, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruProne[] = {
    {25, FrameSound, 59, 0}, {28, FrameVisibility, 1, 1}, {28, FrameEffect, 1, 3},
    {28, FrameFootstep, 2, 0}, {30, FrameDamage, 10, 10}, {30, FrameBeginAttack, 9, 0x10000},
    {31, FrameEffect, 1, 2}, {40, FrameVisibility, 1, 0}, {40, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameProne[] = {
    {1, FrameEffect, 4, 0}, {1, FrameSound, 24, 0}, {29, FrameVoice, 17, 0},
    {30, FrameVisibility, 1, 1}, {35, FrameDamage, 10, 10}, {35, FrameBeginAttack, 9, 0x10000},
    {36, FrameSound, 59, 0}, {37, FrameEffect, 4, 1}, {37, FrameFootstep, 6, 0},
    {40, FrameVisibility, 1, 0}, {45, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuProne[] = {
    {38, FrameDamage, 10, 10}, {38, FrameBeginAttack, 0xa00009, 0x20000},
    {53, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void enemyAttack57(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->attack.animation = 113;
        if (actor->stateFlags & 2) {
            actor->attack.startBlend = 8;
            actor->stateFlags &= ~2;
        } else {
            actor->attack.startBlend = 0;
        }
        actor->events = enemyAttack57Events;
        actor->cameraMode = 0;
        actor->landingBlend = 51;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
    }
    stepCombo(actor);
}

void enemyAttack58(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        endAttack(actor);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        actor->attack.animation = 114;
        actor->attack.startBlend = 3;
        actor->landingBlend = 52;
        actor->events = rikimaruRise;
        setActorAnchors(actor, 0);
    }
    stepCombo(actor);
}

void slidingStrike(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flags |= AnchorsSet;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        actor->slideSpeed = 7;
        actor->attack.animation = 115;
        actor->attack.startBlend = 0;
        if (actor->type->character == Rikimaru && !useAlternatePlayerMoves(actor))
            actor->events = rikimaruSlide;
        else
            actor->events = actor->type->eventLists[7];
        actor->landingBlend = 53;
        break;
    case 1:
        actor->slideSpeed -= 0.1f;
        if (0.0f > actor->slideSpeed)
            actor->slideSpeed = FLOAT_COMPONENT(0.0f);
        if (actor->lighting.frame >= 30 && actor->lighting.frame <= 45)
            scaleActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed, 0.2f);
        if (isPlayerActor(actor) && actor->lighting.frame >= 39 &&
            actor->lighting.frame <= 50 && tryQueuedAttack58(actor))
            return;
    }
    stepCombo(actor);
    if (!actor->animation) {
        actor->flags &= ~0x50;
        releaseActorAnchors(actor);
    }
}

void slidingStrikeWithWeapon5(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        actor->attack.animation = 125;
        actor->attack.startBlend = 9;
        actor->landingBlend = 53;
        actor->events = weapon5Slide;
        actor->phaseFrame = 0;
        setActorAnchors(actor, 0);
        actor->slideSpeed = 15;
        break;
    case 1:
        if (actor->lighting.frame >= 2 && actor->lighting.frame <= 34) {
            scaleActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed, 0.2f);
            actor->slideSpeed *= 0.95f;
        }
    }
    stepCombo(actor);
}

void proneStrike(Actor *actor)
{
    ActorAnimation *motion;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        actor->attack.animation = 134;
        if (actor->stateFlags & 2) {
            actor->attack.startBlend = 9;
            actor->stateFlags &= ~2;
        } else if (!actor->animation) {
            actor->attack.startBlend = 0;
        } else {
            actor->attack.startBlend = 5;
        }
        motion = &actor->animations[134];
        switch (motion->modelId) {
        default:
            actor->events = rikimaruProne;
            break;
        case 6:
            actor->events = ayameProne;
            break;
        case 9:
            actor->events = tesshuProne;
            break;
        }
        actor->landingBlend = 54;
        actor->phaseFrame = 0;
    }
    stepCombo(actor);
}

void grappleFollowup(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 16;
        actor->flags |= 32;
        actor->lighting.motionFlags |= 1;
        releaseActorAnchors(actor);
        playActorAnimation(actor, 103, 6);
        actor->interactionItem = spawnItem(actor, 2, 6);
        turnToAim(actor);
        playActorSound(26, actor);
        actor->attack.hookTimer = 0;
        ++actor->phase;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 104, 0);
            ++actor->phase;
        }
        break;
    case 2:
        if (actor->lighting.frame >= 14) {
            playActorSound(25, actor);
            playActorSound(53, actor);
            releaseHeldItem(actor->interactionItem);
            ++actor->phase;
        }
        break;
    case 3:
        if (actor->lighting.frame >= 22) {
            playActorAnimation(actor, 207, 6);
            ++actor->phase;
        }
        break;
    case 4:
        if (grappleStatus(actor->interactionItem)) {
            playActorAnimation(actor, 204, 2);
            ++actor->phase;
        }
        break;
    case 5:
        if (actor->lighting.frame >= 20) {
            actor->flags &= ~32;
            actor->stateFlags &= ~2;
            if (actor->buttons & ButtonX) {
                if (actor->buttons & LeftTrigger) {
                    setActorAction(actor, 18);
                    break;
                }
                setActorAction(actor, 60);
                actor->stateFlags &= ~2;
                break;
            }
        }
        if (actor->flags & AnimationEnded) {
            actor->lighting.motionFlags &= ~1;
            finishActorAction(actor, 31);
        }
        break;
    }
}

void playerAttack58(Actor *actor)
{
    int i;
    ActorAnimation *anim;
    float angle;
    Actor *enemy;
    switch (actor->phase) {
    case 0:
        endAttack(actor);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        actor->attack.animation = 114;
        actor->attack.startBlend = 3;
        actor->attack.hookRequested = 0;
        actor->attack.hookSlot = 0;
        actor->landingBlend = 52;
        anim = &actor->animations[114];
        switch (anim->modelId) {
        default:
            actor->events = activeSkills[actor->playerIndex] & GrapplingHookCombo ?
                rikimaruHookRise : rikimaruRise;
            break;
        case 9:
            actor->events = upperStraightEvents;
            break;
        case 6:
            actor->events = activeSkills[actor->playerIndex] & GrapplingHookCombo ?
                ayameHookRise : ayameRise;
            break;
        }
        setActorAnchors(actor, 0);
        for (i = 0; i < 3; ++i)
            actor->attack.hookTargets[i] = 0;
    }
    if (!(actor->stateFlags & 0x200) && (activeSkills[actor->playerIndex] & GrapplingHookCombo)) {
        if (actor->lighting.frame <= 32) {
            if (actor->recentButtons & ButtonY)
                actor->attack.hookRequested = 1;
            if (actor->contact && actorDamageCategory(actor->contact->category)) {
                if (((Actor *)actor->contact)->type->character == 10)
                    return;
                actor->attack.hookTargets[actor->attack.hookSlot] = (Actor *)actor->contact;
                ++actor->attack.hookSlot;
                if (actor->attack.hookSlot >= 3)
                    actor->attack.hookSlot = 0;
            }
        } else if (actor->attack.hookRequested) {
            // Scan by slot, even if the last contact wrapped around to slot zero.
            for (i = 2; i >= 0; --i) {
                if (!actor->attack.hookTargets[i])
                    continue;
                enemy = actor->attack.hookTargets[i];
                if (enemy->stateFlags & 0x2000000) {
                    angle = relativeHitAngle(enemy->stagePosition.x - actor->stagePosition.x,
                                             enemy->stagePosition.z - actor->stagePosition.z,
                                             actor->lighting.rotation.y);
                    if (angle >= -1.0471976f && angle <= 1.0471976f) {
                        actor->turnGoal = headingTo(enemy->stagePosition.x, enemy->stagePosition.z,
                                                    actor->stagePosition.x, actor->stagePosition.z);
                        endAttack(actor);
                        setAttachmentVisibility(&actor->lighting, 1, 0);
                        actor->updateAction = grappleFollowup;
                        actor->phase = 0;
                        return;
                    }
                    actor->attack.hookTargets[i] = 0;
                }
            }
        }
    }
    stepCombo(actor);
}

void playerSpecial(Actor *actor)
{
    Actor *other;
    CollisionBody *body;
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        actor->attack.animation = 141;
        actor->attack.startBlend = actor->stateFlags & 2 ? 0 : actor->stateFlags & 16 ? 6 : 3;
        actor->stateFlags &= ~16;
        actor->landingBlend = 50;
        actor->phaseFrame = 0;
        aimPlayerAttack(actor);
        animation = &actor->animations[141];
        switch (animation->bank) {
        default:
            if (actor->attachment->id == 5)
                actor->events = weapon5Special;
            else
                actor->events = rikimaruSpecial;
            actor->attack.followFrame = 47;
            break;
        case 85:
            setJointAnchors(actor);
            actor->events = ayameSpecial;
            actor->attack.followFrame = 57;
            break;
        case 9:
            setJointAnchors(actor);
            actor->events = tesshuSpecial;
            actor->attack.followFrame = 45;
            break;
        }
        break;
    case 1:
        switch (actor->phaseFrame) {
        case 0:
            body = actor->contact;
            if (body) {
                if (actorDamageCategory(body->category) && ((Actor *)body)->type->character != 10) {
                    actor->attack.specialTarget = body;
                    actor->phaseFrame = 1;
                    break;
                }
                actor->phaseFrame = 4;
            }
            break;
        case 1:
            other = (Actor *)actor->attack.specialTarget;
            if (actor->lighting.frame >= actor->attack.followFrame && (other->stateFlags & 0x2000000)) {
                actor->stateFlags &= ~2;
                ++actor->phaseFrame;
            }
            break;
        case 2:
            actor->flags &= ~32;
            actor->stateFlags &= ~2;
            if (actor->buttons & ButtonX) {
                actor->lighting.rotation.y = headingXZ(actor->stagePosition.x - actor->attack.specialTarget->position.x,
                                                        actor->stagePosition.z - actor->attack.specialTarget->position.z);
                setActorAction(actor, 60);
                actor->phase = 0;
                actor->updateAction(actor);
                return;
            }
            break;
        }
        break;
    }
    stepCombo(actor);
    if (!actor->animation) {
        actor->stateFlags = 2;
        playActorAnimation(actor, 135, actor->type->actionBlends[actor->landingBlend].alternate);
        setActorAction(actor, 16);
    }
}
