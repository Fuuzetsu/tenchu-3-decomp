#include "stage_traps.h"
#include "packet_api.h"
#include "projection.h"
#include "view.h"

void drawTrapShadows(void *data)
{
    TrapShadows *group = (TrapShadows *)data;
    int idx, alpha, hits;
    SolidPacket quad;
    Vec4 corners[4];
    TrapBody *entry;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    packetCursor = resetPacketBlend(packetCursor);
    quad.flags = EnableBlend;
    for (idx = 0; idx < 12; ++idx) {
        entry = &group->master->traps[idx];
        if (entry->model && (entry->flags & TrapShadow)) {
            copyVector(&corners[1], &entry->model->worldMin);
            corners[1].y = entry->floorY;
            corners[1].w = 1;
            copyVector(&corners[2], &entry->model->worldMax);
            corners[2].y = entry->floorY;
            corners[2].w = 1;
            corners[0].x = entry->model->worldMin.x;
            corners[0].z = entry->model->worldMax.z;
            corners[0].y = entry->floorY;
            corners[0].w = 1;
            corners[3].x = entry->model->worldMax.x;
            corners[3].z = entry->model->worldMin.z;
            corners[3].y = entry->floorY;
            corners[3].w = 1;
            setProjection(&primaryView.viewProjection);
            quad.flags = EnableBlend;
            alpha = truncateFloat(entry->model->lightScale.w / 4);
            quad.color.rgba = alpha << 24;
            hits = 0;
            hits += projectOutside(&clipMin, &clipMax, (IntVec4 *)&quad.position[0], &corners[0]);
            hits += projectOutside(&clipMin, &clipMax, (IntVec4 *)&quad.position[1], &corners[1]);
            hits += projectOutside(&clipMin, &clipMax, (IntVec4 *)&quad.position[2], &corners[2]);
            hits += projectOutside(&clipMin, &clipMax, (IntVec4 *)&quad.position[3], &corners[3]);
            if (hits >= 4)
                packetCursor = submitSolidQuad(packetCursor, &quad);
        }
    }
    packetCursor = packetState(packetCursor, 0);
}
