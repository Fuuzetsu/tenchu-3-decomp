#include "sound_frame.h"
#include "actor_events.h"
#include "audio.h"
#include "controller.h"
#include "linkage.h"
#include "scene_actor.h"

DATA_SECTION SoundFrame soundFrames[PlaybackFrames] = {};

enum { FirstPlayerSound = 0x8000, SecondPlayerSound = 0x4000, GlobalSound = 0xc000 };

// playEffect passes a selector. playActorSound passes the body address.
#define BODY ((CollisionBody *)(unsigned long)source)
void recordEffect(unsigned short id, unsigned source)
{
    if (onlineSessionActive() && isSessionHost()) {
        SoundFrame *frame = &soundFrames[recordingFrame];
        if (frame->count >= SoundsPerFrame)
            return;
        if (!source || source == 1) {
            if (jointPlayback || source == 1) {
                frame->id[frame->count] = id | GlobalSound;
                if (playerActors[1]) {
                    frame->x[frame->count] = (short)playerActors[1]->stagePosition.x;
                    frame->y[frame->count] = (short)playerActors[1]->stagePosition.y;
                    frame->z[frame->count] = (short)playerActors[1]->stagePosition.z;
                } else {
                    frame->x[frame->count] = 0;
                    frame->y[frame->count] = 0;
                    frame->z[frame->count] = 0;
                }
                ++frame->count;
            }
        } else {
            frame->id[frame->count] = id;
            frame->x[frame->count] = (short)BODY->position.x;
            frame->y[frame->count] = (short)BODY->position.y;
            frame->z[frame->count] = (short)BODY->position.z;
            if (playerActors[0] == BODY)
                frame->id[frame->count] |= FirstPlayerSound;
            else if (playerActors[1] == BODY)
                frame->id[frame->count] |= SecondPlayerSound;
            else
                frame->id[frame->count] = frame->id[frame->count];
            ++frame->count;
        }
    }
}
#undef BODY

void playRecordedSounds()
{
    SoundFrame *events = &soundFrames[viewPlaybackFrame];
    CollisionBody location, *body;
    int number;
    for (number = 0; number < events->count; ++number) {
        if ((events->id[number] & GlobalSound) == GlobalSound) {
            playEffect(events->id[number] & 0x3fff, 0);
            continue;
        }
        if (events->id[number] & FirstPlayerSound) {
            body = playerActors[0];
        } else if (events->id[number] & SecondPlayerSound) {
            body = playerActors[1];
        } else {
            body = &location;
            location.position.x = (float)events->x[number];
            location.position.y = (float)events->y[number];
            location.position.z = (float)events->z[number];
            location.category = 5;
        }
        playActorSound(events->id[number] & 0x3fff, body);
    }
}
