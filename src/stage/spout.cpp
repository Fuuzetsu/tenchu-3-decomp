#include "cut_quad.h"
#include "screen.h"
#include "send_effect.h"
#include "spout.h"

Task *createSpout(Vec4 *position, float size, unsigned first, unsigned second)
{
    Spout *current;
    int i;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 31;
        packEffectPosition(event.value, position);
        event.value[3] = (short)size;
        event.value[4] = (short)((first & 0xffff00) >> 8);
        event.value[5] = (short)(((first & 0xff) << 8) | ((second & 0xff0000) >> 16));
        event.value[6] = (short)(second & 0xffff);
        recordEffect(&event, 1);
    }
    current = (Spout *)createTask(updateSpout, 23000, sizeof(Spout), "Spout");
    if (current) {
        current->alternate = drawSpout;
        current->group = 17;
        copyVector(&current->center, position);
        current->radius = size;
        current->first = first & 0xffffff;
        current->second = second & 0xffffff;
        current->life = 70;
        current->dim = 0;
        for (i = 0; i < 32; ++i)
            current->columns.phase[i] = 0;
    }
    return current;
}

void updateSpout(void *data)
{
    Spout *current = (Spout *)data;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    updateSpoutColumns(current, &current->columns);
    drawSpout(data);
    if (current->life)
        --current->life;
}

void drawSpout(void *data)
{
    Spout *current = (Spout *)data;
    drawSpoutColumns(current, &current->columns);
}

void updateSpoutColumns(Spout *effect, SpoutColumns *columns)
{
    int i;
    Vec4 offset;
    float angle, range;
    for (i = 0; i < 32; ++i) {
        switch (columns->phase[i]) {
        case 0:
            range = randomUnit() * effect->radius;
            angle = (randomUnit() + -0.5f) * 6.2831855f;
            offset.x = sine(angle) * range;
            offset.y = effect->radius * 0.25f;
            offset.z = cosine(angle) * range;
            offset.w = 1;
            addVector(&columns->position[i], &offset, &effect->center);
            copyVector(&columns->base[i], &columns->position[i]);
            zeroVector(&columns->velocity[i]);
            columns->velocity[i].y = -(effect->radius * 2 - range) * 0.07f;
            columns->tile[i] = (short)randomBelow(4);
            columns->size[i] = randomUnit() * (effect->radius * 0.1f) + effect->radius * 0.3f;
            columns->timer[i] = (short)randomBelow(50);
            ++columns->phase[i];
            break;
        case 1:
            if (columns->velocity[i].y < -(effect->radius * 0.003f))
                columns->velocity[i].y += effect->radius * 0.003f;
            addVector(&columns->position[i], &columns->position[i], &columns->velocity[i]);
            columns->position[i].y -= effect->radius * 0.02f;
            columns->size[i] += effect->radius * 0.01f;
            columns->alpha[i] = (unsigned char)(columns->timer[i] * 4);
            if (columns->timer[i])
                --columns->timer[i];
            else if (effect->life > 50)
                columns->phase[i] = 0;
        }
    }
}

void drawSpoutColumns(Spout *effect, SpoutColumns *columns)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderSpoutColumns(effect, columns, i);
}

#define SPOUT_COLUMNS
void renderSpoutColumns(Spout *effect, SpoutColumns *columns, int screen)
#include "rising_columns_draw.inl"
