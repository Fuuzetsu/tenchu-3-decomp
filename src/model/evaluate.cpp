#include "model_motion.h"

// Both evaluators reuse scratch storage across models. A parent or palette
// index below zero suppresses the corresponding matrix operation.
void Model::evaluateBone(int index)
{
    static ApiVector3 position, otherPosition;
    static ApiQuaternion rotation, otherRotation;
    static ModelBone *bone;
    static BoneDescription *description;
    static ModelBone *parent;
    static const MotionKey *rotations, *positions;
    static int translate, rotate;

    bone = &bones[index];
    description = &skeleton[index];
    parent = &bones[description->parent];
    {
        int joint = skeleton[index].joint;
        rotations = rotationKeys(animation, motionIndex, joint);
        positions = positionKeys(animation, motionIndex, joint);
        translate = hasPositionKeys(animation, motionIndex, joint);
        rotate = hasRotationKeys(animation, motionIndex, joint);
        if (translate)
            positions += frame;
        if (rotate)
            rotations += frame;
        float fraction = time - (float)frame;

        position.x = skeleton[index].bind.rows[3].x;
        position.y = skeleton[index].bind.rows[3].y;
        position.z = skeleton[index].bind.rows[3].z;
        unpackRotation(&rotation, rotations);
        if (description->joint == 1) {
            if (applyMotion)
                unpackPosition(&position, positions);
        } else if (translate) {
            unpackPosition(&position, positions);
        } else if (description->joint == 4 || description->joint == 6) {
            unpackPosition(&position, positions);
        }

        if (blending) {
            if (bone->blend)
                apiSlerp(&rotation, &bone->rotation, &rotation, blendTime / (blendFrames * 0.5f));
            if (bone->translation) {
                unpackPosition(&otherPosition, &bone->position);
                apiInterpolate3(&position, &otherPosition, &position, blendTime / (blendFrames * 0.5f));
            }
        }
        // At the loop boundary only the rotation pointer wraps.
        if (!blending && speed < 1.0f && (!ended | loop)) {
            if (frame * 2 + 2 < frameCount) {
                ++rotations;
                ++positions;
            } else if (frame * 2 + 2 >= frameCount && loop) {
                rotations = rotationKeys(animation, motionIndex, joint);
            }
            if (rotate && bone->blend) {
                unpackRotation(&otherRotation, rotations);
                apiSlerp(&rotation, &rotation, &otherRotation, fraction);
            }
            if (translate) {
                unpackPosition(&otherPosition, positions);
                apiInterpolate3(&position, &position, &otherPosition, fraction);
            }
        }
    }
    unpackRotation(&otherRotation, &bone->adjustment);
    apiMultiplyRotation(&rotation, &rotation, &otherRotation);
    bone->rotation = rotation;
    packPosition(&bone->position, &position);
    previousBank = animation;
    previousMotion = motionIndex;
    previousFrame = frame;
    if (description->joint == 1)
        rootPosition = position;
    apiRotationMatrix(&bone->transform, &rotation);
    bone->transform.rows[3].x = position.x;
    bone->transform.rows[3].y = position.y;
    bone->transform.rows[3].z = position.z;
    if (description->parent >= 0)
        bone->transform *= parent->transform;
    if (description->paletteIndex >= 0)
        palette[description->paletteIndex] = description->inverseBind * bone->transform;
}

// External frames interleave 30 keys in a fixed order. A missing rotation
// defaults to identity and a missing position comes from the skeleton.
void Model::evaluateExternalBone(int index)
{
    static ApiVector3 position, otherPosition;
    static ApiQuaternion rotation, otherRotation;
    static const MotionKey *rotations;
    static ModelBone *bone;
    static BoneDescription *description;
    static ModelBone *parent;
    static const MotionKey *positions;

    rotations = (const MotionKey *)(externalMotion + 1);
    rotations += frame * 30;
    bone = &bones[index];
    description = &skeleton[index];
    parent = &bones[description->parent];
    {
        int angleIndex = externalKeyIndex(description->joint, 0);
        int positionIndex = externalKeyIndex(description->joint, 1);
        positions = rotations + positionIndex;
        rotations += angleIndex;

        float fraction = time - (float)frame;
        apiIdentityRotation(&rotation);
        position = description->externalPosition;
        if (angleIndex >= 0)
            unpackExternalRotation(&rotation, rotations);
        if (positionIndex >= 0)
            unpackExternalPosition(&position, positions);
        if (speed < 1.0f && (!ended | loop)) {
            if (frame * 2 + 2 < frameCount) {
                rotations += 30;
                positions += 30;
            }
            if (angleIndex >= 0) {
                unpackExternalRotation(&otherRotation, rotations);
                apiSlerp(&rotation, &rotation, &otherRotation, fraction);
            }
            if (positionIndex >= 0) {
                unpackExternalPosition(&otherPosition, positions);
                apiInterpolate3(&position, &position, &otherPosition, fraction);
            }
        }
    }
    if (description->joint == 1)
        rootPosition = position;
    apiRotationMatrix(&bone->transform, &rotation);
    bone->transform.rows[3].x = position.x;
    bone->transform.rows[3].y = position.y;
    bone->transform.rows[3].z = position.z;
    if (description->parent >= 0)
        bone->transform *= parent->transform;
    if (description->paletteIndex >= 0)
        palette[description->paletteIndex] = description->inverseBind * bone->transform;
}
