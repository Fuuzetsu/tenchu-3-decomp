#include "enemy.h"
#include "enemy_playback.h"
#include "model_frame.h"
#include "scene_actor.h"
#include "skill_demo.h"

#define ATTACHMENT enemyFrames[actor->actorIndex][playbackFrame].attachment

void runRemoteEnemy(void *task)
{
    Actor *actor = (Actor *)task;
    if (demoFlags & 1)
        return;
    if (enemyShutdown) {
        removeEnemy(actor);
        return;
    }
    if (actor->removeRequested) {
        if (removeEnemy(actor))
            return;
    }
    updateActorLights(actor);
    if (!updateEnemyArea(actor))
        return;
    if (remotePlayback || jointPlayback)
        playEnemyFrame(task, actor->actorIndex);
    updateActorAnimation(actor);
    updateActorPosition(actor);
    if (actor->alertState != 16) {
        if (actor->combatFlags & TrackTarget)
            aimAtTarget(actor, &actor->enemyTarget->position);
    }
#include "enemy_attachment.inl"
    if (missionFlags & 1) {
        setAttachmentVisibility(&actor->lighting, 0, 0);
    } else {
        if (drawActorModel(&actor->lighting, 3) != -1) {
            if (ATTACHMENT & 0x8000)
                queueRemoteEffect(&actor->lighting, ATTACHMENT & 0x7fff);
        }
    }
    setBodyTransform(actor, &actor->stagePosition, &actor->lighting.rotation);
    updateActorTimers(actor);
}

void drawRemoteEnemy(void *task)
{
    Actor *actor = (Actor *)task;
    if (!updateEnemyArea(actor))
        return;
    if (!enemyInRange(actor, 3500.0f, 0))
        return;
    if (drawActorModel(&actor->lighting, 3) != -1) {
        if (ATTACHMENT & 0x8000)
            queueRemoteEffect(&actor->lighting, ATTACHMENT & 0x7fff);
    }
}
