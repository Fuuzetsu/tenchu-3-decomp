#include "effect_render.h"
#include "effect_vertices.h"
#include "stage_snow.h"
#include "view.h"
#include "wind.h"

PoolSteam *startPoolSteam()
{
    PoolSteam *current = (PoolSteam *)createTask(updatePoolSteam, 23000, sizeof(PoolSteam), "Yuge");
    int i;
    if (current) {
        current->alternate = drawPoolSteam;
        current->group = 17;
        for (i = 0; i < 200; ++i)
            current->phase[i] = 0;
    }
    return current;
}

void updatePoolSteam(void *data)
{
    PoolSteam *current = (PoolSteam *)data;
    int i;
    Vec4 offset;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    offset.x = 7050;
    offset.y = -889;
    offset.z = -23850;
    offset.w = 1;
    if (distanceXYZ(&primaryCamera->eye, &offset) > 2500)
        return;
    if (!nearSteamPool(&playerActors[0]->stagePosition))
        return;
    for (i = 0; i < 200; ++i) {
        switch (current->phase[i]) {
        case 0:
            current->position[i].x = randomUnit() * 1200 + 7050;
            current->position[i].y = -759;
            current->position[i].z = randomUnit() * 1350 + -23850;
            current->position[i].w = 1;
            zeroVector(&current->velocity[i]);
            current->size[i] = randomUnit() * 100 + 120;
            current->tile[i] = (short)randomBelow(4);
            current->life[i] = (short)(randomBelow(64) + 64);
            current->alpha[i] = (unsigned char)current->life[i];
            ++current->phase[i];
            break;
        case 1:
            current->velocity[i].y -= 0.05f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            if (stageWind) {
                scaleXYZ(&offset, &stageWind->velocity, 0.5f);
                addVector(&current->position[i], &current->position[i], &offset);
            }
            if (current->alpha[i] >= 1)
                current->alpha[i] -= 1;
            if (current->life[i])
                --current->life[i];
            else
                current->phase[i] = 0;
        }
    }
    drawPoolSteam(data);
}

int nearSteamPool(const Vec4 *position)
{
    if (position->x >= 5850 && position->x < 8100 && position->z < -22500)
        return 1;
    return 0;
}

void drawPoolSteam(void *data)
{
    PoolSteam *current = (PoolSteam *)data;
    Vec4 origin;
    origin.x = 7050;
    origin.y = -889;
    origin.z = -23850;
    origin.w = 1;
    if (distanceSquared(&primaryCamera->eye, &origin) > 2500 * 2500)
        return;
    if (!nearSteamPool(&playerActors[0]->stagePosition))
        return;
    renderPoolSteam(current);
}

void renderPoolSteam(PoolSteam *steam)
{
    ApiMatrix world, view;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(0, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
    // The game updates all 200 particles but draws only the first half.
    for (i = 0; i < 100; ++i) {
        if (!steam->phase[i])
            continue;
        center = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = steam->position[i].x;
        world.rows[3].y = -steam->position[i].y;
        world.rows[3].z = steam->position[i].z;
        v[0].x = -steam->size[i];
        v[0].y = -steam->size[i];
        v[1].x = steam->size[i];
        v[1].y = -steam->size[i];
        v[2].x = -steam->size[i];
        v[2].y = steam->size[i];
        v[3].x = steam->size[i];
        v[3].y = steam->size[i];
        v[0].u = v[2].u = (steam->tile[i] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color = ((steam->alpha[i] / 2) << 24) | 0x303030;
        apiTransform4(&center, &center, &world);
        apiTransform4(&center, &center, &view);
        if (rejectEffect(0, center))
            continue;
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(center.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
