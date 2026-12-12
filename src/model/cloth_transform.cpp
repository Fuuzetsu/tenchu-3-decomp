#include "model_motion.h"
#include "model_pool.h"

extern "C" int rand();

void Model::updateAttachments()
{
    for (int i = 0; i < attachmentCount; ++i) {
        attachments[i]->damping = 0.7f;
        attachments[i]->gravity = 1.5f;
        modelViewTransform = palette[attachments[i]->paletteSlot];
        attachments[i]->movement *= (rand() % 100) / 500.0f;
        modelViewTransform *= world;
        modelViewTransform.rows[3].x -= world.rows[3].x;
        modelViewTransform.rows[3].y -= world.rows[3].y;
        modelViewTransform.rows[3].z -= world.rows[3].z;
        attachments[i]->movePins(&modelViewTransform);
        attachments[i]->moveWorld(&world);
        attachments[i]->setFloor(floorHeight - world.rows[3].y);
        attachments[i]->step();
    }
}

void ModelAttachment::setFloor(float height)
{
    floorY = height;
}

void ModelAttachment::movePins(const ApiMatrix *palette)
{
    ApiVector3 difference;
    difference.x = previousAnchor.x - palette->rows[3].x;
    difference.y = previousAnchor.y - palette->rows[3].y;
    difference.z = previousAnchor.z - palette->rows[3].z;
    if (difference.x > 100.0f || difference.x < -100.0f ||
        difference.y > 100.0f || difference.y < -100.0f ||
        difference.z > 100.0f || difference.z < -100.0f)
        shift(&difference);
    previousAnchor.x = palette->rows[3].x;
    previousAnchor.y = palette->rows[3].y;
    previousAnchor.z = palette->rows[3].z;
    for (int i = 0; i < vertexCount; ++i) {
        if (vertices[i].pinned) {
            ApiVector3 transformed = vertices[i].velocityOrPin;
            apiTransformCoord(&transformed, &transformed, palette);
            if (pinCount && !softPins) {
                movement.x += (transformed.x - mesh[i].x) / pinCount;
                movement.y += (transformed.y - mesh[i].y) / pinCount;
                movement.z += (transformed.z - mesh[i].z) / pinCount;
            }
            mesh[i].x = transformed.x;
            mesh[i].y = transformed.y;
            mesh[i].z = transformed.z;
        }
    }
}

void ModelAttachment::shift(const ApiVector3 *translation)
{
    for (int i = 0; i < vertexCount; ++i) {
        mesh[i].x += translation->x;
        mesh[i].y += translation->y;
        mesh[i].z += translation->z;
    }
}

void ModelAttachment::moveWorld(const ApiMatrix *world)
{
    movement.x += world->rows[3].x - transform.rows[3].x;
    movement.y += world->rows[3].y - transform.rows[3].y;
    movement.z += world->rows[3].z - transform.rows[3].z;
    if (transform.rows[3].x == 0.0f && transform.rows[3].y == 0.0f && transform.rows[3].z == 0.0f)
        movement *= 0.0f;
    if (movement.x > 30.0f || movement.x < -30.0f ||
        movement.y > 30.0f || movement.y < -30.0f ||
        movement.z > 30.0f || movement.z < -30.0f)
        movement *= 0.0f;
    apiIdentity(&transform);
    transform.rows[3].x = world->rows[3].x;
    transform.rows[3].y = world->rows[3].y;
    transform.rows[3].z = world->rows[3].z;
}

void ModelAttachment::setCorners(const ApiVector3 *left, const ApiVector3 *right)
{
    mesh[0].x = left->x;
    mesh[0].y = left->y;
    mesh[0].z = left->z;
    mesh[columns - 1].x = right->x;
    mesh[columns - 1].y = right->y;
    mesh[columns - 1].z = right->z;
}
