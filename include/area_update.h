#pragma once

#include "area_lights.h"
#include "stage_transition.h"

// Fixed scenery slots are submitted directly, with the pass chosen
// by the stage. Streaming can leave the slot unbound for a frame.
#define DRAW_READY(slot, mode) \
    if ((loadedAreas[slot] & AreaReady) && areaDrawMeshes[slot]) \
        submitModelNode(&areaDrawNodes[slot], mode)

// These arrivals carry a heading in W. Keep the player's existing
// position W when setting all four copies of the new position.
#define SET_AREA_ARRIVAL(arrivals) \
    mission->player->cameraMode = RebaseCamera; \
    mission->player->stagePosition.x = arrivals[areaChangeIndex].x; \
    mission->player->stagePosition.y = arrivals[areaChangeIndex].y; \
    mission->player->stagePosition.z = arrivals[areaChangeIndex].z; \
    mission->player->lighting.rotation.y = wrapAngle(arrivals[areaChangeIndex].w); \
    copyVector(&mission->player->previousPosition, &mission->player->stagePosition); \
    copyVector(&mission->player->lighting.position, &mission->player->stagePosition); \
    copyVector(&mission->player->position, &mission->player->stagePosition)

#define DRAW_VISIBLE(slot, mode) \
    if ((loadedAreas[slot] & AreaReady) && (drawMask & (1 << slot)) && areaDrawMeshes[slot]) \
        submitModelNode(&areaDrawNodes[slot], mode)
