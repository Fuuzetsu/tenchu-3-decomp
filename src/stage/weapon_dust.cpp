#include "attachment_dust.h"
#include "cut_quad.h"

WeaponDustCloud *createWeaponDustCloud(Vec4 *position, Vec4 *drift, AttachmentDust *source, short *active)
{
    WeaponDustCloud *current = (WeaponDustCloud *)createTask(updateWeaponDustCloud, 23000, sizeof(WeaponDustCloud), "wDstx");
    if (current) {
        current->alternate = drawWeaponDustCloud;
        current->group = 17;
        position->w = 1;
        copyVector(&current->origin, position);
        copyVector(&current->drift, drift);
        current->timer = 50;
        current->phase = 0;
        current->source = source;
        current->active = active;
        *active = 1;
    }
    return current;
}

void updateWeaponDustCloud(void *data)
{
    WeaponDustCloud *current = (WeaponDustCloud *)data;
    int i;
    if ((stageSignals & EndStage) || !current->timer || !*current->active) {
        destroyTask((Task *)data);
        *current->active = 0;
        return;
    }
    switch (current->phase) {
    case 0:
        for (i = 0; i < 6; ++i) {
            copyVector(&current->position[i], &current->origin);
            current->position[i].x += (randomUnit() + -0.5f) * 5;
            current->position[i].z += (randomUnit() + -0.5f) * 5;
            subtractVector(&current->velocity[i], &current->position[i], &current->origin);
            addVector(&current->velocity[i], &current->velocity[i], &current->drift);
            current->tile[i] = randomBelow(4);
            current->radius[i] = (randomUnit() * 10 + 30) * current->source->scale * current->source->reach;
            current->alpha[i] = (unsigned char)(randomBelow(20) + 30);
        }
        ++current->phase;
        break;
    case 1:
        for (i = 0; i < 6; ++i) {
            current->velocity[i].y -= 0.01f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            if (!(current->timer % 10)) {
                current->tile[i] += 1;
                if (current->tile[i] > 3)
                    current->tile[i] = 0;
            }
            current->radius[i] += 1.5f * current->source->scale * current->source->reach;
            if (current->alpha[i] >= 1)
                current->alpha[i] -= 1;
            else
                current->alpha[i] = 0;
        }
        drawWeaponDustCloud(data);
    }
    if (current->timer)
        --current->timer;
}

void drawWeaponDustCloud(void *data)
{
    WeaponDustCloud *current = (WeaponDustCloud *)data;
    if (!current->phase)
        return;
    renderWeaponDustCloud(current);
}

void renderWeaponDustCloud(WeaponDustCloud *cloud)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 192.5f / 256;
    v[2].v = v[3].v = 223.5f / 256;
    for (int i = 0; i < 6; ++i) {
        if (!cloud->alpha[i])
            continue;
        point = ApiVector4(0, 0, 0, 1);
        apiInverse(&world, 0, &view);
        world.rows[3].x = FLOAT_COMPONENT(cloud->position[i].x);
        world.rows[3].y = -cloud->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(cloud->position[i].z);
        world.rows[3].w = 1;
        v[0].x = v[2].x = -cloud->radius[i];
        v[1].x = v[3].x = FLOAT_COMPONENT(cloud->radius[i]);
        v[0].y = v[1].y = -cloud->radius[i];
        v[2].y = v[3].y = FLOAT_COMPONENT(cloud->radius[i]);
        v[0].u = v[2].u = (cloud->tile[i] * 32.0f + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(cloud->alpha[i]) << 24) | 0x101010;
        SUBMIT_CUT_QUAD(world, view, point, v, InverseSourceAlpha, 6);
    }
}
