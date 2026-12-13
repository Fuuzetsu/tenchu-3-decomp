#include "cut_actions.h"
#include "effect_render.h"
#include "effect_surface.h"
#include "effect_vertices.h"
#include "mission_event.h"
#include "sphere_glow.h"

struct Discharge : Task {
    Vec4 center;
    Vec4 point[4][8], normal[4];
    float angle[4], step[4], width[4][8];
    short life[4], phase[4], time;
};

void updateDischarge(void *data);
void drawDischarge(void *data);
void renderDischarge(Discharge *bolt);

Task *createDischarge()
{
    Discharge *bolt = (Discharge *)createTask(updateDischarge, 23000, sizeof(Discharge), "Disch");
    int arc;
    if (bolt) {
        bolt->alternate = drawDischarge;
        bolt->group = 17;
        bolt->center.x = 1500;
        bolt->center.y = -1548;
        bolt->center.z = 0;
        bolt->center.w = 1;
        bolt->time = 300;
        for (arc = 0; arc < 4; ++arc) {
            bolt->angle[arc] = 0;
            bolt->step[arc] = 0;
            bolt->phase[arc] = 0;
        }
        cutSphere->color = 0x800000;
    }
    return bolt;
}

void updateDischarge(void *data)
{
    Discharge *bolt = (Discharge *)data;
    int arc, j;
    Vec4 jitter;
    float r;
    if ((stageSignals & EndStage) || !bolt->time || !(missionFlags & SceneRunning)) {
        destroyTask((Task *)data);
        return;
    }
    for (arc = 0; arc < 4; ++arc) {
        switch (bolt->phase[arc]) {
        case 0:
            bolt->normal[arc].x = (randomUnit() + -0.5f) * 6.2831855f;
            bolt->normal[arc].y = (randomUnit() + -0.5f) * 6.2831855f;
            bolt->normal[arc].z = (randomUnit() + -0.5f) * 6.2831855f;
            bolt->normal[arc].w = 0;
            bolt->angle[arc] = (randomUnit() + -0.5f) * 6.2831855f;
            bolt->step[arc] = wrapAngle(randomUnit() * 0.4f + 0.2f);
            r = 20;
            for (j = 0; j < 8; ++j) {
                copyVector(&bolt->point[arc][j], &bolt->center);
                bolt->point[arc][j].x += sine(bolt->angle[arc]) * r;
                bolt->point[arc][j].z += cosine(bolt->angle[arc]) * r;
                alignEffectCorner(&bolt->point[arc][j], &bolt->center,
                                  &bolt->point[arc][j], &bolt->normal[arc]);
                r += r;
                bolt->angle[arc] = wrapAngle(bolt->angle[arc] + bolt->step[arc]);
                bolt->step[arc] *= randomUnit() * 0.6f + 0.7f;
            }
            bolt->width[arc][0] = 0.1f;
            for (j = 1; j < 8; ++j)
                bolt->width[arc][j] = randomUnit() * 2 + r * 0.001f;
            bolt->life[arc] = (short)(randomBelow(3) + 2);
            ++bolt->phase[arc];
            break;
        case 1:
            for (j = 0; j < 8; ++j) {
                jitter.x = (randomUnit() + -0.5f) * 40;
                jitter.y = (randomUnit() + -0.5f) * 40;
                jitter.z = (randomUnit() + -0.5f) * 40;
                jitter.w = 0;
                addVector(&bolt->point[arc][j], &bolt->point[arc][j], &jitter);
            }
            if (bolt->life[arc])
                --bolt->life[arc];
            else if (bolt->time >= 10)
                bolt->phase[arc] = 0;
        }
    }
    if (bolt->time)
        --bolt->time;
    drawDischarge(data);
}

void drawDischarge(void *data)
{
    Discharge *bolt = (Discharge *)data;
    renderDischarge(bolt);
}

void renderDischarge(Discharge *bolt)
{
    ApiMatrix viewMatrix, identityMatrix;
    TexturedPoint corners[4];
    effectView(0, &viewMatrix);
    apiIdentity(&identityMatrix);
    corners[0].u = corners[2].u = 0.5f / 256;
    corners[1].u = corners[3].u = 31.5f / 256;
    for (int arc = 0; arc < 4; ++arc) {
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
        appendEffectFloat(0);
        appendEffectWord(2);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&identityMatrix);
        int drawn = 0;
        for (int j = 0; j < 7; ++j) {
            corners[0].x = FLOAT_COMPONENT(bolt->point[arc][j].x);
            corners[1].x = FLOAT_COMPONENT(bolt->point[arc][j].x);
            corners[2].x = FLOAT_COMPONENT(bolt->point[arc][j + 1].x);
            corners[3].x = FLOAT_COMPONENT(bolt->point[arc][j + 1].x);
            corners[0].y = -bolt->point[arc][j].y - bolt->width[arc][j];
            corners[1].y = -bolt->point[arc][j].y + bolt->width[arc][j];
            corners[2].y = -bolt->point[arc][j + 1].y - bolt->width[arc][j + 1];
            corners[3].y = -bolt->point[arc][j + 1].y + bolt->width[arc][j + 1];
            corners[0].z = FLOAT_COMPONENT(bolt->point[arc][j].z);
            corners[1].z = FLOAT_COMPONENT(bolt->point[arc][j].z);
            corners[2].z = FLOAT_COMPONENT(bolt->point[arc][j + 1].z);
            corners[3].z = FLOAT_COMPONENT(bolt->point[arc][j + 1].z);
            int parity = bolt->life[arc] % 2;
            corners[0].v = corners[1].v = (parity * 32 + 128.5f) / 256;
            corners[2].v = corners[3].v = corners[0].v + 31.0f / 256;
            unsigned char fade[2];
            fade[0] = (unsigned char)((8 - j) * 20);
            fade[1] = (unsigned char)((8 - j - 1) * 20);
            corners[0].color = corners[1].color = (unsigned(fade[0]) << 24) | 0x6e80b2;
            corners[2].color = corners[3].color = (unsigned(fade[1]) << 24) | 0x6e80b2;
            APPEND_WORLD_VERTEX(corners[0]);
            APPEND_WORLD_VERTEX(corners[1]);
            APPEND_WORLD_VERTEX(corners[3]);
            APPEND_WORLD_VERTEX(corners[2]);
            ++drawn;
        }
        appendEffectWord(drawn);
        endEffect();
    }
}
