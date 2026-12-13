#include "cut_debris.h"
#include "linkage.h"
#include "mission_event.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage_props.h"

DATA_SECTION int rubbleFiles[7] = {441, 442, 443, 444, 445, 446, 447};

#define DROP_RUBBLE(xPos, yPos, zPos, offset, index) \
    position.x = xPos; \
    position.y = yPos; \
    position.z = zPos; \
    position.w = 1; \
    createRubble(&position, floor, offset, index)

void createRubbleGroup()
{
    float floor = -1000;
    Vec4 position;
    DROP_RUBBLE(1450, -1500, -2100, 0x5dac0, 0);
    DROP_RUBBLE(1570, -2000, -1930, 0x5e420, 1);
    DROP_RUBBLE(1550, -2400, -2050, 0x5ed80, 2);
    DROP_RUBBLE(1400, -5000, -2250, 0x5f6e0, 3);
    DROP_RUBBLE(1520, -3000, -1900, 0x60040, 4);
    DROP_RUBBLE(1580, -3500, -2150, 0x61280, 5);
    DROP_RUBBLE(1450, -3200, -2000, 0x61be0, 6);
}

Rubble *createRubble(const Vec4 *position, float floor, unsigned offset, int index)
{
    Rubble *current;
    int i;
    if (currentStage != 9 || stageLayout != 1)
        return 0;
    current = (Rubble *)createTask(updateRubble, 7000, sizeof(Rubble), "Rubble");
    if (current) {
        current->alternate = drawRubble;
        current->group = 17;
        initLegacyItem(&current->model, (const int *)(stageEffectData + offset), 0, rubbleFiles[index], 1);
        copyVector(&current->model.position, position);
        current->floor = floor;
        zeroVector(&current->velocity);
        current->phase = 0;
        for (i = 0; i < 8; ++i)
            current->sprites.phase[i] = 0;
    }
    return current;
}

void updateRubble(void *data)
{
    Rubble *current = (Rubble *)data;
    if (((stageSignals & EndStage) || !(missionFlags & SceneRunning)) && current->phase < 100)
        current->phase = 100;
    if (current->model.position.y < current->floor) {
        if (current->velocity.y < 20)
            current->velocity.y += 0.4f;
        addVector(&current->model.position, &current->model.position, &current->velocity);
    }
    switch (current->phase) {
    case 100:
        ++current->phase;
        break;
    case 101:
        releaseLegacyModel(&current->model);
        destroyTask((Task *)data);
        return;
    }
    stepRubbleDust(current, &current->sprites);
    drawRubble(data);
}

void drawRubble(void *data)
{
    Rubble *current = (Rubble *)data;
    if (current->phase < 100) {
        advanceModelAnimation(&current->model);
        updateModelBounds(&current->model);
        drawModel(&current->model, 2);
    }
    drawRubbleDust(current, &current->sprites);
}
