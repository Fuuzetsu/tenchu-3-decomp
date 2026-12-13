#include "audio_api.h"
#include "stage.h"

extern "C" float cosf(float angle);
extern "C" float sinf(float angle);
extern "C" int memcmp(const void *left, const void *right, unsigned length);
extern "C" int __stdcall setDevicePosition(void *device, float x, float y, float z, unsigned mode);
extern "C" int __stdcall setDeviceOrientation(void *device, float x, float y, float z,
                                             float upX, float upY, float upZ, unsigned mode);
extern "C" int __stdcall setDeviceEnvironment(void *device, const AudioEnvironment *settings,
                                             unsigned mode);

void GameAudio::moveListener(const ApiVector3 &position)
{
    setListenerPosition(position);
}

void GameAudio::turnListener(const ApiVector3 &front, const ApiVector3 &up)
{
    setListenerOrientation(front, up);
}

void GameAudio::setListenerPosition(const ApiVector3 &position)
{
    if (listenerPosition != position) {
        listenerPosition = position;
        scene->setPosition(listenerPosition.x, listenerPosition.y, listenerPosition.z);
        setDevicePosition(mixer->device(), listenerPosition.x, listenerPosition.y,
                          listenerPosition.z, 1);
        mixer->markChanged();
    }
}

void GameAudio::setListenerOrientation(const ApiVector3 &front, const ApiVector3 &up)
{
    listenerFront = front;
    scene->setOrientation(front[0], front[1], front[2], up[0], up[1], up[2]);
    setDeviceOrientation(mixer->device(), front[0], front[1], front[2], up[0], up[1], up[2], 1);
    mixer->markChanged();
}

void GameAudio::setEnvironment(const AudioEnvironment &settings)
{
    if (memcmp(&settings, &environment, sizeof(environment))) {
        environment = settings;
        mixer->setEnvironment(&settings);
    }
}

void *AudioMixer::device()
{
    return soundDevice;
}

void AudioMixer::setEnvironment(const AudioEnvironment *settings)
{
    pendingChanges = true;
    setDeviceEnvironment(soundDevice, settings, 1);
}

void AudioMixer::markChanged()
{
    pendingChanges = true;
}

AudioScene::AudioScene(AudioMixer *owner) : mixer(owner), changed(true)
{
}

void AudioScene::setPosition(float x, float y, float z)
{
    position = ApiVector3(x, y, z);
    changed = true;
}

void AudioScene::setOrientation(float x, float y, float z, float upX, float upY, float upZ)
{
    front = ApiVector3(x, y, z);
    up = ApiVector3(upX, upY, upZ);
    changed = true;
}

#define RESET_LISTENER()                                                                  \
    setListenerPosition(ApiVector3(0, 0, 0));                                             \
    setListenerOrientation(ApiVector3(1, 0, 0), ApiVector3(0, -1, 0))

#define HALF_TURN 3.141592654f

// Listener position uses the collision body. Facing uses the animated model.
#define FOLLOW_PLAYER(slot)                                                               \
    if (playerActors[slot]) {                                                             \
        if (!distanceOnly) {                                                              \
            ApiVector3 facing(-sinf(playerActors[slot]->lighting.rotation.y + HALF_TURN), \
                              0, cosf(playerActors[slot]->lighting.rotation.y + HALF_TURN));\
            ApiVector3 position = *(ApiVector3 *)&playerActors[slot]->position;           \
            position.x = -position.x;                                                     \
            setListenerPosition(position);                                                \
            setListenerOrientation(facing, ApiVector3(0, -1, 0));                         \
        } else {                                                                          \
            RESET_LISTENER();                                                             \
        }                                                                                 \
    }

void GameAudio::update()
{
    switch (listener) {
    case 0:
        FOLLOW_PLAYER(0)
        break;
    case 1:
        FOLLOW_PLAYER(1)
        break;
    case 2:
        RESET_LISTENER();
        break;
    }
    updateEffects();
    updateTrack();
}
