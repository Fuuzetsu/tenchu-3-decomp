#include "model_motion.h"
#include "stage.h"
#include "stage_ripple.h"

RippleSource *createRippleSource(ModelLighting *model)
{
    RippleSource *source = (RippleSource *)createTask(updateRippleSource, 23000, sizeof(RippleSource), "kosiH");
    if (source) {
        source->group = 17;
        source->model = model;
        source->timer = 0;
    }
    return source;
}

void updateRippleSource(void *task)
{
    RippleSource *emitter = (RippleSource *)task;
    Vec4 joint;
    if ((stageSignals & EndStage) || (emitter->model->renderFlags & 0x400)) {
        destroyTask((Task *)task);
        return;
    }
    if (++emitter->timer >= 50)
        emitter->timer = 0;
    if (!emitter->timer) {
        jointPosition(&joint, emitter->model, 10);
        createWideRipple(&joint);
    }
}

StageRipple *createStageRipple(const Vec4 *position)
{
    StageRipple *ring = 0;
    switch (currentStage) {
    case 0: case 1: case 3: case 12: case 16:
        ring = (StageRipple *)createTask(updateStageRipple, 23000, sizeof(StageRipple), "hamon");
        if (ring) {
            ring->alternate = drawStageRipple;
            ring->group = 17;
            copyVector(&ring->center, position);
            ring->region = (short)waterRegion(&ring->center, &ring->center.y);
            if (ring->region > 0)
                ring->life = 40;
            else
                ring->life = 0;
            ring->phase = 0;
        }
        break;
    case 4: case 5: case 7: case 29:
        ring = createWideRipple(position);
    }
    return ring;
}

StageRipple *createWideRipple(const Vec4 *position)
{
    StageRipple *ring = (StageRipple *)createTask(updateWideRipple, 23000, sizeof(StageRipple), "hamo2");
    if (ring) {
        ring->alternate = drawWideRipple;
        ring->group = 17;
        copyVector(&ring->center, position);
        ring->region = (short)waterRegion(&ring->center, &ring->center.y);
        if (ring->region > 0)
            ring->life = 80;
        else
            ring->life = 0;
        ring->phase = 0;
    }
    return ring;
}
