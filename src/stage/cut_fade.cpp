#include "cut_lights.h"
#include "mission_event.h"
#include "model_render.h"

struct CutFade : Task {
    unsigned short phase, cut, step, fade;
    ModelLighting *model;
};

void updateCutFade(void *data)
{
    CutFade *fade = (CutFade *)data;
    if (eventCut != fade->cut || !(missionFlags & SceneRunning)) {
        fade->model->flags &= ~0x40000;
        destroyTask((Task *)data);
        return;
    }
    switch (fade->phase) {
    case 0:
        clearModelFade();
        fade->model->flags |= 0x40000;
        ++fade->phase;
    }
    setModelFade(fade->fade);
    fade->fade += fade->step;
    if (fade->fade > 255)
        fade->fade = 255;
}

void startCutFade(ModelLighting *model, unsigned short fade, unsigned short step)
{
    CutFade *task = (CutFade *)createTask(updateCutFade, 20000, sizeof(CutFade), "Crsh");
    task->phase = 0;
    task->cut = eventCut;
    task->fade = fade;
    task->step = step;
    task->model = model;
}
