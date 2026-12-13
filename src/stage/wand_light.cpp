#include "attachment.h"
#include "cut_lights.h"
#include "cut_quad.h"
#include "lens_flare.h"
#include "linkage.h"
#include "mission_event.h"
#include "view.h"

struct WandParticles {
    Vec4 position[10][4], velocity[10][4], rotation[10];
    unsigned char alpha[10];
    short delay[10], phase[10];
};

struct WandLight : Task {
    EquipmentAttachment *item;
    Vec4 position;
    short phase, time, cut;
    SphereGlow *glow;
    WandParticles particles;
};

DATA_SECTION Vec4 wandCorners[4] = {
    {-16, 0, 0, 1}, {16, 0, 0, 1}, {-32, 10, 0, 1}, {32, 10, 0, 1}
};

DATA_SECTION Vec4 wandVelocity[4] = {
    {0.8f, 3, 0, 1}, {-0.8f, 3, 0, 1}, {1.8f, 7, 0, 1}, {-1.8f, 7, 0, 1}
};

void updateWandLight(void *data);
void drawWandLight(void *data);
void updateWandParticles(WandLight *wand, WandParticles *particles);
void drawWandParticles(WandLight *wand, WandParticles *particles);
void renderWandParticles(WandLight *wand, WandParticles *particles);

#define WAND_TIP wand->item->trail[(wand->item->trailIndex - 1) & 7][1]

Task *createWandLight(ActorAttachment *item)
{
    WandLight *wand = (WandLight *)createTask(updateWandLight, 23000, sizeof(WandLight), "TWand");
    int j;
    if (wand) {
        wand->alternate = drawWandLight;
        wand->group = 17;
        wand->item = (EquipmentAttachment *)item;
        copyVector(&wand->position, &WAND_TIP);
        wand->phase = 0;
        wand->time = 60;
        wand->cut = eventCut;
        wand->glow = createSphereGlow(&wand->position, 10, 0x20504050, 30);
        for (j = 0; j < 10; ++j) {
            zeroVector(&wand->particles.rotation[j]);
            wand->particles.phase[j] = 0;
        }
    }
    return wand;
}

void updateWandLight(void *data)
{
    WandLight *wand = (WandLight *)data;
    if ((stageSignals & EndStage) || !wand->time || wand->cut != eventCut) {
        wand->glow->stop = 1;
        destroyTask((Task *)data);
        return;
    }
    copyVector(&wand->position, &WAND_TIP);
    switch (wand->phase) {
    case 0:
        if (wand->glow->radius < 200) {
            wand->glow->radius += 4;
            wand->glow->alpha += 2;
            drawDirectionalEffect(6, wand->glow->alpha / 128.0f, &wand->position, 1);
        } else {
            ++wand->phase;
        }
    }
    if (wand->time)
        --wand->time;
    updateWandParticles(wand, &wand->particles);
    drawWandLight(data);
}

void drawWandLight(void *data)
{
    WandLight *wand = (WandLight *)data;
    drawWandParticles(wand, &wand->particles);
}

void updateWandParticles(WandLight *wand, WandParticles *particles)
{
    int i, j;
    Matrix4 matrix;
    for (i = 0; i < 10; ++i) {
        switch (particles->phase[i]) {
        case 0:
            particles->rotation[i].x = (randomUnit() + -0.5f) * 6.2831855f;
            particles->rotation[i].y = (randomUnit() + -0.5f) * 6.2831855f;
            particles->rotation[i].z = (randomUnit() + -0.5f) * 6.2831855f;
            particles->rotation[i].w = 1;
            for (j = 0; j < 4; ++j) {
                translateMatrix(&matrix, &identity, &wandCorners[j]);
                rotateXYZ(&matrix, &matrix, &particles->rotation[i]);
                translateMatrix(&matrix, &matrix, &wand->position);
                applyMatrix(&particles->position[i][j], &matrix, &wandCorners[j]);
                translateMatrix(&matrix, &identity, &wandVelocity[j]);
                rotateXYZ(&matrix, &matrix, &particles->rotation[i]);
                applyMatrix(&particles->velocity[i][j], &matrix, &wandVelocity[j]);
            }
            particles->alpha[i] = 96;
            particles->delay[i] = (short)randomBelow(10);
            ++particles->phase[i];
            break;
        case 1:
            if (particles->delay[i])
                --particles->delay[i];
            else
                ++particles->phase[i];
            break;
        case 2:
            for (j = 0; j < 4; ++j)
                scaleXYZ(&particles->velocity[i][j], &particles->velocity[i][j], 0.8f);
            for (j = 0; j < 4; ++j) {
                particles->velocity[i][j].w = 0;
                addVector(&particles->position[i][j], &particles->position[i][j], &particles->velocity[i][j]);
            }
            if (particles->alpha[i] > 12)
                particles->alpha[i] -= 4;
            else if (particles->alpha[i] > 1)
                particles->alpha[i] -= 1;
            else
                particles->alpha[i] = 0;
        }
    }
}

void drawWandParticles(WandLight *wand, WandParticles *particles)
{
    renderWandParticles(wand, particles);
}

void renderWandParticles(WandLight *wand, WandParticles *particles)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    int slot;
    effectView(0, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    face[0].u = face[2].u = 192.5f / 256;
    face[1].u = face[3].u = 223.5f / 256;
    face[0].v = face[1].v = 32.5f / 256;
    face[2].v = face[3].v = 63.5f / 256;
    for (slot = 0; slot < 10; ++slot) {
        if (!particles->alpha[slot])
            continue;
        for (int j = 0; j < 4; ++j) {
            face[j].x = particles->position[slot][j].x;
            face[j].y = -particles->position[slot][j].y;
            face[j].z = particles->position[slot][j].z;
        }
        test.x = (face[0].x + face[1].x + face[2].x + face[3].x) / 4;
        test.y = (face[0].y + face[1].y + face[2].y + face[3].y) / 4;
        test.z = (face[0].z + face[1].z + face[2].z + face[3].z) / 4;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(particles->alpha[slot]) << 24) | 0xffffff;
        // Visibility uses the origin even though the center was just computed.
        test = ApiVector4(0, 0, 0, 1);
        QUEUE_EFFECT_QUAD(0, world, viewMatrix, test, face, subtractTextureQuad, 6, continue);
    }
}
