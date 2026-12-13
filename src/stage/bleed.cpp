#include "bleed.h"
#include "mission_event.h"
#include "model_draw.h"
#include "model_motion.h"

Task *createBleed(ModelLighting *model, short joint, const Vec4 *offset, const Vec4 *direction, short flags)
{
    Bleed *emitter;
    int i;
    if (!bloodEffectMode())
        return 0;
    emitter = (Bleed *)createTask(updateBleed, 23000, sizeof(Bleed), "Bleed");
    if (emitter) {
        emitter->alternate = drawBleed;
        if (flags & 8)
            emitter->group = 3;
        else
            emitter->group = 17;
        emitter->source = 0;
        emitter->model = model;
        emitter->joint = joint;
        copyVector(&emitter->offset, offset);
        emitter->offset.w = 1;
        normalizedVector(&emitter->localDirection, direction);
        emitter->flags = flags;
        emitter->interval = 0;
        emitter->cut = eventCut;
        emitter->life = 50;
        for (i = 0; i < 3; ++i)
            emitter->strips[i].phase = 0;
        for (i = 0; i < 10; ++i)
            emitter->drops.phase[i] = 0;
    }
    return emitter;
}

void createJoint11Bleed(ModelLighting *model, short flags)
{
    Vec4 offset, velocity;
    offset.x = -3;
    offset.y = -4;
    offset.z = -8.5f;
    offset.w = 1;
    velocity.x = -0.2f;
    velocity.y = -0.3f;
    velocity.z = -0.5f;
    velocity.w = 0;
    createBleed(model, 11, &offset, &velocity, flags);
}

void updateBleed(void *task)
{
    Bleed *emitter = (Bleed *)task;
    int i;
    Matrix4 joint;
    if ((stageSignals & EndStage) || !emitter->life ||
        (emitter->model && (emitter->model->renderFlags & 0x400)) ||
        ((emitter->flags & 4) && emitter->cut != eventCut)) {
        destroyTask((Task *)task);
        return;
    }
    if (emitter->source) {
        copyVector(&emitter->position, emitter->source);
        copyVector(&emitter->direction, &emitter->localDirection);
    } else {
        attachmentMatrix(&joint, emitter->model, emitter->joint, 0);
        applyMatrix(&emitter->position, &joint, &emitter->offset);
        applyMatrix(&emitter->direction, &joint, &emitter->localDirection);
    }
    if (emitter->flags & 7) {
        if (emitter->interval)
            --emitter->interval;
        else
            emitter->interval = 3;
    }
    if (!emitter->interval) {
        if (emitter->life)
            --emitter->life;
        for (i = 0; i < 3; ++i)
            stepBleedStrip(emitter, &emitter->strips[i]);
        stepBleedDrops(emitter, &emitter->drops);
    }
    drawBleed(task);
}

void drawBleed(void *task)
{
    Bleed *emitter = (Bleed *)task;
    int i;
    if ((emitter->model->submittedFrame == renderFrame) == 0)
        return;
    for (i = 0; i < 3; ++i)
        drawBleedStrip(emitter, &emitter->strips[i]);
    drawBleedDrops(emitter, &emitter->drops);
}
