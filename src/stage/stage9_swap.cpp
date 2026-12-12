#include "model_draw.h"
#include "stage_resources.h"

void startStage9Swap(signed char *ready)
{
    StageLoad *load;
    if (stageLayout < 2) {
        load = (StageLoad *)createTask(updateStage9Swap, 4096, sizeof(StageLoad), "E-Read");
        load->request = 0;
        load->modelPhase = 0;
        load->phase = 0;
        load->scene = stageLayout;
        load->ready = ready;
        load->loaded = 0;
        load->unknown1080 = 0;
        *ready = 0;
        switch (stageLayout) {
        case 0:
            releaseModelRequests(stage9Base);
            releaseModelResource(100);
            break;
        case 1:
            releaseModelRequests(stage9OtherBase);
            releaseModelResource(100);
        }
    } else {
        *ready = 1;
    }
}

void updateStage9Swap(void *task)
{
    StageLoad *load = (StageLoad *)task;
    switch (load->phase) {
    case 0:
        switch (stageLayout) {
        case 0:
            if (loadModelRequests(load, stage9Extra))
                ++load->phase;
            break;
        case 1:
            if (loadModelRequests(load, stage9OtherExtra))
                ++load->phase;
        }
        break;
    case 1:
        *load->ready = 1;
        destroyTask(load);
        break;
    }
}
