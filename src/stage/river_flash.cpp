#include "cut_quad.h"
#include "lens_flare.h"
#include "linkage.h"
#include "mission_event.h"
#include "screen.h"
#include "view.h"
#include "water_pillar.h"

struct RiverLayer {
    int radius, color;
    unsigned char tile;
};

DATA_SECTION RiverLayer riverLayers[] = {
    {163, int(0x8053525c), 0},
    {216, int(0x80070a12), 1},
    {320, int(0x80070f12), 2},
};

void createStage26RiverFlash()
{
    RiverFlash *current = (RiverFlash *)createTask(updateStage26RiverFlash, 23001, sizeof(RiverFlash), "St26RiverFlash");
    current->alternate = drawStage26RiverFlash;
    current->group = 17;
}

void updateStage26RiverFlash(void *data)
{
    RiverFlash *current = (RiverFlash *)data;
    drawStage26RiverFlash(data);
}

void drawStage26RiverFlash(void *data)
{
    RiverFlash *current = (RiverFlash *)data;
    if (stageSignals & EndStage) {
        destroyTask(current);
        return;
    }
    if (!(missionFlags & SceneRunning))
        return;
    if (!(gameFlags & SplitScreen))
        renderStage26RiverFlash(current, 0);
    else {
        renderStage26RiverFlash(current, 1);
        renderStage26RiverFlash(current, 2);
    }
}

void renderStage26RiverFlash(RiverFlash *effect, int screen)
{
    Vec4 origin;
    origin.x = 9600;
    origin.y = 14000;
    origin.z = 3700;
    origin.w = 1;
    {
        ApiMatrix view, world;
        ApiVector4 point;
        Camera *camera;
        effectView(0, &view);
        apiInverse(&world, 0, &view);
        world.rows[3].w = 1;
        // The game selects a camera here but both passes submit to view zero.
        if (screen != 2)
            camera = primaryCamera;
        else
            camera = secondaryCamera;
        float strength;
        switch (eventCut) {
        case 1:
            strength = 0.5f;
            effect->frame = 0;
            break;
        case 2:
            ++effect->frame;
            if (effect->frame >= 110 && effect->frame <= 150) {
                int time = effect->frame - 110;
                if (time < 20)
                    strength = float(0.5 + time * 0.075);
                else {
                    time -= 20;
                    strength = float(2.0 - time * 0.075);
                }
            } else
                strength = 0.5f;
            break;
        case 3:
            strength = 2;
            break;
        default:
            return;
        }
        world.rows[3].x = FLOAT_COMPONENT(origin.x);
        world.rows[3].y = -origin.y;
        world.rows[3].z = FLOAT_COMPONENT(origin.z);
        TexturedPoint face[4];
        face[0].z = face[1].z = face[2].z = face[3].z = 0;
        for (int layer = 0; layer < 3; ++layer) {
            face[0].x = float(-riverLayers[layer].radius);
            face[0].y = float(-riverLayers[layer].radius);
            face[1].x = float(riverLayers[layer].radius);
            face[1].y = float(-riverLayers[layer].radius);
            face[2].x = float(-riverLayers[layer].radius);
            face[2].y = float(riverLayers[layer].radius);
            face[3].x = float(riverLayers[layer].radius);
            face[3].y = float(riverLayers[layer].radius);
            face[0].u = face[2].u = flareTiles[riverLayers[layer].tile].u0 / 4096.0f;
            face[1].u = face[3].u = flareTiles[riverLayers[layer].tile].u1 / 4096.0f;
            face[0].v = face[1].v = flareTiles[riverLayers[layer].tile].v0 / 4096.0f;
            face[2].v = face[3].v = flareTiles[riverLayers[layer].tile].v1 / 4096.0f;
            unsigned char alpha = (unsigned char)(riverLayers[layer].color >> 24);
            int value = truncateFloat(alpha * strength);
            if (value > 255)
                value = 255;
            alpha = (unsigned char)value;
            face[0].color = riverLayers[layer].color & 0xffffff;
            face[0].color = face[1].color = face[2].color = face[3].color =
                (unsigned(alpha) << 24) | ((face[0].color & 0xff0000) >> 16) |
                (face[0].color & 0xff00) | ((face[0].color & 255) << 16);
            point = ApiVector4(0, 0, 0, 1);
            QUEUE_EFFECT_QUAD(0, world, view, point, face, drawOverlayQuad, 2, continue);
        }
    }
}
