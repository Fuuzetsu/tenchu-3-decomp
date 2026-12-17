#include "player_frame.h"
#include "actor_profiles.h"
#include "character.h"
#include "linkage.h"
#include "model_motion.h"
#include "scene_actor.h"
#include "session_packet.h"

DATA_SECTION ActorFrame playerFrames[2][PlaybackFrames] = {};
DATA_SECTION int playersPlayed = 0;

void recordPlayerFrames()
{
    Actor *current;
    LegacyModel *mesh;
    if (!sessionHost)
        return;
#define SLOT 0
#include "record_player.inl"
#undef SLOT
#define SLOT 1
#include "record_player.inl"
#undef SLOT
}

#define RESET_PLAYBACK_ANCHORS()                                           \
    target->stagePosition.x = target->lighting.position.x;                   \
    target->stagePosition.y = target->lighting.position.y;                   \
    target->stagePosition.z = target->lighting.position.z;                   \
    copyVector(&target->anchorA, &target->stagePosition);                    \
    copyVector(&target->anchorB, &target->stagePosition)

void playPlayerFrame(int index)
{
    Actor *target = playerActors[index];
    ActorFrame *record = &playerFrames[target->playerIndex][viewPlaybackFrame];
    target->position.x = target->lighting.position.x = (float)record->x;
    target->position.y = target->lighting.position.y = (float)record->y;
    target->position.z = target->lighting.position.z = (float)record->z;
    target->lighting.rotation.x = record->pitch / 1000.0f;
    target->lighting.rotation.y = record->heading / 1000.0f;
    target->health = (float)record->health;
    target->previousHealth = (float)record->previousHealth;
    healthAfterChange[target->playerIndex] = target->health;
    healthBeforeChange[target->playerIndex] = target->previousHealth;

    if (record->change.alternate) {
        switch (target->type->character) {
        case Rikimaru:
            target->animations = rikimaruAlternateAnimations;
            target->actionBlends = rikimaruAlternateBlends;
            break;
        case Ayame:
            target->animations = ayameAlternateAnimations;
            target->actionBlends = ayameAlternateBlends;
            break;
        case Tesshu:
            target->animations = tesshuAlternateAnimations;
            target->actionBlends = tesshuAlternateBlends;
            break;
        default:
            target->animations = alternateEquipmentAnimations[target->type->character - FirstEquipmentType];
            target->actionBlends = alternateEquipmentBlends[target->type->character - FirstEquipmentType];
        }
    } else {
        target->animations = target->type->animations;
        target->actionBlends = target->type->actionBlends;
    }
    if (record->change.source < 4) {
        if (record->change.source < 2)
            target->sharedAnimations = playerActors[record->change.source]->animations;
        else
            target->sharedAnimations = stageActors.actors[record->change.actorIndex & 15]->animations;
        playSharedAnimation(target, record->change.animation, record->change.blendFrames);
        RESET_PLAYBACK_ANCHORS();
    } else if (record->change.animation != 0xff) {
        playActorAnimation(target, record->change.animation, record->change.blendFrames);
        RESET_PLAYBACK_ANCHORS();
    }
    if (record->change.actorIndex & 0x80)
        target->lighting.motionFlags |= HoldFinalFrame;
    else
        target->lighting.motionFlags &= ~HoldFinalFrame;
    if (record->change.actorIndex & 0x40)
        drawAimMarker(1, !!(record->change.actorIndex & 0x20), target->playerIndex);
    if (playerFramesReady)
        ++playersPlayed;
}
