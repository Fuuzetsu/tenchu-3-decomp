#include "actor_events.h"
#include "actor_sound.h"

struct SoundLocations {
    Vec4 listener, source;
    float heading;
};

void GameAudio::setListener(int value)
{
    listener = value;
}

void GameAudio::setDistanceOnly(bool value)
{
    distanceOnly = value;
}

int GameAudio::listenerMode()
{
    return listener;
}

const ApiVector3 &GameAudio::getListenerPosition()
{
    return listenerPosition;
}

float playLocatedSound(int sound, SoundLocations *locations, int *volumeL, int *volumeR)
{
    float distance = 0;
    distance = distanceXYZ(&locations->listener, &locations->source);
    if (gameAudio->listenerMode() == 0 || gameAudio->listenerMode() == 1 ||
        gameAudio->listenerMode() == 3) {
        if (distance > 1500.0f)
            return distance;
        if (distance < 180.0f)
            gameAudio->startEffect(sound, false, true);
        else
            gameAudio->startAt(sound, -locations->source.x, locations->source.y,
                               locations->source.z, false, true);
    } else {
        if (locations->listener.x == locations->source.x)
            gameAudio->startEffect(sound, false, true);
        else
            gameAudio->startAt(sound, -locations->source.x, locations->source.y,
                               locations->source.z, false, true);
    }
    return distance;
}

// Both room branches keep the same playback call and unused level outputs.
#define PLAY_LOCATED_SOUND()                                                        \
    int volumeL = 0, volumeR = 0;                                                   \
    if (playLocatedSound(sound, &locations, &volumeL, &volumeR) > 1500.0f)          \
        return

#define PLAYER_SOUND()                                                             \
    if (playerActors[0] != source && sound < 2000 && sound > 1000)                 \
        sound += 1000;                                                             \
    PLAY_LOCATED_SOUND()

void playActorSound(unsigned short sound, CollisionBody *source)
{
    recordEffect(sound, (unsigned)(unsigned long)source);
    unsigned short bit = 0;
    Actor *actor = nearestListener(&bit, &source->position);
    if (!actor)
        return;
    SoundLocations locations;
    *(ApiVector3 *)&locations.listener = gameAudio->getListenerPosition();
    locations.listener.x *= -1;
    locations.heading = actor->rotation.y;
    copyVector(&locations.source, &source->position);
    if (source->category <= 4) {
        if (reverbPlayers & bit) {
            PLAYER_SOUND();
        } else {
            PLAYER_SOUND();
        }
    } else {
        if (reverbPlayers & bit) {
            PLAY_LOCATED_SOUND();
        } else {
            PLAY_LOCATED_SOUND();
        }
    }
}
