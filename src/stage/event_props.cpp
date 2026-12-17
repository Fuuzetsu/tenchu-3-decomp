#include "event_props.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage_props.h"
#include "view.h"

void releaseEventProp(void *task)
{
    EventProp *prop = (EventProp *)task;
    switch (prop->phase) {
    case 0:
        releaseLegacyModel(&prop->model);
        ++prop->phase;
        break;
    default:
        destroyTask((Task *)task);
    }
}

#define RETIRE_PROP() \
    prop->phase = 0; \
    prop->update = releaseEventProp; \
    prop->alternate = 0

void drawEquippedProp(void *task)
{
    EventProp *prop = (EventProp *)task;
    switch (prop->phase) {
    case 0:
        initLegacyItem(&prop->model, 0, 0, prop->file, 0);
        prop->model.flags |= 2;
        initBaseMotion(&prop->model, 0);
        attachModel(&prop->model, &prop->actor->lighting, prop->joint, 0);
        prop->alternate = drawEquippedProp;
        ++prop->phase;
    case 1:
        if (prop->state == PropFinished || !(missionFlags & SceneRunning)) {
            RETIRE_PROP();
            break;
        }
        prop->model.nearest[0] = prop->actor->lighting.nearest[0];
        prop->model.nearest[1] = prop->actor->lighting.nearest[1];
        prop->model.nearest[2] = prop->actor->lighting.nearest[2];
        prop->model.nearest[3] = prop->actor->lighting.nearest[3];
        prop->model.ambientIndex = prop->actor->lighting.ambientIndex;
        advanceModelAnimation(&prop->model);
        drawModel(&prop->model, 2);
    }
}

#define LOAD_PROP() \
    if (prop->effect) \
        initLegacyItem(&prop->model, (int *)stageEffectData, 0, prop->file, 0); \
    else \
        initLegacyItem(&prop->model, (int *)stageObjectData, 0, prop->file, 1)

// Both variants switch to drawAttachedProp on alternate updates.
#define ATTACHED_PROP(name, mode) \
    void name(void *task) \
    { \
        EventProp *prop = (EventProp *)task; \
        switch (prop->phase) { \
        case 0: \
            LOAD_PROP(); \
            initBaseMotion(&prop->model, 0); \
            attachModel(&prop->model, &prop->actor->lighting, prop->joint, 0); \
            prop->alternate = drawAttachedProp; \
            ++prop->phase; \
        case 1: \
            if (!(missionFlags & SceneRunning)) { \
                RETIRE_PROP(); \
                break; \
            } \
            if (!prop->state) \
                break; \
            ++prop->phase; \
        case 2: \
            if (prop->state == PropFinished || !(missionFlags & SceneRunning)) { \
                RETIRE_PROP(); \
                break; \
            } \
            advanceModelAnimation(&prop->model); \
            updateModelBounds(&prop->model); \
            drawModel(&prop->model, mode); \
        } \
    }

ATTACHED_PROP(drawAttachedProp, 0x800)
ATTACHED_PROP(drawLayeredProp, 0x7000)

#define PLACED_PROP(name, owner) \
    void name(void *task) \
    { \
        EventProp *prop = (EventProp *)task; \
        switch (prop->phase) { \
        case 0: \
            LOAD_PROP(); \
            prop->model.flags |= 2; \
            prop->model.position.x = prop->placement.x; \
            prop->model.position.y = prop->placement.y; \
            prop->model.position.z = prop->placement.z; \
            prop->model.rotation.y = prop->placement.w; \
            prop->alternate = name; \
            ++prop->phase; \
        case 1: \
            if (prop->owner->propState[prop->index] == PropFinished || !(missionFlags & SceneRunning)) { \
                RETIRE_PROP(); \
                break; \
            } \
            if (prop->owner->propState[prop->index]) { \
                advanceModelAnimation(&prop->model); \
                updateModelBounds(&prop->model); \
                drawModel(&prop->model, 0x800); \
            } \
        } \
    }

PLACED_PROP(drawActorProp, actor)
PLACED_PROP(drawSceneProp, manager)

void updatePropLight(void *task)
{
    EventPropLight *light = (EventPropLight *)task;
    LightPreset lightData;
    Matrix4 joint, matrix;
    Vec4 pos;
    if (light->state == PropFinished || !(missionFlags & SceneRunning)) {
        enableLight(light->index, 0);
        destroyTask((Task *)task);
        return;
    }
    if (!light->state)
        return;

    // The script stores a joint number but the light always follows joint 5.
    setOrigin(&pos);
    attachmentMatrix(&joint, &light->actor->lighting, 5, 0);
    translateMatrix(&matrix, &identity, &light->offset);
    multiplyMatrices(&matrix, &joint, &matrix);
    applyMatrix(&pos, &matrix, &pos);
    lightData.x = pos.x;
    lightData.y = pos.y;
    lightData.z = pos.z;
    lightData.red = light->red;
    lightData.green = light->green;
    lightData.blue = light->blue;
    lightData.radius = light->radius;
    lightData.enabled = 1;
    lightData.mode = 0;
    lightData.flags = 0;
    loadLight(light->index, &lightData);
}
