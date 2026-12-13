#include "mission_event.h"
#include "portal.h"

Task *createPortalTrail(const Vec4 *from, const Vec4 *to, short cut)
{
    PortalBeam *current = (PortalBeam *)createTask(updatePortalBeam, 23000, sizeof(PortalBeam), "FromP");
    Vec4 axis;
    if (current) {
        current->group = 17;
        copyVector(&current->from, from);
        copyVector(&current->to, to);
        current->ratio = 0;
        current->color = 0x806060;
        current->cut = cut;
        subtractVector(&axis, &current->to, &current->from);
        scaleXYZ(&axis, &axis, current->ratio);
        current->light = createSpotlight(&current->from, &axis, 100, 200, 0x080073c3);
    }
    return current;
}

void updatePortalBeam(void *data)
{
    PortalBeam *current = (PortalBeam *)data;
    Vec4 axis;
    if ((stageSignals & EndStage) || current->cut != eventCut || !(missionFlags & SceneRunning)) {
        stopSpotlight(current->light);
        destroyTask((Task *)data);
        return;
    }
    current->ratio += 0.01f;
    subtractVector(&axis, &current->to, &current->from);
    scaleXYZ(&axis, &axis, current->ratio);
    copyVector(&current->light->axis, &axis);
}

Task *changePortalColor(int mode)
{
    PortalColorTask *current = (PortalColorTask *)createTask(updatePortalColor, 23000, sizeof(PortalColorTask), "ChgPo");
    if (current) {
        current->group = 17;
        current->mode = (short)mode;
        current->cut = eventCut;
        current->phase = 0;
    }
    return current;
}

void updatePortalColor(void *data)
{
    PortalColorTask *current = (PortalColorTask *)data;
    if ((stageSignals & EndStage) || current->cut != eventCut || !(missionFlags & SceneRunning)) {
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        switch (current->mode) {
        case 0: case 1:
            current->frame = 0;
            current->blue = 0;
            current->green = 0;
            ++current->phase;
            break;
        case 2:
            current->frame = 0;
            current->blue = 0;
            current->green = 0;
            current->red = 0;
            ++current->phase;
        }
        break;
    case 1:
        switch (current->mode) {
        case 0:
            if (current->frame < 40) {
                ++current->frame;
                current->blue = (unsigned char)(current->frame * 2);
                current->green = (unsigned char)(current->frame / 2);
                current->red = (unsigned char)(current->frame * 4);
                current->alpha = (unsigned char)(current->frame / 4);
            }
            // Mode zero continues to assert its final color until the cut ends.
            stagePortal->color = ((current->red << 16) | (current->green << 8) | current->blue) + 0x73a3;
            stagePortal->light->color = (unsigned(current->alpha + 8) << 24) | stagePortal->color;
            break;
        case 1:
            if (current->frame < 40) {
                ++current->frame;
                current->blue = (unsigned char)(current->frame * 4);
                current->green = (unsigned char)(current->frame * 2);
                current->red = (unsigned char)(current->frame * 4);
                current->alpha = (unsigned char)(current->frame / 10);
                stagePortal->color = 0xa087f3 - ((current->red << 16) | (current->green << 8) | current->blue);
                stagePortal->light->color = (unsigned(8 - current->alpha) << 24) | stagePortal->color;
            }
            break;
        case 2:
            if (current->frame < 60) {
                ++current->frame;
                current->blue = (unsigned char)current->frame;
                current->green = (unsigned char)(current->frame / 2);
                current->red = (unsigned char)(current->frame * 2);
                stagePortal->color = (current->red << 16) + 0x3753 - (current->green << 8) - current->blue;
                stagePortal->light->color = stagePortal->color | 0x08000000;
            }
        }
    }
}

Task *releasePortalEffect()
{
    PortalRelease *current = (PortalRelease *)createTask(updatePortalRelease, 23000, sizeof(PortalRelease), "PortR");
    if (current) {
        current->group = 17;
        current->cut = eventCut;
    }
    return current;
}

void updatePortalRelease(void *data)
{
    PortalRelease *current = (PortalRelease *)data;
    if ((stageSignals & EndStage) || current->cut != eventCut || !(missionFlags & SceneRunning)) {
        stagePortal->radius = 0;
        destroyTask((Task *)data);
        return;
    }
    if (stagePortal->radius > 0)
        stagePortal->radius -= 0.5f;
}
