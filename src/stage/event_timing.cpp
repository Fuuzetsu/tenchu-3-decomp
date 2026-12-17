#include "mission_event.h"
#include "screen.h"
#include "model_channel.h"
#include "stage.h"

void updateEventMouth(Actor *actor)
{
    int skipped;
    if (!(actor->speechFlags & SpeechActive))
        return;
    if (actor->speechFlags & SwitchMouthKey) {
        actor->speechFlags &= ~SwitchMouthKey;
        switch (actor->mouthKey) {
        case 1:
            actor->lighting.channels[Mouth]->flags &= ~(ChannelReset | ChannelReturning);
            playModelChannel(&actor->lighting, Mouth, 1, 10);
            break;
        case 0:
            actor->lighting.channels[Mouth]->flags &= ~(ChannelReset | ChannelReturning);
            playModelChannel(&actor->lighting, Mouth, 0, 10);
        }
    }

    // At 50 Hz every fifth update covers two frames of the 60 Hz track.
    skipped = 0;
    if ((gameFlags & Timing50Hz) && !(previousEventFrame % 6) && previousEventFrame &&
        previousEventFrame - 1 == actor->speechFrame)
        skipped = 1;
    if (actor->speechFrame == -1 || previousEventFrame == actor->speechFrame || skipped) {
        if (actor->speechCut != actor->actorCut)
            return;
        if (!(*actor->speechData & 0xff)) {
            if (actor->lighting.channels[Mouth])
                actor->lighting.channels[Mouth]->flags |= ChannelReset;
        } else if ((*actor->speechData & 0xff) == 1) {
            actor->lighting.channels[Mouth]->flags &= ~(ChannelReset | ChannelReturning);
            if (!actor->mouthKey)
                playModelChannel(&actor->lighting, Mouth, 0, 10);
            else
                playModelChannel(&actor->lighting, Mouth, 1, 10);
        }
        ++actor->speechData;
        actor->speechFrame = *actor->speechData;
        ++actor->speechData;
        actor->speechCut = *actor->speechData;
        ++actor->speechData;
        if (actor->speechFrame == -1) {
            actor->speechFlags &= ~SpeechActive;
            actor->lighting.channels[Mouth]->flags |= ChannelReset;
        }
    }
}

void advanceEventCamera(EventManager *manager)
{
    if (gameFlags & Timing50Hz) {
        if (manager->cameraRateStep == 4) {
            manager->cameraRateStep = 0;
            manager->cameraTime += 2;
        } else {
            ++manager->cameraRateStep;
            ++manager->cameraTime;
        }
    } else {
        ++manager->cameraTime;
    }
}

int eventTicks(int frames)
{
    float scaled = frames / (gameFlags & Timing50Hz ? 1.2f : 1.0f);
    return truncateFloat((scaled * 1000 + 5) * 0.001f);
}
