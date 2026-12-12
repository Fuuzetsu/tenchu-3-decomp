#include "model_motion.h"

void Model::rotateJoint(float x, float y, float z, int joint)
{
    ApiQuaternion rotation;
    ApiMatrix combined;
    int index = jointToBone[joint];
    apiRotateX(&combined, x);
    apiRotateY(&modelViewTransform, y);
    combined *= modelViewTransform;
    apiRotateZ(&modelViewTransform, z);
    combined *= modelViewTransform;
    apiRotationFromMatrix(&rotation, &combined);
    packRotation(&bones[index].adjustment, &rotation);
}

void attachBonePosition(ModelBone *bones, const BoneDescription *skeleton, int index)
{
    ApiVector4 point;
    point.x = skeleton[index].bind.rows[3].x;
    point.y = skeleton[index].bind.rows[3].y;
    point.z = skeleton[index].bind.rows[3].z;
    point.w = 1.0f;
    if (skeleton[index].parent >= 0) {
        apiTransform4(&point, &point, &bones[skeleton[index].parent].transform);
        bones[index].transform.rows[3].x = point.x;
        bones[index].transform.rows[3].y = point.y;
        bones[index].transform.rows[3].z = point.z;
    }
}

void sampleMotionPosition(Vec4 *out, int bankId, int clip, int frame)
{
    if (!modelResources[bankId].animations)
        return;
    const unsigned char *bank = modelResources[bankId].animations;
    clip -= 2;
    const MotionKey *position;
    if (frame <= motionFrames(bank, clip)) {
        position = positionKeys(bank, clip, 1);
        position += frame / 2;
        unpackPosition((ApiVector3 *)out, position);
        out->y *= -1.0f;
        out->w = 1.0f;
    }
}

int actorMotionPosition(Vec4 *out, int bank, ModelLighting *model, int clip, int frame)
{
    sampleMotionPosition(out, bank, clip, frame);
    return 1;
}
