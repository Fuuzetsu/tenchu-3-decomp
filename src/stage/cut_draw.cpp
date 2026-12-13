#include "blood_effects.h"
#include "blood_quad.h"
#include "screen.h"

void drawCutSpray(void *task)
{
    CutSpray *effect = (CutSpray *)task;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderCutSpray(effect, screen);
    }
}

void drawCutStreams(void *task)
{
    CutStreams *effect = (CutStreams *)task;
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderCutStreams(effect);
    }
}

#define COLOR_QUAD(value) \
    corners[0].color = corners[1].color = corners[2].color = corners[3].color = (value)

void renderCutSpray(CutSpray *spray, int screen)
{
    ApiMatrix viewMatrix, inverseView;
    ApiVector4 test;
    TexturedPoint corners[4];
    int particle;
    effectView(effectViewIndex, &viewMatrix);
    apiInverse(&inverseView, 0, &viewMatrix);
    inverseView.rows[3].w = 1;
    corners[0].z = corners[1].z = corners[2].z = corners[3].z = 0;
    for (particle = 0; particle < 40; ++particle) {
        if (spray->timer[particle] >= 600 || !spray->phase[particle])
            continue;
        if (!spray->timer[particle])
            continue;
        test = ApiVector4(0, 0, 0, 1);
        inverseView.rows[3].x = FLOAT_COMPONENT(spray->position[particle].x);
        inverseView.rows[3].y = -spray->position[particle].y;
        inverseView.rows[3].z = FLOAT_COMPONENT(spray->position[particle].z);
        corners[0].x = -spray->size[particle];
        corners[1].x = 0;
        corners[2].x = 0;
        corners[3].x = FLOAT_COMPONENT(spray->size[particle]);
        corners[0].y = 0;
        corners[1].y = -spray->size[particle];
        corners[2].y = FLOAT_COMPONENT(spray->size[particle]);
        corners[3].y = 0;
        corners[0].u = corners[1].u = (spray->tile[particle] * 32.0f + 0.5f) / 256;
        corners[2].u = corners[3].u = corners[0].u + 31.0f / 256;
        if (particle < 10) {
            corners[0].v = corners[2].v = 32.5f / 256;
            corners[1].v = corners[3].v = 63.5f / 256;
        } else {
            corners[0].v = corners[2].v = 0.5f / 256;
            corners[1].v = corners[3].v = 31.5f / 256;
        }
        if (particle < 20) {
            if (!spray->flags)
                COLOR_QUAD((unsigned(spray->alpha[particle] * 2) << 24) | 0x400000);
            else
                COLOR_QUAD((unsigned(spray->alpha[particle] * 2) << 24) | 0x600000);
        } else {
            COLOR_QUAD((unsigned(spray->alpha[particle]) << 24) | 0x3c7878);
        }
        int clipped[4];
        SUBMIT_BLOOD_QUAD(inverseView, particle < 20);
    }
}

void renderCutStreams(CutStreams *spray)
{
    ApiMatrix viewMatrix, identityMatrix;
    ApiVector4 test;
    TexturedPoint corners[4];
    int particle;
    effectView(effectViewIndex, &viewMatrix);
    apiIdentity(&identityMatrix);
    corners[0].v = corners[2].v = 32.5f / 256;
    corners[1].v = corners[3].v = 63.5f / 256;
    for (particle = 0; particle < 5; ++particle) {
        if (!spray->phase[particle])
            continue;
        if (!spray->timer[particle] || spray->timer[particle] >= 600)
            continue;
        test = ApiVector4(0, 0, 0, 1);
        corners[0].x = corners[1].x = spray->position[particle].x;
        corners[0].y = corners[1].y = -spray->position[particle].y;
        corners[0].z = corners[1].z = spray->position[particle].z;
        Vec4 source;
        jointPosition(&source, spray->model, spray->joint);
        corners[2].x = corners[3].x = source.x;
        corners[2].y = corners[3].y = -source.y;
        corners[2].z = corners[3].z = source.z;
        corners[0].y -= spray->size[particle] * 0.5f;
        corners[1].y += spray->size[particle] * 0.5f;
        corners[2].y -= spray->size[particle];
        corners[3].y += spray->size[particle];
        corners[0].u = corners[1].u = (spray->tile[particle] * 32.0f + 0.5f) / 256;
        corners[2].u = corners[3].u = corners[0].u + 31.0f / 256;
        if (particle < 2)
            COLOR_QUAD((unsigned(spray->alpha[particle] * 2) << 24) | 0x400000);
        else
            COLOR_QUAD((unsigned(spray->alpha[particle] * 2) << 24) | 0x1e3c3c);
        int clipped[4];
        SUBMIT_BLOOD_QUAD(identityMatrix, particle < 2);
    }
}
