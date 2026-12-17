#include "stealth.h"
#include "actor_events.h"
#include "model_draw.h"
#include "model_motion.h"
#include "projection.h"
#include "screen.h"
#include "settings.h"
#include "view.h"

void redrawHeart(void *data)
{
    HeartEffect *work = (HeartEffect *)data;
    if (regionalEffectMode <= 1) {
        advanceModelAnimation(&work->model);
        updateModelBounds(&work->model);
        drawModel(&work->model, 0x1002);
    }
}

void updateHeart(void *data)
{
    HeartEffect *work = (HeartEffect *)data;
    Matrix4 basis;
    Vec4 offset;
    float pulse;
    switch (work->phase) {
    case 0:
        initLegacyItem(&work->model, 0, 0, 70, 0);
        ++work->phase;
    case 1:
        work->alternate = redrawHeart;
        work->model.unknown166 = 30;
        zeroVector(&work->model.rotation);
        work->model.rotation.x = 3.1415927f;
        zeroVector(&work->model.position);
        work->model.position.y = 4;
        work->model.position.w = 1;
        attachModel(&work->model, &work->actor->lighting, work->joint, 0);
        work->model.viewDetail[1] = 128;
        work->model.viewDetail[0] = 128;
        initBaseMotion(&work->model, 0);
        work->unknown1cc = 0;
        work->beat = 0;
        work->unknown1d0 = 0.2f;
        work->cutDelay = 0;
        ++work->phase;
    case 2:
        if (stageSignals & EndStage) {
            work->alternate = 0;
            work->phase = 100;
            break;
        }
        work->remaining -= 1;
        if (work->actor->action != work->action || work->remaining < 1) {
            work->alternate = 0;
            work->phase = 100;
            break;
        }
        if (--work->cutDelay < 0) {
            if (regionalEffectMode <= 1) {
                jointPosition(&offset, &work->actor->lighting, 5);
                subtractVector(&offset, &primaryCamera->eye, &offset);
                normalizeXYZ(&offset);
                applyRotationY(&basis, &identity, wrapAngle(randomUnit() * 6.2831855f));
                setProjection(&basis);
                transformVectorInPlace(&offset);
                createCutEffect(work->actor, &work->actor->lighting, 5, &offset, 0);
            }
            work->cutDelay = randomBelow(40) + 10;
        }
        pulse = 1;
        switch (work->beat) {
        case 0:
            pulse = 1.2f;
            work->beatDelay = 40;
            ++work->beat;
            break;
        case 1:
            pulse = 1.18f;
            ++work->beat;
            break;
        case 2:
            pulse = 1.16f;
            ++work->beat;
            break;
        case 3:
            if (--work->beatDelay < 0)
                work->beat = 0;
            break;
        }
        applyRotationX(&work->model.transform, &identity, work->model.rotation.x);
        applyRotationY(&work->model.transform, &work->model.transform, work->model.rotation.y);
        setTranslation(&work->model.transform, &work->model.position);
        attachmentMatrix(&basis, work->model.parent, work->model.parentJoint, work->model.attachmentMode);
        multiplyMatrices(&work->model.transform, &basis, &work->model.transform);
        scaleMatrixInPlace(&work->model.transform, pulse);
        resetJointWorld(&work->model);
        updateModelBounds(&work->model);
        if (regionalEffectMode <= 1)
            drawModel(&work->model, 0x1002);
        break;
    case 100:
        releaseLegacyModel(&work->model);
        ++work->phase;
        break;
    case 101:
        destroyTask((Task *)data);
    }
}

Task *createHeart(Actor *actor, int joint, float duration)
{
    HeartEffect *work = 0;
    if (regionalEffectMode == 4)
        return work;
    work = (HeartEffect *)createTask(updateHeart, 20000, sizeof(HeartEffect), "Heart");
    if (work) {
        work->remaining = duration * (gameFlags & Timing50Hz ? 0.83f : 1.0f);
        work->action = actor->action;
        work->actor = actor;
        work->joint = joint;
        work->phase = 0;
        work->unknown1d6 = 0;
    }
    return work;
}
