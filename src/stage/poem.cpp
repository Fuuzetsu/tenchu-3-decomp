#include "poem.h"

extern "C" float sinf(float radians);

Task *createPoem()
{
    Poem *poem = (Poem *)createTask(updatePoem, 23000, sizeof(Poem), "poem");
    if (poem) {
        poem->alternate = drawPoem;
        poem->group = 17;
        poem->phase = 0;
        poem->frame = 0;
        poem->stop = 0;
    }
    return poem;
}

// The leading edge consists of five strips. The newest
// position leads four older samples toward the left. The right edge
// stays fixed at the last fully exposed column.
#define REVEAL_COLUMN(start, finish)                                          \
    poem->edge[4] = poem->edge[3];                                            \
    poem->edge[3] = poem->edge[2];                                            \
    poem->edge[2] = poem->edge[1];                                            \
    poem->edge[1] = poem->edge[0];                                            \
    if (poem->angle < 90)                                                     \
        poem->edge[0] = (start) - sinf(poem->angle * 0.017453292f) * poem->columnWidth;\
    else                                                                      \
        poem->edge[0] = (finish);                                             \
    if (poem->angle < 90)                                                     \
        poem->angle += 5;                                                     \
    ++poem->frame

#define SET_BODY(x)                                                           \
    poem->left = (x);                                                         \
    poem->top = 45;                                                           \
    poem->right = 575;                                                        \
    poem->bottom = 301;                                                       \
    poem->u -= 0.2f

#define FINISH_COLUMN(x)                                                      \
    SET_BODY(x);                                                              \
    poem->edge[0] = poem->edge[1] = poem->edge[2] =                           \
        poem->edge[3] = poem->edge[4] = poem->edge[5] = (x);                  \
    poem->angle = 0;                                                          \
    ++poem->phase

void updatePoem(void *task)
{
    Poem *poem = (Poem *)task;
    if ((stageSignals & EndStage) || poem->stop) {
        destroyTask(poem);
        return;
    }
    switch (poem->phase) {
    case 0:
        poem->layers = 0;
        poem->left = 575;
        poem->top = 45;
        poem->right = 575;
        poem->bottom = 301;
        poem->alpha = 255;
        poem->columnWidth = 51.2f;
        poem->height = 256;
        poem->u = 1;
        poem->edge[5] = 575;
        poem->edge[4] = 575;
        poem->edge[3] = 575;
        poem->edge[2] = 575;
        poem->edge[1] = 575;
        poem->edge[0] = 575;
        poem->angle = 0;
        ++poem->phase;
        // Count the initial update as the first frame of the delay.
    case 1:
        ++poem->frame;
        if (poem->frame == 20)
            ++poem->phase;
        break;
    case 2:
        poem->layers |= PoemEdge;
        REVEAL_COLUMN(575.0f, 575.0f - poem->columnWidth);
        if (poem->frame == 44) {
            poem->layers |= PoemBody;
            FINISH_COLUMN(575.0f - poem->columnWidth);
        }
        break;
    case 3:
        REVEAL_COLUMN(575.0f - poem->columnWidth, 575.0f - poem->columnWidth * 2);
        if (poem->frame == 68) {
            FINISH_COLUMN(575.0f - poem->columnWidth * 2);
        }
        break;
    case 4:
        REVEAL_COLUMN(575.0f - poem->columnWidth * 2, 575.0f - poem->columnWidth * 3);
        if (poem->frame == 92) {
            FINISH_COLUMN(575.0f - poem->columnWidth * 3);
        }
        break;
    case 5:
        REVEAL_COLUMN(575.0f - poem->columnWidth * 3, 575.0f - poem->columnWidth * 4);
        if (poem->frame == 116) {
            FINISH_COLUMN(575.0f - poem->columnWidth * 4);
        }
        break;
    case 6:
        REVEAL_COLUMN(575.0f - poem->columnWidth * 4, 575.0f - poem->columnWidth * 5);
        if (poem->frame == 140) {
            poem->layers = PoemBody;
            SET_BODY(319);
            ++poem->phase;
        }
        break;
    case 7:
        ++poem->frame;
        if (poem->frame == 200)
            ++poem->phase;
        break;
    case 8:
        poem->alpha -= 2.125f;
        if (poem->alpha < 150) {
            poem->columnWidth += 0.35428572f;
            poem->height += 1.7714286f;
            poem->left = poem->right - poem->columnWidth * 5;
            poem->bottom = poem->top + poem->height;
        }
        ++poem->frame;
        if (poem->frame == 320)
            poem->stop = 1;
        break;
    }
    drawPoem(task);
}
