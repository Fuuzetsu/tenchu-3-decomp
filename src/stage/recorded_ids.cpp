#include "linkage.h"
#include "math_api.h"
#include "recorded_frame.h"

DATA_SECTION int recordedTimers[32] = {};
DATA_SECTION unsigned char recordedEffectId = 0;
DATA_SECTION unsigned recordedEffectMask = 0;

void unpackEffectDirection(Vec4 *out, const short *direction)
{
    float scale = 1.0f / 32767.0f;
    out->x = direction[0] * scale;
    out->y = direction[1] * scale;
    out->z = direction[2] * scale;
    out->w = 1;
}

void packEffectDirection(short *out, Vec4 *direction)
{
    ApiVector4 *vector = (ApiVector4 *)direction;
    apiNormalize4(vector, vector);
    out[0] = (short)(direction->x * 32767);
    out[1] = (short)(direction->y * 32767);
    out[2] = (short)(direction->z * 32767);
}

unsigned char effectActorId(void *data)
{
    Actor *actor = (Actor *)data;
    if (actor->playerIndex < 2)
        return actor->playerIndex;
    return (unsigned char)(actor->actorIndex + 2);
}

unsigned char effectModelId(ModelLighting *model)
{
    int i;
    for (i = 0; i < 2; ++i) {
        if (&playerActors[i]->lighting == model)
            return (unsigned char)i;
    }
    for (i = 0; i < PlaybackActors; ++i) {
        if (stageActors.actors[i] && &stageActors.actors[i]->lighting == model)
            return (unsigned char)(i + 2);
    }
    return 0;
}

Actor *effectActor(unsigned char id)
{
    if (id < 2)
        return playerActors[id];
    id = (unsigned char)(id - 2);
    if (id >= stageActors.count)
        id = (unsigned char)(stageActors.count - 1);
    return stageActors.actors[id];
}

unsigned char allocateEffectId()
{
    int i;
    for (i = 0; i < 32; ++i) {
        if (!(recordedEffectMask & (1u << i))) {
            recordedEffectMask |= 1u << i;
            return (unsigned char)i;
        }
    }
    return 255;
}

void tickRecordedTimers()
{
    int i;
    for (i = 0; i < 32; ++i) {
        if (recordedTimers[i])
            --recordedTimers[i];
    }
}

void freeEffectId(unsigned char id)
{
    recordedEffectMask &= ~(1u << id);
}
