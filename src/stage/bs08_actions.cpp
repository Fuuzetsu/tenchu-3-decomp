#include "arrow_fire.h"
#include "attack_selection.h"
#include "audio.h"
#include "enemy_behavior.h"
#include "item_actions.h"
#include "item_manager.h"
#include "player_camera.h"
#include "screen.h"

void playBs08Events(Actor *actor)
{
    int list;
    switch (actor->animation) {
    case 116: list = 8; break;
    case 118: list = 9; break;
    case 120: list = 10; break;
    case 121: list = 11; break;
    case 122: list = 12; break;
    case 123: list = 13; break;
    case 124: list = 14; break;
    case 125: list = 15; break;
    case 173: list = 16; break;
    case 175: list = 17; break;
    case 189: list = 18; break;
    default: return;
    }
    playFrameEvents(actor, actor->type->eventLists[list]);
}

int stepBs08Animation(Actor *actor, int release)
{
    int done = 0;
    playBs08Events(actor);
    if (actor->flags & AnimationEnded) {
        if (release && (actor->flags & AnchorsSet))
            releaseActorAnchors(actor);
        done = 1;
    }
    return done;
}

void bs08Grab(Actor *actor)
{
    playBs08Events(actor);
    standardEnemyGrab(actor);
}

void bs08DirectionalAttack(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 0x30;
        actor->combatFlags |= InhibitPatrolAction;
        playActorAnimation(actor, 0, 0);
        setJointAnchors(actor);
        actor->attack.animation = 121;
        actor->attack.startBlend = 0;
        actor->events = actor->type->eventLists[11];
        actor->landingBlend = 52;
    }
    stepCombo(actor);
    if (isPlayerActor(actor) && actor->lighting.frame >= 89 && actor->lighting.frame <= 97) {
        actor->flags &= ~32;
        if ((actor->recentButtons & ButtonA) && (actor->recentButtons & ButtonB)) {
            setAttachmentVisibility(&actor->lighting, 1, 0);
            endAttack(actor);
            setActorAction(actor, 57);
        }
    }
}

void bs08Attack59(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 0x30;
        actor->combatFlags |= InhibitPatrolAction;
        playActorAnimation(actor, 122, 0);
        setJointAnchors(actor);
        actor->events = actor->type->eventLists[12];
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->events);
        if (actor->lighting.frame == 136)
            spawnMaterialEffect(actor, &actor->position);
        if (actor->lighting.frame < 110)
            turnTowardTarget(actor);
        if (hitPlayerBody(actor)) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            setActorAnchors(actor, 0);
            playActorAnimation(actor, 123, 2);
            playModelChannel(&actor->lighting, 0, 4, 1);
            playModelChannel(&actor->lighting, 1, 3, 1);
            ++actor->phase;
            break;
        }
        if (actor->lighting.frame >= 134) {
            startArrowFire(&actor->lighting, 3, 1);
            ++actor->phase;
        }
        break;
    case 2:
        if (!stepBs08Animation(actor, 1))
            break;
        playModelChannel(&actor->lighting, 0, 1, 1);
        playModelChannel(&actor->lighting, 1, 2, 1);
        finishActorAction(actor, 53);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        actor->stateFlags &= ~0x100;
        actor->combatFlags &= ~InhibitPatrolAction;
        actor->flags &= ~0x30;
    }
}

void bs08Special(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->combatFlags |= InhibitPatrolAction;
        actor->flags |= 32;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        playActorAnimation(actor, 173, 8);
        actor->stanceTime = 0;
        ++actor->phase;
        break;
    case 1:
        if (!stepBs08Animation(actor, 0))
            break;
        playActorAnimation(actor, 174, 0);
        actor->stanceTime = 600;
        ++actor->phase;
    case 2:
        if (actor->pressedButtons & ButtonX) {
            playActorAnimation(actor, 124, 4);
            ++actor->phase;
        } else if (--actor->stanceTime < 0 || (actor->pressedButtons & ButtonB)) {
            playActorAnimation(actor, 175, 4);
            ++actor->phase;
        }
        break;
    case 3:
        if (stepBs08Animation(actor, 0))
            finishActorAction(actor, 54);
    }
}

#define RESTORE_BS08_VIEW()                          \
    controlLocks &= ~13;                             \
    if (!(gameFlags & SplitScreen)) {                \
        actor->stateFlags &= ~0x80000;               \
        restoreCameraSubject(0);                     \
    }

#define RESTORE_BS08_VOLUME()                        \
    if (actor->attack.musicLimited) {                \
        controlLocks &= ~16;                         \
        limitMusicVolume(0x3fff, 0x3fff);            \
        actor->attack.musicLimited = 0;              \
    }

void bs08ItemStance(Actor *actor)
{
    CollisionBody *contact = 0;
    int code, roll;
    Vec4 at;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->combatFlags |= InhibitPatrolAction;
        actor->flags |= 32;
        actor->attack.holdTime = 0;
        actor->attack.musicLimited = 0;
        if (actor->enemyId != 18) {
            actor->stateFlags |= 0x80000;
            if (!(gameFlags & SplitScreen))
                bindCameraSubject(0, actor, 49, 28);
            controlLocks |= 16;
            limitMusicVolume(1, 1);
            actor->attack.musicLimited = 1;
            controlLocks |= 13;
            switchEnemyBehavior(actor, 34, 18);
        }
        ++actor->phase;
        break;
    case 1:
        playActorAnimation(actor, 173, 8);
        playModelChannel(&actor->lighting, 0, 6, 1);
        playModelChannel(&actor->lighting, 1, 0, 1);
        ++actor->phase;
    case 2:
        turnTowardTarget(actor);
        if (!stepBs08Animation(actor, 0))
            break;
        playActorAnimation(actor, 174, 0);
        ++actor->phase;
    case 3:
        if (actor->targetDistance < 250) {
            if (!isPlayerActor(actor))
                actor->lighting.rotation.y = headingTo(&actor->enemyTarget->position, &actor->position);
            playActorAnimation(actor, 124, 4);
            playModelChannel(&actor->lighting, 0, 4, 1);
            playModelChannel(&actor->lighting, 1, 4, 1);
            RESTORE_BS08_VIEW();
            actor->phase = 30;
            break;
        }
        if (!stepBs08Animation(actor, 0))
            break;
        ++actor->attack.holdTime;
        if (actor->attack.holdTime == 1) {
            playActorAnimation(actor, 176, 0);
            actor->phase = 10;
        } else {
            if (actor->attack.holdTime >= 8) {
                playActorAnimation(actor, 175, 0);
                actor->phase = 50;
                break;
            }
            playActorAnimation(actor, 174, 0);
        }
        break;
    case 10:
        if (actor->lighting.frame > 158) {
            roll = randomBelow(100);
            if (roll > 80)
                code = 3;
            else if (roll > 45)
                code = 9;
            else if (roll > 35)
                code = 14;
            else
                code = 11;
            actor->interactionItem = spawnItem(actor, code, 0);
            ++actor->phase;
        }
        break;
    case 11:
        if (actor->lighting.frame > 180) {
            playActorVoice(actor, 22);
            ++actor->phase;
        }
    case 12:
        if (actor->lighting.frame > 195) {
            contact = actor->contact;
            RESTORE_BS08_VIEW();
            jointPosition(&at, &actor->lighting, 7);
            at.y = actor->position.y - 5;
            placeWorldItem(actor->interactionItem, &at);
            actor->interactionItem = 0;
            actor->phase = 3;
        }
        break;
    case 30:
        if (hitPlayerBody(actor)) {
            contact = actor->contact;
            if (!(gameFlags & SplitScreen))
                bindCameraSubject(0, actor, 49, 25);
            RESTORE_BS08_VOLUME();
            actor->phase = 50;
        }
    case 50:
        if (!stepBs08Animation(actor, 1))
            break;
        RESTORE_BS08_VOLUME();
        playModelChannel(&actor->lighting, 0, 1, 1);
        playModelChannel(&actor->lighting, 1, 2, 1);
        finishActorAction(actor, 54);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        actor->stateFlags &= ~0x80100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
    }
}
