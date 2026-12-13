#include "cut_orb.h"
#include "mission_event.h"

Task *createRBall(ModelLighting *model, short joint, short mode)
{
    CutOrb *current = (CutOrb *)createTask(updateRBall, 22999, sizeof(CutOrb), "RBall");
    int i;
    if (current) {
        current->alternate = drawRBall;
        current->group = 17;
        current->model = model;
        current->joint = joint;
        current->mode = mode;
        current->cut = eventCut;
        // Both modes store the requested joint but always sample joint 20.
        jointPosition(&current->center, current->model, 20);
        current->alpha = 0;
        if (mode)
            current->time = 70;
        else
            current->time = 0;
        for (i = 0; i < 4; ++i)
            current->trails.phase[i] = 0;
        if (mode)
            current->glow = createSphereGlow(&current->center, 120, 0x602020, 0);
    }
    return current;
}

void updateRBall(void *data)
{
    CutOrb *current = (CutOrb *)data;
    if ((stageSignals & EndStage) || current->cut != eventCut || !(missionFlags & SceneRunning)) {
        if (current->mode)
            current->glow->stop = 1;
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&current->center, current->model, 20);
    if (current->mode && current->time) {
        if (current->time >= 50)
            current->alpha += 9;
        else if (current->time >= 30)
            current->alpha = 180;
        else
            current->alpha -= 5;
        current->glow->alpha = current->alpha;
        --current->time;
    }
    stepOrbTrails(current, &current->trails);
    drawRBall(data);
}

void drawRBall(void *data)
{
    CutOrb *current = (CutOrb *)data;
    drawOrbTrails(current, &current->trails);
}

#define RANDOM_OFFSET(vector, width) \
    (vector).x = (randomUnit() + -0.5f) * width; \
    (vector).y = (randomUnit() + -0.5f) * width; \
    (vector).z = (randomUnit() + -0.5f) * width; \
    (vector).w = 0

void stepOrbTrails(CutOrb *effect, OrbTrails *bolt)
{
    int arc, j;
    Vec4 delta;
    for (arc = 0; arc < 4; ++arc) {
        switch (bolt->phase[arc]) {
        case 0:
            RANDOM_OFFSET(bolt->velocity[arc], 8);
            RANDOM_OFFSET(delta, 60);
            addVector(&bolt->point[arc][0], &effect->center, &delta);
            for (j = 1; j < 18; ++j) {
                addVector(&bolt->point[arc][j], &bolt->point[arc][j - 1], &bolt->velocity[arc]);
                RANDOM_OFFSET(delta, 6);
                addVector(&bolt->point[arc][j], &bolt->point[arc][j], &delta);
            }
            for (j = 0; j < 18; ++j)
                bolt->width[arc][j] = 0.2f;
            bolt->life[arc] = (short)(randomBelow(6) + 6);
            ++bolt->phase[arc];
            break;
        case 1:
            for (j = 17; j > 0; --j)
                copyVector(&bolt->point[arc][j], &bolt->point[arc][j - 1]);
            RANDOM_OFFSET(delta, 6);
            addVector(&bolt->point[arc][0], &bolt->point[arc][0], &bolt->velocity[arc]);
            addVector(&bolt->point[arc][0], &bolt->point[arc][0], &delta);
            for (j = 1; j < 17; ++j)
                bolt->width[arc][j] = randomUnit() + 0.5f;
            if (bolt->life[arc])
                --bolt->life[arc];
            else
                bolt->phase[arc] = 0;
        }
    }
}
