#include "audio.h"
#include "linkage.h"
#include "mission_event.h"
#include "portal.h"

DATA_SECTION Portal *stagePortal = 0;
DATA_SECTION short portalSoundDelay = 0;

Portal *createPortal(const Vec4 *position, float heading)
{
    Portal *current;
    int set, index;
    float radius = 140;
    float reach = 140;
    Vec4 offset;
    if (stagePortal)
        return stagePortal;
    current = (Portal *)createTask(updatePortal, 23000, sizeof(Portal), "Portal");
    if (current) {
        current->alternate = drawPortal;
        current->group = 17;
        copyVector(&current->position, position);
        current->heading = FLOAT_COMPONENT(heading);
        current->radius = 20;
        current->cut = eventCut;
        current->color = 0x73c3;
        current->visible = 1;
        for (index = 0; index < 3; ++index) {
            current->angle[index] = wrapAngle(index / 3.0f * 6.2831855f);
            copyVector(&current->center[index], &current->position);
            current->center[index].x += sine(current->angle[index]) * current->radius;
            current->center[index].y += cosine(current->angle[index]) * current->radius;
        }
        for (index = 0; index < 6; ++index)
            zeroVector(&current->corners[index]);
        current->corners[0].y = -radius;
        current->corners[3].y = FLOAT_COMPONENT(radius);
        current->corners[1].x = current->corners[2].x = -(radius * 0.5f) * 1.732f * sine(heading);
        current->corners[1].z = current->corners[2].z = -(radius * 0.5f) * 1.732f * cosine(heading);
        current->corners[4].x = current->corners[5].x = radius * 0.5f * 1.732f * sine(heading);
        current->corners[4].z = current->corners[5].z = radius * 0.5f * 1.732f * cosine(heading);
        current->corners[1].y = current->corners[5].y = -(radius * 0.5f);
        current->corners[2].y = current->corners[4].y = radius * 0.5f;
        for (set = 0; set < 3; ++set) {
            for (index = 0; index < 9; ++index) {
                current->rings[set].scale[index] = index / 3.0f;
                current->rings[set].alpha[index] =
                    (unsigned char)truncateFloat((1 - current->rings[set].scale[index]) * 50);
            }
        }
        for (index = 0; index < 4; ++index)
            current->trails.phase[index] = 0;
        offset.x = cosine(heading) * 100;
        offset.y = 0;
        offset.z = sine(heading) * 100;
        offset.w = 0;
        addVector(&offset, position, &offset);
        current->light = createSpotlight(position, &offset, radius, reach, current->color | 0x06000000);
        current->light->spin = 0.03f;
    }
    stagePortal = current;
    return stagePortal;
}

void updatePortal(void *data)
{
    Portal *current = (Portal *)data;
    int i;
    if ((stageSignals & EndStage) || (currentStage == 26 && !(missionFlags & SceneRunning))) {
        stopSpotlight(current->light);
        stagePortal = 0;
        destroyTask((Task *)data);
        return;
    }
    if (portalSoundDelay)
        --portalSoundDelay;
    else {
        portalSoundDelay = 10;
        if (currentStage == 17 && playerActors[0]->stagePosition.x > 2900 &&
            playerActors[0]->stagePosition.z < -7500)
            playPositionSound(3878, &current->position);
    }
    if (current->visible)
        current->light->color = current->color | 0x06000000;
    else
        current->light->color = 0;
    for (i = 0; i < 3; ++i) {
        current->angle[i] = wrapAngle(current->angle[i] + 0.1f);
        copyVector(&current->center[i], &current->position);
        current->center[i].x += sine(current->angle[i]) * current->radius * sine(current->heading);
        current->center[i].z += sine(current->angle[i]) * current->radius * cosine(current->heading);
        current->center[i].y += cosine(current->angle[i]) * current->radius;
    }
    for (i = 0; i < 3; ++i)
        updatePortalRings(current, &current->rings[i], i);
    updatePortalTrails(current, &current->trails);
    drawPortal(data);
}

void drawPortal(void *data)
{
    Portal *current = (Portal *)data;
    int i;
    if (current->visible) {
        for (i = 0; i < 3; ++i)
            drawPortalRings(current, &current->rings[i], i);
        drawPortalTrails(current, &current->trails);
    }
}

void updatePortalRings(Portal *portal, PortalRings *rings, int set)
{
    int i, j;
    for (i = 0; i < 9; ++i) {
        if (i < 3)
            rings->scale[i] += 0.03f;
        else if (i < 6)
            rings->scale[i] += 0.004f;
        else
            rings->scale[i] += 0.012f;
        if (rings->scale[i] >= 1)
            rings->scale[i] -= 1;
        rings->alpha[i] = (unsigned char)truncateFloat((1 - rings->scale[i]) * 100);
        for (j = 0; j < 6; ++j) {
            scaleXYZ(&rings->vertices[i][j], &portal->corners[j], rings->scale[i]);
            addVector(&rings->vertices[i][j], &portal->center[set], &rings->vertices[i][j]);
        }
    }
}

void drawPortalRings(Portal *portal, PortalRings *rings, int set)
{
    renderPortalRings(portal, rings, set);
}
