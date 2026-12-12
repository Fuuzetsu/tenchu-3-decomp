#include "actor_animation.h"
#include "scene_actor.h"
#include "linkage.h"
#include "view.h"

DATA_SECTION AnimationChange playerAnimationChanges[2] = {};
DATA_SECTION int jointLeader = 0;

void playActorAnimation(Actor *actor, int animation, int blendFrames)
{
    ActorAnimation *motion = &actor->animations[animation];
    if (!blendFrames)
        blendFrames = 1;
    if (actor->combatFlags & 8)
        actor->lighting.motionFlags |= 16;
    actor->lighting.frame = 0;
    blendModelAnimation(&actor->lighting, motion->bank, motion->offset, blendFrames);
    actor->flags |= AnimationBlending;
    actor->flags &= ~(SharedAnimation | AnimationEnded);
    actor->animation = animation;
    actor->eventIndex = 0;
    actor->animationEndFrame = 10000;
    actor->lighting.motionFlags &= ~0x300;
    actor->changeFlags |= 8;
    if (onlineSessionActive() && isSessionHost()) {
        if (actor->playerIndex < 2) {
            playerAnimationChanges[actor->playerIndex].animation = animation;
            playerAnimationChanges[actor->playerIndex].blendFrames = blendFrames;
        } else {
            actorAnimationChanges[actor->actorIndex].animation = animation;
            actorAnimationChanges[actor->actorIndex].blendFrames = blendFrames;
        }
    }
}

void playSharedAnimation(Actor *actor, int animation, int blendFrames)
{
    ActorAnimation *motion = &actor->sharedAnimations[animation];
    if (!blendFrames)
        blendFrames = 1;
    if (actor->combatFlags & 8)
        actor->lighting.motionFlags |= 16;
    actor->lighting.frame = 0;
    blendModelAnimation(&actor->lighting, motion->bank, motion->offset, blendFrames);
    actor->flags |= SharedAnimation | AnimationBlending;
    actor->flags &= ~AnimationEnded;
    actor->animation = animation;
    actor->eventIndex = 0;
    actor->animationEndFrame = 10000;
    actor->lighting.motionFlags &= ~0x300;
    actor->changeFlags |= 8;

    // Report which actor supplied the shared animation bank. Stand-ins
    // have no entry in the stage list, so use the recorded leader instead.
    if (onlineSessionActive() && isSessionHost()) {
        if (actor->playerIndex < 2) {
            playerAnimationChanges[actor->playerIndex].animation = animation;
            playerAnimationChanges[actor->playerIndex].blendFrames = blendFrames;
            if (!jointPlayback) {
                if (playerActors[0] == actor->shotTarget)
                    playerAnimationChanges[actor->playerIndex].source = 0;
                else if (playerActors[1] == actor->shotTarget)
                    playerAnimationChanges[actor->playerIndex].source = 1;
                else {
                    for (int i = 0; i < stageActors.count; ++i) {
                        if (stageActors.actors[i] == actor->shotTarget) {
                            playerAnimationChanges[actor->playerIndex].source = 2;
                            playerAnimationChanges[actor->playerIndex].actorIndex = (unsigned char)stageActors.actors[i]->actorIndex;
                            break;
                        }
                    }
                }
            } else {
                playerAnimationChanges[actor->playerIndex].source = jointLeader;
            }
        } else {
            actorAnimationChanges[actor->actorIndex].animation = animation;
            actorAnimationChanges[actor->actorIndex].blendFrames = blendFrames;
            if (!jointPlayback) {
                if (playerActors[0] == actor->shotTarget)
                    actorAnimationChanges[actor->actorIndex].source = 0;
                else if (playerActors[1] == actor->shotTarget)
                    actorAnimationChanges[actor->actorIndex].source = 1;
                else {
                    for (int i = 0; i < stageActors.count; ++i) {
                        if (stageActors.actors[i] == actor->shotTarget) {
                            actorAnimationChanges[actor->actorIndex].source = 2;
                            actorAnimationChanges[actor->actorIndex].actorIndex = (unsigned char)stageActors.actors[i]->actorIndex;
                            break;
                        }
                    }
                }
            } else {
                actorAnimationChanges[actor->actorIndex].source = jointLeader;
            }
        }
    }
}

void updateActorAnimation(Actor *actor)
{
    ActorAnimation *motion;
    int ended;
    if (actor->flags & SharedAnimation)
        motion = &actor->sharedAnimations[actor->animation];
    else
        motion = &actor->animations[actor->animation];

    if (actor->flags & AnimationBlending) {
        rotateXYZ(&actor->lighting.transform, &identity, &actor->lighting.rotation);
        setTranslation(&actor->lighting.transform, &actor->lighting.position);
        if (updateModelBlend(&actor->lighting)) {
            actor->flags &= ~AnimationBlending;
            initModelAnimation(&actor->lighting, motion->bank, motion->offset);
        }
    } else {
        ended = advanceModelAnimation(&actor->lighting);
        if (ended || actor->lighting.frame >= actor->animationEndFrame)
            actor->flags |= AnimationEnded;
        actor->combatFlags &= ~8;
        actor->lighting.motionFlags &= ~16;
    }
    if (motion->modelId != actor->lighting.modelId || actor->lighting.modelId == 2)
        fitAnimationPose((JointPose *)spriteBuffer, &actor->lighting, motion->modelId);
}
