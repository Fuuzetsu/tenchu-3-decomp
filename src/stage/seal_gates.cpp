#include "actor_events.h"
#include "audio.h"
#include "body_list.h"
#include "camera_control.h"
#include "fade.h"
#include "linkage.h"
#include "mission_event.h"
#include "model_draw.h"
#include "model_motion.h"
#include "pause.h"
#include "stage.h"
#include "stage_scenery.h"
#include "stage_transition.h"

DATA_SECTION int sealGateFiles[] = {346, 347, 348, 349, 350, 351, 352, 353, 0};
DATA_SECTION DoorTravel sealGates[] = {
    {{5954.244f, -1876.0082f, -2054.641f, 1}, {5954.244f, -1427.343f, -2054.641f, 1},
        0, 0, 7392, 28},
    {{7554.732f, -973.4053f, -6049.2856f, 1}, {7554.732f, -527.3317f, -6049.2856f, 1},
        0, 0, 6336, 24},
    {{5336.56f, -1839.4005f, -12250.48f, 1}, {5336.56f, -1391.281f, -12250.48f, 1},
        0, 0, 5280, 16},
    {{989.9819f, -1876.8165f, -12809, 1}, {989.9819f, -1425.892f, -12809, 1},
        0, 0, 4224, 32},
    {{3997.574f, -1876.4088f, -13654.34f, 1}, {3997.574f, -1427.432f, -13654.34f, 1},
        0, 0, 3168, 0},
    {{3047.075f, -1855.3057f, -11947.63f, 1}, {3047.075f, -1406.606f, -11947.63f, 1},
        0, 0, 1056, 0},
    {{7943.137f, -974.7417f, -6650.198f, 1}, {7943.137f, -526.0017f, -6650.198f, 1},
        0, 0, 2112, 0},
    {{3651.572f, -1857.0239f, -10645.24f, 1}, {3651.572f, -1408.064f, -10645.24f, 1},
        0, 0, 0, 0}
};

#define CHECK_MECHANISM() \
    StageMechanism *gate = (StageMechanism *)task; \
    if (stageSignals & EndStage) { \
        gate->phase = 0; \
        gate->update = releaseStageMechanism; \
        gate->alternate = 0; \
        return; \
    } \
    if (!stageActive) \
        return

#define DRAW_MECHANISM() \
    advanceModelAnimation(&gate->model); \
    updateModelBounds(&gate->model); \
    drawModel(&gate->model, 2)

void updateStage5Wall(void *task)
{
    CHECK_MECHANISM();
    if (gate->event <= stageEventIndex) {
        gate->geometry->flags &= ~GroupDisabled;
        copyVector(&gate->model.position, &gate->travel->end);
    } else {
        gate->geometry->flags |= GroupDisabled;
        copyVector(&gate->model.position, &gate->travel->start);
    }
    DRAW_MECHANISM();
}

void updateSealGate(void *task)
{
    CHECK_MECHANISM();
    switch (gate->phase) {
    case 0:
        if (gate->area == currentArea)
            gate->index = 1;
        else if (gate->reverseArea == currentArea)
            gate->index = 0;
        else
            break;
        gate->geometry->flags &= ~GroupDisabled;
        playPositionSound(0xc73, &gate->model.position);
        gate->speed = 0;
        ++gate->phase;
        // Closure begins on the same tick as entry.
    case 1:
        gate->model.position.y += 2.0f + gate->speed;
        if (gate->model.position.y >= gate->travel->end.y) {
            gate->model.position.y = gate->travel->end.y;
            if (gate->index)
                shakeCamera(-1, 1, 0, &gate->model.position);
            gate->latched = 1;
            ++gate->phase;
            requestCheckpoint();
        } else
            gate->speed += 1.5f;
        break;
    case 2:
        if (gate->latched)
            break;
        if (!stage5EventGate(gate->slot))
            break;
        if (!stageLayout && gate->slot == 3 && !carriedCount(ItemCodeBase + 52, &playerActors[0]->bag))
            break;
        gate->geometry->flags |= GroupDisabled;
        playPositionSound(0xc73, &gate->model.position);
        gate->speed = 0;
        ++gate->phase;
        break;
    case 3:
        gate->model.position.y -= 2.0f + gate->speed;
        if (gate->model.position.y <= gate->travel->start.y) {
            gate->model.position.y = gate->travel->start.y;
            shakeCamera(-1, 1, 0, &gate->model.position);
            gate->phase = 0;
            requestCheckpoint();
        } else
            gate->speed += 1.5f;
    }
    DRAW_MECHANISM();
}

void drawSealGate(void *task)
{
    StageMechanism *gate = (StageMechanism *)task;
    if (!stageActive)
        return;
    DRAW_MECHANISM();
}

void updateSealStone(void *task)
{
    CHECK_MECHANISM();
    switch (gate->phase) {
    case 0:
        if (gate->source) {
            if (gate->contactType) {
                unregisterSecondaryBody(gate);
                gate->geometry->flags |= GroupDisabled;
                playActorSound(35, gate);
                ++gate->phase;
                stageEventFlags &= ~(0x100 << gate->slot);
                startFade(15, FromWhite);
            }
            gate->source = 0;
        }
        DRAW_MECHANISM();
        break;
    case 1:
        ++gate->phase;
    }
}

#undef CHECK_MECHANISM
#undef DRAW_MECHANISM

void createSealStone(CollisionGroup *geometry)
{
    StageMechanism *current;
    Vec4 angles, body, span;
    float r;
    current = (StageMechanism *)createTask(updateSealStone, 7000, sizeof(StageMechanism), "SStn");
    current->geometry = geometry;
    current->phase = 0;
    current->slot = geometry->type;
    initLegacyItem(&current->model, (int *)(stageObjectData + 0x3c90), 0, 356, 1);
    current->model.position.x = current->geometry->origin.x;
    current->model.position.y = current->geometry->origin.y;
    current->model.position.z = current->geometry->origin.z;
    current->model.position.w = 1;
    current->alternate = updateSealStone;
    current->group = 16;
    span.x = geometry->max.x - geometry->min.x;
    span.y = geometry->max.y - geometry->min.y + 50.0f;
    span.z = geometry->max.z - geometry->min.z;
    span.w = 1;
    scaleXYZ(&body, &span, 0.5f);
    r = body.x;
    body.x += geometry->min.x;
    body.y = geometry->max.y;
    body.z += geometry->min.z;
    // Like the stage 4 cylinders, the stone ignores the scratch rotation.
    initBody(current, &body, &angles, r, -(span.y - 10.0f), 20000);
    registerSecondaryBody(current);
}

#define LOAD_GATE() \
    initLegacyItem(&current->model, (int *)(stageObjectData + current->travel->offset), \
                   0, sealGateFiles[variant], 1)

#define EVENT_WALL(trigger) \
    current = (StageMechanism *)createTask(updateStage5Wall, 7000, sizeof(StageMechanism), "EvWall"); \
    current->alternate = updateStage5Wall; \
    current->group = 16; \
    current->event = trigger; \
    current->travel = &sealGates[variant]; \
    LOAD_GATE(); \
    copyVector(&current->model.position, &current->travel->start); \
    current->geometry = geometry

#define MOVING_GATE() \
    current = (StageMechanism *)createTask(updateSealGate, 7000, sizeof(StageMechanism), "EvWall"); \
    current->alternate = drawSealGate; \
    current->group = 16; \
    current->travel = &sealGates[variant]; \
    current->geometry = geometry; \
    current->latched = 0; \
    current->slot = geometry->type

#define GATE_AREAS(front, back) \
    current->area = front; \
    current->reverseArea = back

#define SIDE_GATES() \
    switch (variant) { \
    case 4: GATE_AREAS(26, 28); break; \
    case 5: GATE_AREAS(28, 26); break; \
    case 6: GATE_AREAS(27, 255); break; \
    case 7: GATE_AREAS(25, 255); break; \
    default: GATE_AREAS(255, 255); \
    }

#define CLOSED_GATE(state) \
    copyVector(&current->model.position, &current->travel->end); \
    current->phase = state

#define OPEN_GATE() \
    geometry->flags |= GroupDisabled; \
    copyVector(&current->model.position, &current->travel->start); \
    current->phase = 0

int handleProp5(CollisionGroup *geometry, unsigned char variant)
{
    StageMechanism *current;
    if (!stageLayout) {
        switch (variant) {
        case 0:
            EVENT_WALL(2);
            return 1;
        case 1: case 2: case 3:
            MOVING_GATE();
            switch (variant) {
            case 1: GATE_AREAS(29, 255); break;
            case 2: GATE_AREAS(30, 255); break;
            case 3: GATE_AREAS(31, 255); break;
            default: GATE_AREAS(255, 255);
            }
            LOAD_GATE();
            if (variant == 1) {
                CLOSED_GATE(2);
            } else {
                OPEN_GATE();
            }
            return 1;
        case 4: case 5: case 6: case 7: case 8:
            geometry->flags |= GroupDisabled;
            return 1;
        }
    } else if (stageLayout == 1) {
        switch (variant) {
        case 0: case 4: case 5: case 6: case 7:
            MOVING_GATE();
            SIDE_GATES();
            LOAD_GATE();
            if (!variant) {
                CLOSED_GATE(100);
            } else if (!geometry->type || geometry->type == 1) {
                CLOSED_GATE(2);
            } else {
                OPEN_GATE();
                current->latched = 1;
            }
            return 1;
        case 1:
            EVENT_WALL(1);
            return 1;
        case 2: case 3:
            geometry->flags |= GroupDisabled;
            return 1;
        case 8:
            createSealStone(geometry);
            return 1;
        }
    } else {
        switch (variant) {
        case 0: case 4: case 5: case 6: case 7:
            MOVING_GATE();
            SIDE_GATES();
            LOAD_GATE();
            if (!variant) {
                CLOSED_GATE(100);
            } else {
                OPEN_GATE();
            }
            return 1;
        case 1: case 2: case 3: case 8:
            geometry->flags |= GroupDisabled;
            return 1;
        }
    }
    return 0;
}

#undef OPEN_GATE
#undef CLOSED_GATE
#undef SIDE_GATES
#undef GATE_AREAS
#undef MOVING_GATE
#undef EVENT_WALL
#undef LOAD_GATE
