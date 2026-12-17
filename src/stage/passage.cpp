#include "player_frame.h"
#include "actor_events.h"
#include "body_list.h"
#include "camera_control.h"
#include "enemy.h"
#include "equipment.h"
#include "item_actions.h"
#include "item_use.h"
#include "revival.h"
#include "screen.h"
#include "stage_control.h"
#include "view.h"
#include "player_pad.inl"

int choosePassageExit(Actor *actor)
{
    float angles[4];
    int slot;
    float heading[4];
    angles[0] = 0;
    angles[1] = 3.1415927f;
    angles[2] = 1.5707964f;
    angles[3] = -1.5707964f;
    heading[0] = 1.5707964f;
    heading[1] = -1.5707964f;
    heading[2] = 0;
    heading[3] = 3.1415927f;
    switch (currentStage) {
    case 0: case 1: case 2: case 3: case 4: case 6: case 16: case 17: case 28: case 29:
        slot = inStageBox();
        switch (slot) {
        case 1:
            break;
        case 2: case 3: case 4: case 5:
            if (slot >= 2) {
                actor->passage.heading = heading[slot - 2];
                actor->passage.speed = 2;
                return 1;
            }
            break;
        default:
            actor->passage.heading = actor->lighting.rotation.y;
            actor->passage.speed = 0;
            return 1;
        }
        break;
    }
    return 0;
}

Actor *passageGuard(Actor *actor)
{
    int i;
    Actor *candidate = 0;
    Actor *enemy = 0;
    float range, range2;
    if (stageActors.alertLevel != 8)
        return 0;
    range = 250010;
    for (i = 0; i < actorBodyCount; ++i) {
        candidate = (Actor *)actorBodies[i];
        if (!candidate)
            continue;
        switch (candidate->category) {
        default:
            continue;
        case 1: case 2: case 3: case 4:
        case 1000: case 1100: case 1200: case 1300: case 1400:
        case 3000: case 3100: case 3200: case 3300:
        case 9000: case 9100: case 9200:
            break;
        }
        if (candidate->alertState != 8)
            continue;
        if (candidate->health < 1)
            continue;
        if (absoluteValue(candidate->stagePosition.y - actor->stagePosition.y) > 400)
            continue;
        range2 = horizontalDistanceSquared(&actor->position, &candidate->position);
        if (range2 > 250000)
            continue;
        // Retail leaves the comparison range fixed, so the last eligible guard wins.
        if (range2 < range)
            enemy = candidate;
    }
    return enemy;
}

void playPassageSounds(Actor *actor)
{
    PassageMotion *passage = &actor->passage;
    passage->elapsed += gameFlags & Timing50Hz ? 1.2f : 1.0f;
    switch (passage->soundIndex) {
    case 0:
        if (passage->elapsed > 16) {
            playActorSound(40, actor);
            ++passage->soundIndex;
        }
        break;
    case 1:
        if (passage->elapsed > 26) {
            playActorSound(40, actor);
            ++passage->soundIndex;
        }
        break;
    case 2:
        if (passage->elapsed > 32) {
            playActorSound(40, actor);
            ++passage->soundIndex;
        }
        break;
    }
}

void crawlPassage(Actor *actor)
{
    PassageMotion *crawl = &actor->passage;
    float heading;
    switch (actor->phase) {
    case 0:
        playActorAnimation(actor, 205, 0);
        actor->lighting.motionFlags |= 1;
        actor->flags |= 32;
        actor->flags &= ~0x410;
        actor->cameraMode = 9;
        actor->stateFlags = StateLowStance;
        crawl->viewDistance = 120;
        crawl->guard = passageGuard(actor);
        if (crawl->guard)
            playActorVoice(crawl->guard, 20);
        crawl->elapsed = 0;
        crawl->soundIndex = 0;
        ++actor->phase;
        break;
    case 1:
        // Spread the alignment correction across the entry animation.
        if (actor->lighting.lastFrame != 0) {
            if (actor->routeTarget.x < -80)
                actor->routeTarget.x = -80;
            else if (actor->routeTarget.x > 80)
                actor->routeTarget.x = 80;
            if (actor->routeTarget.z < -80)
                actor->routeTarget.z = -80;
            else if (actor->routeTarget.z > 80)
                actor->routeTarget.z = 80;
            actor->routeTarget.x /= actor->lighting.lastFrame;
            actor->routeTarget.z /= actor->lighting.lastFrame;
            if (gameFlags & Timing50Hz)
                scaleXYZInPlace(&actor->routeTarget, 1.2f);
        }
        ++actor->phase;
    case 2:
        if (actor->flags & AnimationEnded) {
            crawl->delay = 0;
            ++actor->phase;
        } else {
            actor->movement.x += actor->routeTarget.x;
            actor->movement.z += actor->routeTarget.z;
        }
        break;
    case 3:
        if (crawl->delay-- >= 0)
            break;
        actor->phase = 10;
    case 10:
        actor->update = updatePassagePlayer;
        actor->alternate = redrawPassagePlayer;
        if (!crawl->guard)
            actor->stateFlags += StateConcealed;
        actor->flags |= ActorInEvent;
        actor->lighting.renderFlags |= 0x80000000;
        actor->lighting.renderFlags |= 0x200;
        ++actor->phase;
        break;
    case 11:
        actor->height = -50;
        actor->lighting.position.x = actor->passage.viewX;
        actor->lighting.position.z = actor->passage.viewZ;
        copyVector(&actor->stagePosition, &actor->lighting.position);
        copyVector(&actor->previousPosition, &actor->stagePosition);
        crawl->viewDistance = 0;
        ++actor->phase;
        break;
    case 12:
        actor->passage.speed = 2;
        ++actor->phase;
    case 13:
        actor->cameraMode = 9;
        if (crawl->guard) {
            actor->phase = 100;
            break;
        }
        if (choosePassageExit(actor)) {
            playActorAnimation(actor, 206, 0);
            actor->update = updateStagePlayer;
            actor->alternate = redrawStagePlayer;
            actor->lighting.renderFlags &= ~0x80000000;
            actor->lighting.renderFlags &= ~0x200;
            ++actor->phase;
            crawl->viewDistance = 0;
            actor->action = 20;
            break;
        }
        if ((actor->recentButtons & ButtonY) && useActorItem(actor))
            break;
        if (actor->buttons & Up)
            addActorMovement(actor, actor->lighting.rotation.y, 1.5f);
        else if (actor->buttons & Down)
            addActorMovement(actor, actor->lighting.rotation.y, -0.8f);
        if (actor->stickAxes.axis[0] <= 0 || (actor->buttons & Left))
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, -0.017453292f);
        else if (actor->stickAxes.axis[0] >= 7 || (actor->buttons & Right))
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 0.017453292f);
        break;
    case 14:
        actor->stateFlags = 2;
        actor->cameraMode = 6;
        actor->lighting.motionFlags &= ~1;
        ++actor->phase;
        actor->passage.distance = 0;
    case 15:
        addActorMovement(actor, actor->passage.heading, actor->passage.speed);
        actor->passage.distance += 2;
        if (actor->passage.distance > actor->radius)
            ++actor->phase;
    case 16:
        if (actor->flags & AnimationEnded) {
            actor->flags &= ~0x2800;
            finishActorDrop(actor);
            playActorAnimation(actor, 135, 0);
            setActorAction(actor, 16);
        }
        break;
    case 100:
        actor->blastDelay = 40;
        crawl->blasts = 0;
        ++actor->phase;
        break;
    case 101:
        playPassageSounds(actor);
        if (crawl->blasts > 3) {
            ++actor->phase;
            break;
        }
        if (--actor->blastDelay < 0) {
            copyVector(&crawl->explosion, &actor->stagePosition);
            heading = randomUnit() * 3.1415927f / 180 * 60 - 0.5235988f;
            heading = wrapAngle(actor->lighting.rotation.y + heading);
            crawl->explosion.x -= sine(heading) * (randomUnit() * 20 + 70);
            crawl->explosion.z -= cosine(heading) * (randomUnit() * 20 + 70);
            crawl->explosion.y -= randomUnit() * 30;
            startItemExplosion(actor, &crawl->explosion);
            actor->blastDelay = randomBelow(20) + 20;
            if (actor->health >= 1) {
                actor->previousHealth = actor->health;
                actor->health -= randomUnit() * 10 + 32;
                if (actor->health < 0)
                    actor->health = 0;
                healthBeforeChange[actor->playerIndex] = healthAfterChange[actor->playerIndex];
                healthAfterChange[actor->playerIndex] = actor->health;
                if (crawl->blasts == 1)
                    playActorVoice(actor, 11);
            }
            ++crawl->blasts;
        }
        break;
    case 102:
        detachActor(actor);
        if (actor->health >= 1) {
            actor->shotSubject = actor;
            actor->lastAttacker = actor;
            actor->shotTarget = actor;
        }
        playActorVoice(actor, 12);
        actor->alertState = 16;
        actor->targetDistance = 10000000;
        actor->lighting.flags |= 0x80;
        actor->stateFlags = StateLowStance | 0x80;
        ++actor->phase;
        break;
    case 103:
        actor->stateFlags = StateLowStance | 0x8000;
        ++actor->phase;
        break;
    case 104:
        requestActorAction(actor, gameFlags & SplitScreen ? 4 : 1);
        ++actor->phase;
        break;
    }
}

void updatePassagePlayer(void *data)
{
    Actor *actor = (Actor *)data;
    if (controlLocks & (1 << actor->playerIndex)) {
        CLEAR_PLAYER_PAD();
    } else {
        READ_PLAYER_PAD();
    }
    if (cameraState(actor->playerIndex) == 1) {
        actor->buttons &= ~0xf000;
        actor->stickSpeed = 0;
        actor->stickAxes.all = 0x04040404;
    }
    actor->lastStickHeading = stickHeading[actor->playerIndex];
    actor->stickHeading = stickHeading[actor->playerIndex] == NEUTRAL_STICK ? actor->lighting.rotation.y
        : wrapAngle((*actor->cameraSlot)->angles.y - stickHeading[actor->playerIndex]);
    actor->stickCameraHeading = (*actor->cameraSlot)->angles.y;
    zeroVector(&actor->movement);
    actor->previousPosition.x = actor->stagePosition.x;
    actor->previousPosition.y = actor->stagePosition.y;
    actor->previousPosition.z = actor->stagePosition.z;
    actor->previousPosition.w = actor->stagePosition.w;
    requestMode12Action(actor);
    updateActorTimers(actor);
    checkActorItem(actor);
    drainEquipmentHealth(actor);
    actor->preAction(actor);
    actor->updateAction(actor);
    actor->postAction(actor);
    updateActorAnimation(actor);
    updateActorPosition(actor);
    resolvePlayerContacts(actor);
    actor->stateFlags &= ~1;
    moveOnTerrain(actor);
    if (!(actor->flags & 0x100))
        actor->viewHeading = actor->lighting.rotation.y;
    setBodyTransform(actor, &actor->stagePosition, &actor->lighting.rotation);
    if (!(actor->flags & 0x2000000))
        actor->viewHeight = actor->stagePosition.y;
    if (!actor->playerIndex)
        updateStage(actor);
    if (!(actor->stateFlags & StateLowStance)) {
        actor->update = updateStagePlayer;
        actor->alternate = redrawStagePlayer;
        actor->lighting.renderFlags &= ~0x80000000;
        actor->lighting.renderFlags &= ~0x200;
        actor->flags &= ~0x2800;
    }
    if (inLightVolume(&actor->position))
        actor->combatFlags |= InLightVolume;
    else
        actor->combatFlags &= ~InLightVolume;
}

void redrawPassagePlayer(void *data)
{
    Actor *actor = (Actor *)data;
    if (!actor->playerIndex)
        updateStage(actor);
}
