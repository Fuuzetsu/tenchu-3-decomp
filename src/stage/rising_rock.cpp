#include "cut_quad.h"
#include "cut_wave.h"
#include "model_draw.h"
#include "model_motion.h"
#include "replay_effects.h"
#include "screen.h"
#include "send_effect.h"

Task *createRock(Vec4 *position)
{
    RisingRock *current;
    int i;
    RECORD_POINT_EFFECT(96, position);
    current = (RisingRock *)createTask(updateRock, 23000, sizeof(RisingRock), "Rock");
    if (current) {
        current->alternate = drawRock;
        current->group = 17;
        copyVector(&current->center, position);
        current->phase = 0;
        current->life = 90;
        for (i = 0; i < 40; ++i)
            current->columns.phase[i] = 0;
    }
    return current;
}

void updateRock(void *data)
{
    RisingRock *current = (RisingRock *)data;
    if ((stageSignals & EndStage) || !current->life) {
        if (current->phase < 100)
            current->phase = 100;
    }
    switch (current->phase) {
    case 0:
        initLegacyItem(&current->model, 0, 0, 68, 0);
        copyVector(&current->model.position, &current->center);
        current->model.position.y += 200;
        current->timer = 5;
        ++current->phase;
        break;
    case 1:
        if (current->timer)
            --current->timer;
        else {
            current->timer = 9;
            ++current->phase;
        }
        break;
    case 2:
        current->model.position.y -= 20;
        if (current->timer)
            --current->timer;
        else {
            current->timer = 20;
            ++current->phase;
        }
        break;
    case 3:
        if (current->timer)
            --current->timer;
        else
            ++current->phase;
        break;
    case 4:
        current->model.position.y += 5;
        break;
    case 100:
        ++current->phase;
        break;
    case 101:
        releaseLegacyModel(&current->model);
        destroyTask((Task *)data);
        return;
    }
    updateRockColumns(current, &current->columns);
    drawRock(data);
    if (current->life)
        --current->life;
}

void drawRock(void *data)
{
    RisingRock *current = (RisingRock *)data;
    if (!current->phase)
        return;
    if (current->phase >= 100)
        return;
    advanceModelAnimation(&current->model);
    updateModelBounds(&current->model);
    drawModel(&current->model, 2);
    drawRockColumns(current, &current->columns);
}

#define ROCK_COLUMNS

void updateRockColumns(RisingRock *effect, RockColumns *columns)
#include "rising_columns.inl"

void drawRockColumns(RisingRock *rock, RockColumns *columns)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderRockColumns(rock, columns, i);
}

void renderRockColumns(RisingRock *rock, RockColumns *columns, int screen)
#include "rising_columns_draw.inl"
