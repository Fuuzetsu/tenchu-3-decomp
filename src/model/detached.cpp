#include "collision.h"
#include "model_motion.h"

extern "C" void *memcpy(void *out, const void *source, unsigned size);
void createGroundDust2(Vec4 *position);

// Both paths sweep ten units along the flight direction. At a wall,
// redirect the horizontal speed along the normal and restore the fall.
#define PROBE_JOINT_FLIGHT() \
    CollisionBody testBody; \
    Vec4 ray; \
    CollisionResult impact; \
    int trace; \
    copyVector(&testBody.position, &part->position); \
    testBody.bodyType = 2; \
    testBody.shape = 2; \
    testBody.damageFlags = 0; \
    testBody.flags9a = 0; \
    testBody.flags9b = 0; \
    testBody.collisionFlags = 0; \
    testBody.damage = 20.0f; \
    testBody.radius = 30.0f; \
    testBody.height = 30.0f; \
    testBody.category = 10031; \
    normalizedVector(&ray, &part->velocity); \
    scaleXYZInPlace(&ray, 10.0f); \
    trace = traceStageLine(&testBody, &ray, &impact, 0x40000, 0); \
    if (trace && impact.count) { \
        faceNormal(&ray, &impact.face); \
        float verticalSpeed = part->velocity.y; \
        part->velocity.y = 0.0f; \
        float speed = length(&part->velocity); \
        scaleXYZ(&part->velocity, &ray, speed * 0.9f); \
        part->velocity.y += verticalSpeed; \
    } \
    ray.x = part->position.x; \
    ray.y = part->position.y - part->velocity.y - 20.0f; \
    ray.z = part->position.z; \
    ray.w = 1.0f; \
    float floorY = modelFloorHeight(&ray, 10.0f)

void adjustSpecialPose(ModelLighting *model)
{
    Model *mesh = model->instance;
    JointPose *part = &model->joints[11];
    if (!(part->flags & JointStopped)) {
        PROBE_JOINT_FLIGHT();
        addVectorInPlace(&part->position, &part->velocity);
        part->velocity.y += 0.43f;
        if (part->position.y >= floorY) {
            part->position.y = floorY;
            createGroundDust2(&part->position);
            if (part->flags & JointBounced)
                part->flags |= JointStopped;
            else {
                scaleXYZInPlace(&part->velocity, 0.65f);
                part->velocity.y = 0.0f - part->velocity.y;
                part->flags |= JointBounced;
            }
        }
    }
    {
        Vec4 point;
        copyVector(&point, &part->position);
        ApiMatrix placement, rotation;
        ApiVector3 localPosition;
        localPosition.x = part->position.x;
        localPosition.y = 0.0f - part->position.y;
        localPosition.z = part->position.z;
        mesh->boneMatrix(&placement, 11);
        apiInverse(&rotation, 0, &mesh->world);
        apiTransformCoord(&localPosition, &localPosition, &rotation);
        placement.rows[3].x = localPosition.x;
        placement.rows[3].y = localPosition.y;
        placement.rows[3].z = localPosition.z;
        mesh->updatePalette(&placement, 11);
        rotation = placement;
        rotation.rows[1].x *= -1.0f;
        rotation.rows[1].z *= -1.0f;
        rotation.rows[0].y *= -1.0f;
        rotation.rows[2].y *= -1.0f;
        rotation.rows[3].y *= -1.0f;
        memcpy(&part->current, (float *)rotation, sizeof(Matrix4));
    }
}

void adjustModel54Pose(ModelLighting *model)
{
    Model *mesh = model->instance;
    int jointCount = 1;
    JointPose *part = model->joints;
    int partIndex;
    if (model->jointCount > 1)
        jointCount = 33;
    if (!(model->renderFlags & 0x800))
        return;
    for (partIndex = 0; partIndex < jointCount; ++partIndex) {
        if (partIndex >= 8 && partIndex <= 30) {
            if (!(part->flags & JointStopped)) {
                PROBE_JOINT_FLIGHT();
                if (partIndex != 9 && partIndex != 11)
                    addVectorInPlace(&part->position, &part->velocity);
                else
                    part->flags |= JointStopped;
                part->velocity.y += 0.43f;
                if (part->position.y >= floorY - 10.0f) {
                    part->position.y = floorY - 10.0f;
                    if (!(partIndex & 3))
                        createGroundDust2(&part->position);
                    if (part->flags & JointBounced)
                        part->flags |= JointStopped;
                    else {
                        scaleXYZInPlace(&part->velocity, 0.65f);
                        part->velocity.y = 0.0f - part->velocity.y;
                        part->flags |= JointBounced;
                    }
                }
            }
            {
                Vec4 point;
                copyVector(&point, &part->position);
                ApiMatrix placement, rotation;
                ApiVector3 localPosition;
                localPosition.x = part->position.x;
                localPosition.y = 0.0f - part->position.y;
                localPosition.z = part->position.z;
                mesh->boneMatrix(&placement, partIndex);
                apiInverse(&rotation, 0, &mesh->world);
                apiTransformCoord(&localPosition, &localPosition, &rotation);
                placement.rows[3].x = localPosition.x;
                placement.rows[3].y = localPosition.y;
                placement.rows[3].z = localPosition.z;
                mesh->updatePalette(&placement, partIndex);
                part = &model->joints[partIndex];
                placement.rows[1].x *= -1.0f;
                placement.rows[1].z *= -1.0f;
                placement.rows[0].y *= -1.0f;
                placement.rows[2].y *= -1.0f;
                placement.rows[3].y *= -1.0f;
                memcpy(&part->current, (float *)placement, sizeof(Matrix4));
            }
        }
        ++part;
    }
}
