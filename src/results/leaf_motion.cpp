#include "scene_leaves.h"
#include "view.h"
#include "math_api.h"
#include "effect_render.h"
#include "effect_vertices.h"

extern "C" float sinf(float angle);
extern "C" float cosf(float angle);

Vec4 leafCorners[4] = {
    {-7.5f, -7.5f, 0, 1}, {7.5f, -7.5f, 0, 1},
    {-7.5f, 7.5f, 0, 1}, {7.5f, 7.5f, 0, 1}
};
Vec4 leafFaces[2] = {{0, 0, -1, 1}, {0, 0, 1, 1}};

// Both spin modes use separate copies of this loop in the game.
#define SPIN_LEAF() \
    for (i = 0; i < 3; ++i) { \
        --current->spinFrames[i]; \
        if (current->spinFrames[i] < 0) { \
            current->spinFrames[i] = randomBelow(70) + 60; \
            current->spinRate[i] = randomUnit() * 8 - 4; \
        } \
        current->angles[i] += current->spinRate[i] * 0.017453292f; \
        if (current->angles[i] < -3.1415927f) \
            current->angles[i] += 6.2831855f; \
        else if (current->angles[i] > 3.1415927f) \
            current->angles[i] -= 6.2831855f; \
    }

void updateSceneLeaf(void *data)
{
    SceneLeaf *current = (SceneLeaf *)data;
    LeafSource *emitter = current->owner;
    ApiMatrix base;
    int i;
    switch (current->drift) {
    case 0:
        current->angle += current->speed;
        if (current->angle > 360)
            current->angle -= 360;
        else if (current->angle < 0)
            current->angle += 360;
        break;
    case 10:
        current->position.x -= randomUnit();
        current->position.y = current->height;
        break;
    case 11:
        current->position.x -= randomUnit() * 2 + 2;
        current->position.y = current->height;
        break;
    }
    switch (current->spin) {
    case 0:
        SPIN_LEAF();
        break;
    case 10:
        SPIN_LEAF();
        break;
    }
    switch (current->motion) {
    case 0:
        if (current->height < -40)
            current->height += .2f;
        break;

    // Circling leaves alternate between a descent and a slower return.
    case 10:
        current->velocity = 1.5f;
        current->frames = randomBelow(20) + 40;
        ++current->motion;
        // Fall through.
    case 11:
        --current->frames;
        current->height += current->velocity;
        if (current->frames < 0 || current->height > -30 ||
            (current->height > -50 && randomBelow(10) < 3))
            ++current->motion;
        break;
    case 12:
        current->frames = randomBelow(10) + 20;
        ++current->motion;
        // Fall through.
    case 13:
        current->velocity -= current->velocity / 12;
        current->height += current->velocity;
        --current->frames;
        if (current->frames < 0) {
            if (current->height > -30 || randomBelow(10) < 5) {
                if (randomBelow(22) < 5) {
                    current->velocity = -1.1f;
                    current->frames = randomBelow(40) + 60;
                    current->motion = 11;
                } else {
                    current->velocity = .006f;
                    current->frames = randomBelow(50) + 80;
                    current->motion = 11;
                }
            } else {
                current->motion = 10;
            }
        }
        break;

    // Free leaves can be caught by a gust as they approach the ground.
    case 20:
        current->velocity = randomUnit() * .2f + 1.2f;
        current->acceleration = -randomUnit() * .005f;
        current->frames = randomBelow(30) + 60;
        ++current->motion;
        // Fall through.
    case 21:
        --current->frames;
        current->velocity += current->acceleration;
        current->height += current->velocity;
        if (current->frames < 0 || current->height > -30 ||
            (current->height > -50 && randomBelow(10) < 3))
            ++current->motion;
        break;
    case 22:
        current->frames = randomBelow(10) + 20;
        ++current->motion;
        // Fall through.
    case 23:
        current->velocity -= current->velocity / 12;
        current->height += current->velocity;
        --current->frames;
        if (current->frames < 0) {
            // Removal is deferred, so the last frame still reaches the draw code.
            if (current->height > 5)
                destroyTask(current);
            if (randomBelow(60) < 4) {
                if (randomBelow(30) < 5) {
                    current->velocity = -.8f;
                    current->acceleration = randomUnit() * .02f - .01f;
                    current->frames = randomBelow(40) + 40;
                    current->motion = 21;
                } else {
                    current->velocity = .012f;
                    current->acceleration = randomUnit() * .01f - .005f;
                    current->frames = randomBelow(50) + 80;
                    current->motion = 21;
                }
            } else {
                current->motion = 20;
            }
        }
        break;
    }
    if (emitter->closing) {
        destroyTask(current);
        return;
    }
    {
        Matrix4 basis, combined;
        Vec4 offset, xyz;
        float angle, side;
        TexturedPoint points[4];
        if (current->flags & FreeLeaf) {
            rotateZYX(&basis, &identity, &current->rotation);
            assignVector(&offset, &current->position);
        } else {
            rotateZYX(&basis, &identity, &current->rotation);
            combineMatrices(&basis, &((LeafVortex *)emitter)->transform, &basis);
            angle = current->angle * 0.017453292f;
            offset.x = cosf(angle) * current->radius;
            offset.z = sinf(angle) * current->radius;
            offset.y = FLOAT_COMPONENT(current->height);
            offset.w = 1;
        }
        translateMatrix(&combined, &basis, &offset);
        for (i = 0; i < 4; ++i) {
            applyMatrix(&xyz, &combined, &leafCorners[i]);
            points[i].x = FLOAT_COMPONENT(xyz.x);
            points[i].y = -xyz.y;
            points[i].z = FLOAT_COMPONENT(xyz.z);
        }
        points[0].u = .5f / 256;
        points[0].v = .5f / 256;
        points[1].u = 63.5f / 256;
        points[1].v = .5f / 256;
        points[2].u = .5f / 256;
        points[2].v = 63.5f / 256;
        points[3].u = 63.5f / 256;
        points[3].v = 63.5f / 256;
        applyMatrix(&xyz, &combined, &leafFaces[0]);
        side = matrixDot(&leafView, &xyz);
        if (side < 0) {
            points[0].color = 0x80404040;
            points[1].color = 0x80404040;
            points[2].color = 0x80404040;
            points[3].color = 0x80404040;
        } else {
            points[0].color = 0x80101010;
            points[1].color = 0x80101010;
            points[2].color = 0x80101010;
            points[3].color = 0x80101010;
        }
        apiIdentity(&base);
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        appendEffectFloat(0);
        appendEffectWord(45);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&base);
        APPEND_QUAD(points, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
