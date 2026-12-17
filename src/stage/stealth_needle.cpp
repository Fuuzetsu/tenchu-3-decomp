#include "stealth.h"
#include "model_draw.h"
#include "model_motion.h"

void updateStealthNeedle(void *data)
{
    StealthNeedle *needle = (StealthNeedle *)data;
    switch (needle->phase) {
    case 0:
        initLegacyItem(&needle->model, 0, 0, 6, 0);
        ++needle->phase;
    case 1:
        needle->alternate = updateStealthNeedle;
        needle->model.unknown166 = 30;
        zeroVector(&needle->model.rotation);
        zeroVector(&needle->model.position);
        needle->model.position.y = 3;
        needle->model.position.z = -10;
        needle->model.position.w = 1;
        attachModel(&needle->model, &needle->actor->lighting, needle->joint, 0);
        needle->model.viewDetail[1] = 128;
        needle->model.viewDetail[0] = 128;
        initBaseMotion(&needle->model, 0);
        ++needle->phase;
    case 2:
        if ((stageSignals & EndStage) || needle->actor->action != needle->action) {
            needle->alternate = 0;
            needle->phase = 100;
            break;
        }
        advanceModelAnimation(&needle->model);
        updateModelBounds(&needle->model);
        drawModel(&needle->model, 0x1002);
        break;
    case 100:
        releaseLegacyModel(&needle->model);
        ++needle->phase;
        break;
    case 101:
        destroyTask((Task *)data);
    }
}

StealthNeedle *createStealthNeedle(Actor *actor, short joint)
{
    StealthNeedle *needle = 0;
    needle = (StealthNeedle *)createTask(updateStealthNeedle, 20000, sizeof(StealthNeedle), "Hari");
    if (needle) {
        needle->action = actor->action;
        needle->actor = actor;
        needle->joint = joint;
        needle->phase = 0;
    }
    return needle;
}
