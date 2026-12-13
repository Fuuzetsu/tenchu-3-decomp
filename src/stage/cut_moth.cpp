#include "cut_sprites.h"
#include "mission_event.h"
#include "wind.h"

Task *createMothFlash(ModelLighting *model, short joint)
{
    MothFlash *current = (MothFlash *)createTask(updateMothFlash, 23000, sizeof(MothFlash), "MothF");
    int i;
    if (current) {
        current->alternate = drawMothFlash;
        current->group = 17;
        current->model = model;
        current->joint = joint;
        for (i = 0; i < 8; ++i)
            current->sprites.phase[i] = 0;
        current->cut = eventCut;
    }
    return current;
}

void updateMothFlash(void *data)
{
    MothFlash *flash = (MothFlash *)data;
    Vec4 center, delta;
    int slot;
    if ((stageSignals & EndStage) || !(missionFlags & SceneRunning) || flash->cut != eventCut) {
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&center, flash->model, flash->joint);
    for (slot = 0; slot < 8; ++slot) {
        switch (flash->sprites.phase[slot]) {
        case 0:
            copyVector(&flash->sprites.position[slot], &center);
            delta.x = randomUnit() + -0.5f;
            delta.y = randomUnit() + -0.8f;
            delta.z = randomUnit() + -0.5f;
            delta.w = 0;
            addVector(&flash->sprites.position[slot], &flash->sprites.position[slot], &delta);
            flash->sprites.position[slot].w = 1;
            scaleXYZ(&flash->sprites.velocity[slot], &delta, 0.2f);
            flash->sprites.tile[slot] = (short)randomBelow(4);
            flash->sprites.radius[slot] = 1.5f;
            flash->sprites.alpha[slot] = 0;
            flash->sprites.life[slot] = (short)randomBelow(20);
            ++flash->sprites.phase[slot];
            break;
        case 1:
            scaleXYZ(&flash->sprites.velocity[slot], &flash->sprites.velocity[slot], 0.95f);
            flash->sprites.velocity[slot].y -= 0.02f;
            addVector(&flash->sprites.position[slot], &flash->sprites.position[slot], &flash->sprites.velocity[slot]);
            if (stageWind) {
                scaleXYZ(&delta, &stageWind->velocity, 0.1f);
                addVector(&flash->sprites.position[slot], &flash->sprites.position[slot], &delta);
            }
            if (!(flash->sprites.life[slot] % 6))
                flash->sprites.tile[slot] = (short)((flash->sprites.tile[slot] + 1) & 3);
            flash->sprites.radius[slot] -= 0.05f;
            flash->sprites.alpha[slot] = (unsigned char)(flash->sprites.life[slot] * 8);
            if (flash->sprites.life[slot])
                --flash->sprites.life[slot];
            else
                flash->sprites.phase[slot] = 0;
        }
    }
    drawMothFlash(data);
}
