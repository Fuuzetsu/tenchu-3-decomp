#include "enemy_playback.h"
#include "linkage.h"
#include "model_motion.h"
#include "scene_actor.h"

DATA_SECTION ActorFrame enemyFrames[PlaybackActors][PlaybackFrames] = {};
DATA_SECTION AnimationChange actorAnimationChanges[PlaybackActors] = {};
DATA_SECTION int playbackFrame = 0;
DATA_SECTION int recordingFrame = 0;
DATA_SECTION int remotePlayback = 0;

void recordEnemyFrames()
{
    LegacyModel *mesh;
    ActorFrame *record;
    Actor *target;
    int number;
    if (jointPlayback) {
        target = jointTarget();
        if (target) {
#define SUBJECT target
#define INDEX target->actorIndex
#include "record_enemy.inl"
#undef SUBJECT
#undef INDEX
        }
    } else {
        for (number = 0; number < stageActors.count; ++number) {
            if (!stageActors.actors[number])
                continue;
#define SUBJECT stageActors.actors[number]
#define INDEX number
#include "record_enemy.inl"
#undef SUBJECT
#undef INDEX
        }
    }
}

void playEnemyFrame(void *task, int index)
{
    Actor *actor = (Actor *)task;
    ActorFrame *entry = &enemyFrames[index][playbackFrame];
    // All three stores really target body X. The update callback
    // rebuilds the body transform after evaluating the animation.
    actor->position.x = actor->lighting.position.x = (float)entry->x;
    actor->position.x = actor->lighting.position.y = (float)entry->y;
    actor->position.x = actor->lighting.position.z = (float)entry->z;
    actor->lighting.rotation.x = entry->pitch / 1000.0f;
    actor->lighting.rotation.y = entry->heading / 1000.0f;
    actor->health = (float)entry->health;
    actor->previousHealth = (float)entry->previousHealth;
    if (entry->change.source < 4) {
        if (entry->change.source < 2)
            actor->sharedAnimations = playerActors[entry->change.source]->animations;
        else
            actor->sharedAnimations = stageActors.actors[entry->change.actorIndex & 15]->animations;
        playSharedAnimation(actor, entry->change.animation, entry->change.blendFrames);
    } else {
        if (entry->change.animation != 0xff)
            playActorAnimation(actor, entry->change.animation, entry->change.blendFrames);
    }
    if (entry->change.actorIndex & 0x80)
        actor->lighting.motionFlags |= HoldFinalFrame;
    else
        actor->lighting.motionFlags &= ~HoldFinalFrame;
}
