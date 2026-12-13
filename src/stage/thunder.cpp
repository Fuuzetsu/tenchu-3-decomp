#include "audio.h"
#include "linkage.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_resources.h"
#include "terrain.h"
#include "thunder.h"
#include "view.h"

DATA_SECTION Thunder *activeThunder = 0;
void drawThunderBackdrop(Thunder *bolt);

int thunderFlashActive()
{
    if (!activeThunder)
        return 0;
    if (activeThunder->intensity < 2)
        return 1;
    return 0;
}

Thunder *createThunder(ModelLighting *source)
{
    Thunder *bolt = (Thunder *)createTask(updateThunder, 55, sizeof(Thunder), "THUNDER");
    if (bolt) {
        bolt->alternate = drawThunder;
        bolt->group = 17;
        bolt->source = source;
        bolt->intensity = 10;
        bolt->soundDelay = 0;
    }
    activeThunder = bolt;
    return activeThunder;
}

void updateThunder(void *task)
{
    Thunder *bolt = (Thunder *)task;
    int i;
    float angle;
    if ((stageSignals & EndStage) || (bolt->source->renderFlags & 0x400)) {
        activeThunder = 0;
        destroyTask((Task *)task);
        return;
    }
    if (bolt->parity % 2) {
        bolt->ground = terrainHeight(&bolt->source->origin);
        angle = wrapAngle((randomUnit() + -0.5f) * 6.2831855f);
        // Independent X and Z draws give the bolt a non-circular spread.
        bolt->points[0].x = bolt->source->origin.x + (randomUnit() * 1500.0f + 1500.0f) * cosine(angle);
        bolt->points[0].z = bolt->source->origin.z + (randomUnit() * 1500.0f + 1500.0f) * sine(angle);
        bolt->points[0].y = bolt->ground - 1400.0f - randomUnit() * 300.0f;
        bolt->points[0].w = 1.0f;
        for (i = 1; i < 40; ++i) {
            copyVector(&bolt->points[i], &bolt->points[i - 1]);
            bolt->points[i].x += (randomUnit() + -0.5f) * 48.0f;
            bolt->points[i].z += (randomUnit() + -0.5f) * 48.0f;
            bolt->points[i].y += randomUnit() * 48.0f;
        }
        for (i = 0; i < 40; ++i)
            bolt->alpha[i] = (unsigned char)((40 - i) * 5);
        if (randomUnit() < 0.5f)
            bolt->intensity = (short)(bolt->intensity - 1);
        else
            bolt->intensity = (short)(bolt->intensity + 1);
        if (bolt->intensity < 0)
            bolt->intensity = 0;
        if (bolt->intensity > 29)
            bolt->intensity = 29;
    }
    bolt->parity = (short)((bolt->parity + 1) & 1);
    if (bolt->soundDelay)
        --bolt->soundDelay;
    drawThunder(task);
}

void drawThunder(void *task)
{
    Thunder *bolt = (Thunder *)task;
    int i;
    short pan;
    if (bolt->intensity == 1 && !bolt->soundDelay) {
        pan = (short)randomBelow(8191);
        if (stageViewMode == 1)
            playStereoEffect((unsigned short)(randomBelow(2) + 3022), pan, pan / 2, 0);
        else
            playStereoEffect((unsigned short)(randomBelow(2) + 3022), (unsigned short)randomBelow(32767),
                             (unsigned short)randomBelow(32767), 0);
        bolt->soundDelay = 300;
    }
    if (primaryCamera->eye.x > 8400 && primaryCamera->eye.x < 9600 &&
        primaryCamera->eye.z < -2600 && !currentStage)
        return;
    if (stageLayout == 2 && (missionFlags & 1) && stageEventIndex == 4)
        return;
    if (bolt->intensity < 4) {
        if (bolt->intensity < 2)
            drawThunderFlash(bolt);
        if (stageViewMode != 1 && bolt->intensity < 1 && currentStage != 2)
            drawThunderBackdrop(bolt);
        for (i = 0; i < 39; ++i)
            drawThunderSegment(bolt, i);
        drawThunderGlow(bolt);
    }
}
