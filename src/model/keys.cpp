#include "model_motion.h"

const MotionTrack *motionTrack(const unsigned char *bank, int index, int joint)
{
    return (const MotionTrack *)(bank + ((const MotionTracks *)motionHeader(bank, index))->offsets[joint]);
}

int hasPositionKeys(const unsigned char *bank, int index, int joint)
{
    return motionTrack(bank, index, joint)->animatedPosition;
}

int hasRotationKeys(const unsigned char *bank, int index, int joint)
{
    return motionTrack(bank, index, joint)->animatedRotation;
}

const MotionKey *rotationKeys(const unsigned char *bank, int index, int joint)
{
    // The first rotation follows either one position or a sampled position track.
    return &motionTrack(bank, index, joint)->rotation +
           hasPositionKeys(bank, index, joint) * ((motionFrames(bank, index) + 1) / 2 - 1);
}

const MotionKey *positionKeys(const unsigned char *bank, int index, int joint)
{
    return &motionTrack(bank, index, joint)->position;
}

int externalKeyIndex(int joint, int position)
{
    if (position) {
        if (joint == 1)
            return 1;
        if (joint == 4)
            return 3;
        if (joint == 6)
            return 5;
        return -1;
    }
    if (joint == 0)
        return 0;
    if (joint == 1)
        return 2;
    if (joint == 5)
        return 4;
    if (joint == 7)
        return 6;
    if (joint >= 8 && joint <= 30)
        return joint - 1;
    return -1;
}

void packRotation(MotionKey *key, const ApiQuaternion *rotation)
{
    key->x = (short)(rotation->x * 30000.0f);
    key->y = (short)(rotation->y * 30000.0f);
    key->z = (short)(rotation->z * 30000.0f);
    key->w = (short)(rotation->w * 30000.0f);
}

void unpackRotation(ApiQuaternion *rotation, const MotionKey *key)
{
    rotation->x = key->x * (1.0f / 30000.0f);
    rotation->y = key->y * (1.0f / 30000.0f);
    rotation->z = key->z * (1.0f / 30000.0f);
    rotation->w = key->w * (1.0f / 30000.0f);
}

void unpackExternalRotation(ApiQuaternion *rotation, const MotionKey *key)
{
    rotation->x = key->x * (1.0f / 4096.0f);
    rotation->y = key->y * (1.0f / 4096.0f);
    rotation->z = key->z * (1.0f / 4096.0f);
    rotation->w = key->w * (1.0f / 4096.0f);
    rotation->x *= -1.0f;
    rotation->z *= -1.0f;
    rotation->w *= -1.0f;
}

void packPosition(MotionKey *key, const ApiVector3 *position)
{
    key->x = (short)(position->x * 32.0f);
    key->y = (short)(position->y * 32.0f);
    key->z = (short)(position->z * 32.0f);
}

void unpackPosition(ApiVector3 *position, const MotionKey *key)
{
    position->x = key->x * (1.0f / 32.0f);
    position->y = key->y * (1.0f / 32.0f);
    position->z = key->z * (1.0f / 32.0f);
}

void unpackExternalPosition(ApiVector3 *position, const MotionKey *key)
{
    position->x = key->x * (1.0f / 32.0f);
    position->y = key->y * (1.0f / 32.0f);
    position->z = key->z * (1.0f / 32.0f);
    position->y *= -1.0f;
}
