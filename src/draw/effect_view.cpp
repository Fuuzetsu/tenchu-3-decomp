#include "effect_queue.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION Matrix4 firstViewMatrix = {};
DATA_SECTION Matrix4 secondViewMatrix = {};
DATA_SECTION Matrix4 firstProjection = {};
DATA_SECTION Matrix4 secondProjection = {};
DATA_SECTION Matrix4 firstOrtho = {};
DATA_SECTION Matrix4 secondOrtho = {};

void effectView(int view, Matrix4 *matrix)
{
    if (view)
        *matrix = secondViewMatrix;
    else
        *matrix = firstViewMatrix;
}

void effectProjection(int view, Matrix4 *matrix)
{
    if (view)
        *matrix = secondProjection;
    else
        *matrix = firstProjection;
}

void effectOrtho(int view, Matrix4 *matrix)
{
    if (view)
        *matrix = secondOrtho;
    else
        *matrix = firstOrtho;
}

int rejectEffect(int view, ApiVector4 position)
{
    ApiMatrix projection;
    effectProjection(view, &projection);
    apiTransform4(&position, &position, &projection);
    if (position.w != 0.0f) {
        float reciprocal = 1.0f / position.w;
        position.x *= reciprocal;
        position.y *= reciprocal;
        position.z *= reciprocal;
    }
    if (position.x <= -1.1f || position.x >= 1.1f)
        return 1;
    if (position.y <= -1.1f || position.y >= 1.1f)
        return 1;
    if (position.z <= 0.0f || position.z >= 1.0f)
        return 1;

    // Leave room for the rest of an effect if it is accepted.
    if (gameFlags & SplitScreen) {
        if (effectCount[view] >= 0x333)
            return 1;
        if (effectWordCount[view] >= 0xcccc)
            return 1;
    } else {
        if (effectCount[0] >= 0x733)
            return 1;
        if (effectWordCount[0] >= 0x1cccc)
            return 1;
    }
    return 0;
}
