#include "controller.h"
#include "linkage.h"
#include "model.h"
#include "model_draw.h"
#include "save.h"
#include "stage.h"
#include "stage_resources.h"
#include "texture_cache.h"

DATA_SECTION ModelRequest mergedModels[24] = {};

#include "multiplayer_load.inl"
#define COOPERATIVE
#include "multiplayer_load.inl"
#undef COOPERATIVE

// Stage 21 preloads the first two pairs. Each replacement uses the
// same side as the pair two positions earlier.
DATA_SECTION short stage21Pairs[6][2] = {
    {23, 30}, {20, -1}, {19, 3}, {16, 17}, {14, 13}, {0, 0}
};
DATA_SECTION int evenFirstSource = 0;
DATA_SECTION int evenSecondSource = 0;
DATA_SECTION int oddFirstSource = 0;
DATA_SECTION int oddSecondSource = 0;

int loadStage21Resources(StageLoad *load)
{
    int done = 0;
    ModelRequest players[24];
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
        evenFirstSource = evenSecondSource = oddFirstSource = oddSecondSource = 0;
    case 1:
        if (!load->loaded)
            break;
        if (textureCache.loadGroup("multi_texture_ST11.con", 0x200000))
            ++load->phase;
        break;
    case 2:
        load->loaded = 1;
        if (!onlineSessionActive()) {
            if (textureCache.loadGroup("multi_moji_E.con", 0x200000))
                ++load->phase;
        } else {
            ++load->phase;
        }
        load->modelPhase = 0;
        break;
    case 3:
        if (!load->loaded)
            break;
        ++load->phase;
        break;
    case 4:
        mergeModelRequests(players, selectedModels(stageLayout), selectedModels(secondLayout));
        mergeModelRequests(mergedModels, coopModels[1], players);
        ++load->phase;
        load->request = 0;
        load->modelPhase = 0;
    case 5:
        if (loadModelRequests(load, mergedModels))
            ++load->phase;
        break;
    case 6:
        ++load->phase;
    case 7:
        if (!loadSelectedModel(load, evenFirstSource, stage21Pairs[0][0], 0))
            break;
        ++load->phase;
        break;
    case 8:
        if (stage21Pairs[0][1] != -1 && !loadSelectedModel(load, evenSecondSource, stage21Pairs[0][1], 0))
            break;
        ++load->phase;
        break;
    case 9:
        if (!loadSelectedModel(load, oddFirstSource, stage21Pairs[1][0], 0))
            break;
        ++load->phase;
        break;
    case 10:
        if (stage21Pairs[1][1] != -1 && !loadSelectedModel(load, oddSecondSource, stage21Pairs[1][1], 0))
            break;
        ++load->phase;
        break;
    case 11:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage21Resources()
{
    int i;
    evenFirstSource = evenSecondSource = oddFirstSource = oddSecondSource = 0;
    for (i = 0; i < 6; ++i) {
        if (stage21Pairs[i][0] != -1)
            releaseModelResource(stage21Pairs[i][0]);
        if (stage21Pairs[i][1] != -1)
            releaseModelResource(stage21Pairs[i][1]);
    }
    textureCache.releaseGroup("multi_texture_ST11.con");
    if (!onlineSessionActive())
        textureCache.releaseGroup("multi_moji_E.con");
    return releaseModelRequests(mergedModels);
}

void startStage21Pair(int pair, signed char *ready)
{
    StageLoad *load;
    if (pair < 6) {
        load = (StageLoad *)createTask(updateStage21Pair, 4096, sizeof(StageLoad), "B-Read");
        load->modelPhase = 0;
        load->phase = 0;
        load->scene = (unsigned short)pair;
        load->ready = ready;
        load->loaded = 0;
        load->unknown1080 = 0;
        *ready = 0;
    } else {
        *ready = 1;
    }
}

void updateStage21Pair(void *task)
{
    StageLoad *load = (StageLoad *)task;
    int first = load->scene & 1 ? oddFirstSource : evenFirstSource;
    int secondary = load->scene & 1 ? oddSecondSource : evenSecondSource;
    int modelId;
    switch (load->phase) {
    case 0:
        if (load->scene > 1) {
            int previous = stage21Pairs[load->scene - 2][1];
            releaseModelResource(stage21Pairs[load->scene - 2][0]);
            if (!(progress.flags[1] & 1) && modelResources[2].model && previous == 3) {
                // Retain slot 3 when the player needs it.
            } else if (previous != -1) {
                releaseModelResource(stage21Pairs[load->scene - 2][1]);
            }
        }
        ++load->phase;
        gameFlags |= 0x1000000;
        break;
    case 1:
        modelId = stage21Pairs[load->scene][0];
        if (modelId != -1 && !loadSelectedModel(load, first, modelId, 0))
            break;
        ++load->phase;
        break;
    case 2:
        modelId = stage21Pairs[load->scene][1];
        if (modelId != -1 && !loadSelectedModel(load, secondary, modelId, 0))
            break;
        ++load->phase;
        gameFlags &= ~0x1800000;
        break;
    case 3:
        *load->ready = 1;
        destroyTask(load);
        break;
    }
}
