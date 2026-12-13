#include "linkage.h"
#include "loading.h"
#include "stage_resources.h"

DATA_SECTION int loadingScreenActive = 0;

LoadingScreen *openLoadingScreen(int *status, unsigned stage)
{
    LoadingScreen *current = (LoadingScreen *)createTask(updateLoadingScreen, 4096, sizeof(LoadingScreen), "Load");
    int i;
    TrailPoint *part;
    current->routePhase = 0;
    current->phase = 0;
    current->alpha = 0;
    current->position = 0;
    current->zoom = 1;
    current->status = status;
    current->stage = stage;
    current->hintTime = 0;
    current->trailTime = 0;
    current->fromStage = 255;
    current->labelWidth = 0;
    current->toStage = stage;
    current->originAlpha = 128;
    if (current->toStage == 9)
        current->toStage = 8;
    if (stage <= 9)
        current->command = loadingRoutes[stageLayout][stage];
    else if (stage >= 29)
        current->command = extraRoutes[stageLayout][stage - 29];
    else
        current->command = loadingRoutes[0][0];

    part = current->points;
    for (i = 0; i < 256; ++i) {
        part->y = 0;
        part->x = 0;
        part->size = 8;
        part->active = 0;
        ++part;
    }
    current->marker.uv[0].u = (19 << 4) + 8;
    current->marker.uv[0].v = (216 << 4) + 8;
    current->marker.uv[1].u = (24 << 4) + 8;
    current->marker.uv[1].v = (221 << 4) + 8;
    current->marker.flags = EnableBlend;
    current->marker.rgba = 0x80808080;
    current->marker.corners[0].z = 0xffff00;
    for (i = 0; i < 2; ++i) {
        current->bars[i].rgba = 0x80000000;
        current->bars[i].corners[0].x = 1728 << 4;
        current->bars[i].corners[1].x = (1728 + 640) << 4;
        current->bars[i].corners[0].z = 0xfffffc;
        current->bars[i].flags = 0;
    }
    current->bars[0].corners[0].y = 1936 << 4;
    current->bars[0].corners[1].y = (1936 + 39) << 4;
    current->bars[1].corners[0].y = (1936 + 167) << 4;
    current->bars[1].corners[1].y = (1936 + 224) << 4;
    current->origin.flags = current->destination.flags = EnableBlend | FixedUV;
    current->arrow.flags = EnableBlend | FixedUV;
    current->origin.corners[0].z = current->destination.corners[0].z = 0xfffff8;
    current->origin.rgba = current->destination.rgba = 0x80808080;
    current->arrow.color[0].rgba = 0x80808080;
    current->arrow.uv[0].u = current->arrow.uv[2].u = 8;
    current->arrow.uv[1].u = current->arrow.uv[3].u = (18 << 4) + 8;
    current->arrow.uv[0].v = current->arrow.uv[1].v = (216 << 4) + 8;
    current->arrow.uv[2].v = current->arrow.uv[3].v = (234 << 4) + 8;
    current->arrow.position[0].z = 0xfffff0;
    current->angle = 1000;
    current->unknown64 = 0;
    return current;
}
