#include "model_motion.h"
#include "linkage.h"
#include "render.h"
#include "screen.h"

const MotionHeader *motionHeader(const unsigned char *bank, int index)
{
    return (const MotionHeader *)(bank + ((const unsigned *)bank)[index + 2]);
}

short motionFrames(const unsigned char *bank, int index)
{
    return motionHeader(bank, index)->frames;
}

void Model::resetBones()
{
    int i;
    for (i = 0; i < boneCount; ++i)
        bones[i].evaluated = 0;
}

void Model::updateBounds()
{
    int i = 0;
    minimum = ApiVector3(1000000.0f, 1000000.0f, 1000000.0f);
    maximum = ApiVector3(-1000000.0f, -1000000.0f, -1000000.0f);
    for (i = 0; i < boneCount; ++i) {
        if (bones[i].transform.rows[3].x < minimum.x)
            minimum.x = bones[i].transform.rows[3].x;
        if (bones[i].transform.rows[3].y < minimum.y)
            minimum.y = bones[i].transform.rows[3].y;
        if (bones[i].transform.rows[3].z < minimum.z)
            minimum.z = bones[i].transform.rows[3].z;
        if (bones[i].transform.rows[3].x > maximum.x)
            maximum.x = bones[i].transform.rows[3].x;
        if (bones[i].transform.rows[3].y > maximum.y)
            maximum.y = bones[i].transform.rows[3].y;
        if (bones[i].transform.rows[3].z > maximum.z)
            maximum.z = bones[i].transform.rows[3].z;
    }
    apiTransformCoord(&minimum, &minimum, &world);
    apiTransformCoord(&maximum, &maximum, &world);
}

void Model::advanceMotion()
{
    if (externalBank) {
        advanceExternalMotion();
        return;
    }
    if (!animation)
        return;
    frameCount = motionFrames(animation, motionIndex);
    {
        int outside = 0;
        if (!(gameFlags & SplitScreen)) {
            GetTransform(ViewSlot, &modelViewTransform);
            modelViewTransform = world * modelViewTransform;
            depth = modelViewTransform.rows[3].z;
            outside = boundsOutsideView(
                ApiVector3(minimum.x - 200.0f, minimum.y - 200.0f, minimum.z - 200.0f),
                ApiVector3(maximum.x + 200.0f, maximum.y + 200.0f, maximum.z + 200.0f));
        }
        if (!outside && !newMotion) {
            resetBones();
            int i;
            for (i = 0; i < boneCount; ++i)
                evaluateBone(i);
        }
    }
    newMotion = 0;
    updateBounds();
    if (blending && blendFrames > 0) {
        blendTime += speed;
        if ((int)blendTime >= blendFrames / 2) {
            blendTime = 0.0f;
            blending = 0;
        }
        return;
    }
    if (loop && ended) {
        ended = 0;
        time = 0.0f;
        frame = 0;
    } else if (ended) {
        time = (frameCount - 1) * 0.5f;
        frame = (int)time;
    }
    if (!ended)
        time += speed;
    if ((int)(time * 2.0f) <= frameCount - 1) {
        frame = (int)time;
    } else {
        time = (frameCount - 1) * 0.5f;
        frame = (int)time;
        ended = 1;
    }
}

void Model::advanceExternalMotion()
{
    externalMotion = (MotionHeader *)animation;
    int count = 0;
    resetBones();
    int i;
    for (i = 0; i < boneCount; ++i)
        evaluateExternalBone(i);
    if (!externalMotion)
        return;
    if (blending && blendFrames > 0) {
        blendTime += speed;
        if ((int)blendTime >= blendFrames / 2) {
            blendTime = 0.0f;
            blending = 0;
        }
        return;
    }
    frameCount = externalMotion->frames;
    // This path preserves the original no-op remainder adjustment.
    frameCount += frameCount % 1;
    if (loop && ended) {
        ended = 0;
        time = 0.0f;
        frame = 0;
    } else if (ended) {
        time = (frameCount - 1) / 2.0f;
        frame = (int)time;
    }
    if (!ended)
        time += speed;
    if ((int)(time * 2.0f) <= frameCount - 1) {
        frame = (int)time;
    } else {
        time = (frameCount - 1) / 2.0f;
        frame = (int)time;
        ended = 1;
    }
}
