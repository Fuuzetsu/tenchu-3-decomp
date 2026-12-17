#include "cut_quad.h"
#include "flame_effects.h"
#include "stage.h"
#include "view.h"
#include "wind.h"

void createStage6Fire()
{
    Vec4 center;
    center.x = 3418;
    center.y = -4893;
    center.z = -1963;
    center.w = 1;
    createCampfire(&center);
}

Campfire *createCampfire(const Vec4 *position)
{
    Campfire *current = (Campfire *)createTask(updateCampfire, 23000, sizeof(Campfire), "CmpFr");
    int i;
    if (current) {
        current->alternate = drawCampfire;
        current->group = 17;
        copyVector(&current->center, position);
        for (i = 0; i < 64; ++i) {
            current->angle[i] = 0;
            current->spin[i] = 0;
            current->phase[i] = 0;
        }
    }
    return current;
}

void updateCampfire(void *data)
{
    Campfire *current = (Campfire *)data;
    int i;
    Vec4 offset;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    if (positionIsActive(&current->center) &&
        (distanceSquared(&current->center, &primaryCamera->eye) < 9000000 ||
         distanceSquared(&current->center, &secondaryCamera->eye) < 9000000)) {
        for (i = 0; i < 64; ++i) {
            switch (current->phase[i]) {
            case 0:
                copyVector(&current->position[i], &current->center);
                offset.x = (randomUnit() + -0.5f) * 40;
                offset.y = (randomUnit() + -0.6f) * 40;
                offset.z = (randomUnit() + -0.5f) * 40;
                offset.w = 0;
                addVector(&current->position[i], &current->position[i], &offset);
                current->position[i].w = 1;
                scaleXYZ(&current->velocity[i], &offset, 0.15f);
                current->angle[i] = (randomUnit() + -0.5f) * 3.1415927f;
                current->spin[i] = (randomUnit() + -0.5f) * 0.5f;
                current->life[i] = randomBelow(30);
                current->size[i] = 30;
                current->alpha[i] = (unsigned char)(current->life[i] * 8);
                current->tile[i] = randomBelow(4);
                ++current->phase[i];
                break;
            case 1:
                scaleXYZ(&current->velocity[i], &current->velocity[i], 0.95f);
                current->velocity[i].y -= 0.2f;
                if (stageWind)
                    addVector(&current->position[i], &current->position[i], &stageWind->velocity);
                addVector(&current->position[i], &current->position[i], &current->velocity[i]);
                current->angle[i] = wrapAngle(current->angle[i] + current->spin[i]);
                if (current->life[i])
                    --current->life[i];
                else
                    current->phase[i] = 0;
                current->size[i] -= 0.4f;
                if (current->alpha[i] >= 8)
                    current->alpha[i] -= 8;
                if (!(current->life[i] % 6))
                    ++current->tile[i];
                if (current->tile[i] > 3)
                    current->tile[i] = 0;
            }
        }
        drawCampfire(data);
    }
}

void drawCampfire(void *data)
{
    Campfire *current = (Campfire *)data;
    if (positionIsActive(&current->center) &&
        (distanceSquared(&current->center, &primaryCamera->eye) < 9000000 ||
         distanceSquared(&current->center, &secondaryCamera->eye) < 9000000))
        renderCampfire(current);
}

void renderCampfire(Campfire *fire)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 160.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
    for (int i = 0; i < 64; ++i) {
        if (!fire->phase[i])
            continue;
        if (!fire->life[i])
            continue;
        world.rows[3].x = FLOAT_COMPONENT(fire->position[i].x);
        world.rows[3].y = -fire->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(fire->position[i].z);
        float x = cosine(fire->angle[i]) * fire->size[i];
        float y = sine(fire->angle[i]) * fire->size[i];
        v[0].x = -x;
        v[0].y = -y;
        v[1].x = FLOAT_COMPONENT(y);
        v[1].y = -x;
        v[2].x = -y;
        v[2].y = FLOAT_COMPONENT(x);
        v[3].x = FLOAT_COMPONENT(x);
        v[3].y = FLOAT_COMPONENT(y);
        v[0].u = v[2].u = (fire->tile[i] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(fire->alpha[i]) << 24) | 0x803010;
        point = ApiVector4(0, 0, 0, 1);
        SUBMIT_CUT_QUAD(world, view, point, v, BlendOne, 6);
    }
}
