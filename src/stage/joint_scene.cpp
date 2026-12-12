#include "scene_actor.h"
#include "player_camera.h"
#include "linkage.h"
#include "results.h"
#include "screen.h"

DATA_SECTION int jointPlayback = 0;

void startJointEffect(JointScene *scene, int option);
void drawScreenQuad(int depth, unsigned color, int blend, int option);

void updateJointScene(void *task)
{
    JointScene *sequence = (JointScene *)task;
    unsigned firstPad = 0, otherKeys = 0;
    int roleAction;

    switch (sequence->phase) {
    case 0:
        // Allocate a stand-in each tick. The original actors remain suspended.
        sequence->actors[sequence->index] = (Actor *)createTask(loadJointActor, 9100, sizeof(Actor), "FAKE");
        if (sequence->actors[sequence->index]) {
            sequence->actors[sequence->index]->flags = 0;
            sequence->actors[sequence->index]->combatFlags = 0;
            sequence->actors[sequence->index]->phase = 0;
            sequence->actors[sequence->index]->phaseFrame = 0;
            sequence->actors[sequence->index]->requests = 0;
            sequence->actors[sequence->index]->type = sequence->original[sequence->index]->type;
            sequence->actors[sequence->index]->animations = sequence->original[sequence->index]->type->animations;
            sequence->actors[sequence->index]->unknown498 = sequence->original[sequence->index]->type->unknown10;
            sequence->actors[sequence->index]->playerIndex = sequence->original[sequence->index]->playerIndex;
            sequence->actors[sequence->index]->health = sequence->original[sequence->index]->health;
            sequence->actors[sequence->index]->previousHealth = sequence->original[sequence->index]->previousHealth;
            sequence->actors[sequence->index]->actorIndex = sequence->original[sequence->index]->actorIndex;
            copyVector(&sequence->actors[sequence->index]->position, &sequence->position);
            initBody(sequence->actors[sequence->index], &sequence->actors[sequence->index]->position,
                     &sequence->actors[sequence->index]->lighting.rotation,
                     sequence->actors[sequence->index]->radius, sequence->actors[sequence->index]->height, 9000);
            sequence->actors[sequence->index]->group = 0x80;
            ++sequence->index;
            if (sequence->index >= 3) {
                sequence->index = 0;
                jointPlayback = 1;
                ++sequence->phase;
            }
        } else {
            sequence->phase = 100;
        }
        break;
    case 1:
        sequence->actors[sequence->index]->attachment =
            createAttachment(sequence->original[sequence->index]->attachment->id, 5,
                             &sequence->actors[sequence->index]->lighting, sequence->actors[sequence->index]);
        setAttachmentVisibility(&sequence->actors[sequence->index]->lighting,
                                !(sequence->original[sequence->index]->lighting.renderFlags & 0x100000), 0);
        ++sequence->index;
        if (sequence->index >= 3)
            ++sequence->phase;
        break;
    case 2:
        if ((sequence->actors[0]->flags & ActorReady) && (sequence->actors[1]->flags & ActorReady) &&
            (sequence->actors[2]->flags & ActorReady))
            ++sequence->phase;
        break;
    case 3:
        // All roles draw their action callbacks and animation bank from the lead.
        sequence->actors[0]->flags |= ActorActive;
        sequence->actors[0]->shotTarget = sequence->actors[0];
        sequence->actors[0]->shotSubject = sequence->actors[2];
        sequence->actors[0]->partner = sequence->actors[1];
        sequence->actors[0]->shotId = sequence->firstShot;
        sequence->actors[0]->original = sequence->original[0];
        sequence->actors[0]->updateAction = sequence->original[0]->type->actions[sequence->action];
        sequence->actors[0]->action = sequence->action;

        sequence->actors[1]->flags |= ActorActive;
        sequence->actors[1]->shotTarget = sequence->actors[1];
        sequence->actors[1]->shotSubject = sequence->actors[2];
        sequence->actors[1]->partner = sequence->actors[0];
        sequence->actors[1]->sharedAnimations = sequence->original[0]->type->animations;
        switch (sequence->action) {
        case 2:  roleAction = 3;  break;
        case 9:  roleAction = 10; break;
        case 94: roleAction = 95; break;
        case 97: roleAction = 98; break;
        }
        sequence->actors[1]->updateAction = sequence->original[0]->type->actions[roleAction];
        sequence->actors[1]->action = roleAction;
        sequence->actors[1]->shotId = sequence->secondShot;
        sequence->actors[1]->original = sequence->original[1];

        sequence->actors[2]->flags |= ActorActive;
        sequence->actors[2]->shotTarget = sequence->actors[0];
        sequence->actors[2]->shotSubject = sequence->actors[2];
        sequence->actors[2]->partner = sequence->actors[1];
        sequence->actors[2]->sharedAnimations = sequence->original[0]->type->animations;
        switch (sequence->action) {
        case 2:  roleAction = 4;  break;
        case 9:  roleAction = 11; break;
        case 94: roleAction = 96; break;
        case 97: roleAction = 99; break;
        }
        sequence->actors[2]->updateAction = sequence->original[0]->type->actions[roleAction];
        sequence->actors[2]->action = roleAction;
        sequence->actors[2]->events = sequence->events;
        sequence->actors[2]->original = sequence->actors[0];
        sequence->actors[2]->original = sequence->original[2];

        sequence->original[0]->appearanceTimer = 0;
        sequence->original[1]->appearanceTimer = 0;
        if (!(gameFlags & SplitScreen)) {
            ++missionStats[0].stealthKills;
            ++missionStats[1].stealthKills;
        } else {
            ++missionStats[0].penaltyCount;
            ++missionStats[1].penaltyCount;
        }
        setStageActive(0);
        startJointEffect(sequence, 0);
        ++sequence->phase;
        break;
    case 4:
        firstPad = remapButtons(recentButtons[0], 0);
        if (!onlineSessionActive())
            otherKeys = remapButtons(recentButtons[1], 1);
        else
            otherKeys = recentButtons[1];
        if ((sequence->actors[0]->requests && sequence->actors[1]->requests && sequence->actors[2]->requests) ||
            (firstPad & ButtonB) || (otherKeys & ButtonB))
            sequence->phase = 100;
        return;
    case 100:
        playerCameras[0]->mode = -1;
        playerCameras[1]->mode = -1;
        if (sequence->actors[0])
            removeJointActor(sequence->actors[0]);
        if (sequence->actors[1])
            removeJointActor(sequence->actors[1]);
        if (sequence->actors[2])
            removeJointActor(sequence->actors[2]);
        allowActorEvents();
        setGameplaySuspension(0);
        setStageActive(1);
        ++sequence->phase;
        return;
    case 101:
        resetActorAction(sequence->original[0], 0, 0);
        resetActorAction(sequence->original[1], 0, 0);
        setActorAction(sequence->original[2], 24);
        playActorAnimation(sequence->original[2], 41, 0);
        queueHealthDisplay(2, sequence->original[2], 0, 0);
        ++sequence->phase;
        sequence->index = 4;
        sequence->unknown4c = 0;
        return;
    case 102:
        --sequence->index;
        if (sequence->index > 0)
            break;
        jointPlayback = 0;
        ++sequence->phase;
        // Fall through on the last tick.
    case 103:
        controlLocks &= ~7;
        stageActors.jointSceneActive = 0;
        ++sequence->phase;
        return;
    case 104:
        timerFlags &= ~1;
        destroyTask((Task *)task);
        return;
    }
    drawScreenQuad(0xffffff, 0xff808080, 1, 1);
}

JointScene *startJointScene(Actor *first, Actor *second, Actor *victim, const Vec4 *position,
                            int action, int firstShot, int secondShot, ActorFrameEvent *events)
{
    JointScene *scene = (JointScene *)createTask(updateJointScene, 150, sizeof(JointScene), "JNT_S");
    if (scene) {
        stageActors.jointSceneActive = 1;
        scene->group = 0x80;
        scene->original[0] = first;
        scene->original[1] = second;
        scene->original[2] = victim;
        scene->firstShot = firstShot;
        scene->secondShot = secondShot;
        for (int i = 0; i < 3; ++i)
            scene->actors[i] = 0;
        copyVector(&scene->position, position);
        scene->index = 0;
        scene->phase = 0;
        scene->unknown54 = 0;
        scene->unknown50 = 0;
        scene->action = action;
        scene->events = events;
        setGameplaySuspension(1);
        blockActorEvents();
        controlLocks |= 7;
        timerFlags |= 1;
    }
    return scene;
}
