#include "audio_api.h"
#include "linkage.h"
#include "stage.h"

extern float fabs(float value);

extern DATA_SECTION const float soundDistanceFactor = 0.01f;
extern DATA_SECTION const float effectMinDistance = 300.0f;
extern DATA_SECTION const float effectMaxDistance = 1000.0f;
extern DATA_SECTION const float effectRolloff = 1.0f;

bool SoundEffect::playing()
{
    return playFlag;
}

SoundBank *SoundEffect::bank()
{
    return owner;
}

bool MusicStream::stopped()
{
    return stopFlag;
}

bool MusicStream::finished()
{
    return endFlag;
}

#define SOURCE_RADIUS apiLength3(&(const ApiVector3 &)ApiVector3(x, y, z))
#define PLAYER_RADIUS(slot) apiLength3((const ApiVector3 *)&playerActors[slot]->position)

// Distance-only mode compares radii from the origin, even on opposite sides
// of the map. It puts the resulting difference on the listener's Y axis.
#define PLACE_FOR_PLAYER(slot)                                                   \
    if (playerActors[slot]) {                                                    \
        float radius = SOURCE_RADIUS;                                            \
        float listenerDistance = PLAYER_RADIUS(slot);                             \
        effects[index].sound->setPosition(0, fabs(radius - listenerDistance), 0); \
    }

SoundEffect *GameAudio::startAt(unsigned short id, float x, float y, float z,
                                bool loop, bool spatial)
{
    int index = 0;
    if (!findFreeSlot(&index))
        return 0;

    unsigned short key;
    SoundBank *soundBank = selectBank(id, &key);
    if (soundBank) {
        soundBank->getSound(&effects[index].sound, sampleIndex(key), scene);
        if (effects[index].sound) {
            effects[index].sound->setSpatial(spatial);
            effects[index].sound->setMinDistance(effectMinDistance);
            effects[index].sound->setMaxDistance(effectMaxDistance);
            effects[index].sound->setRolloff(effectRolloff);
            if (!distanceOnly) {
                effects[index].sound->setPosition(x, y, z);
            } else {
                switch (listener) {
                case 0:
                    PLACE_FOR_PLAYER(0)
                    break;
                case 1:
                    PLACE_FOR_PLAYER(1)
                    break;
                case 2:
                    if (playerActors[0] && playerActors[1]) {
                        float radius = SOURCE_RADIUS;
                        float firstDelta = fabs(radius - PLAYER_RADIUS(0));
                        float secondDistance = fabs(radius - PLAYER_RADIUS(1));
                        effects[index].sound->setPosition(0, firstDelta < secondDistance
                                                              ? firstDelta : secondDistance, 0);
                    }
                    break;
                }
            }
            effects[index].sound->play(loop, 0);
            effects[index].id = id;
        }
    }

    SoundEffect *result = effects[index].sound;
    return result;
}
