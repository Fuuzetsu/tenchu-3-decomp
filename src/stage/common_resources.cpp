#include "linkage.h"
#include "model.h"
#include "resource.h"
#include "screen.h"
#include "settings.h"
#include "stage.h"
#include "stage_resources.h"
#include "texture_cache.h"

extern "C" void *memcpy(void *dest, const void *src, unsigned size);
int loadEnemyStageData(int stage);
void releaseEnemyStageData();

DATA_SECTION unsigned short commonResourcesReady = 0;
DATA_SECTION unsigned char pauseMessage[256] = {};

// Offsets in AL0000.BIN and PAUSE_X.BIN, indexed by character, stage
// and language. Some languages deliberately refer to the same text.
DATA_SECTION unsigned pauseOffsets[3][9][7] = {
    {
        {8656, 8768, 8912, 9104, 9440, 9280, 8768},
        {9616, 9712, 9856, 10000, 10320, 10176, 9712},
        {10496, 10608, 10752, 10912, 11232, 11072, 10608},
        {11392, 11504, 11664, 11840, 12144, 12000, 11504},
        {12320, 12416, 12528, 12672, 12976, 12832, 12416},
        {13104, 13200, 13392, 13600, 14016, 13824, 13200},
        {14208, 14320, 14464, 14624, 14928, 14784, 14320},
        {15088, 15200, 15344, 15488, 15760, 15632, 15200},
        {15904, 16000, 16160, 16336, 16688, 16512, 16000},
    },
    {
        {0, 112, 288, 496, 880, 688, 112},
        {1072, 1200, 1344, 1536, 1872, 1712, 1200},
        {2064, 2160, 2336, 2512, 2880, 2704, 2160},
        {3056, 3168, 3328, 3504, 3840, 3664, 3168},
        {4000, 4096, 4224, 4416, 4784, 4624, 4096},
        {4960, 5072, 5232, 5440, 5808, 5632, 5072},
        {6000, 6112, 6256, 6400, 6704, 6560, 6112},
        {6848, 6960, 7088, 7232, 7552, 7392, 6960},
        {7696, 7792, 7952, 8128, 8480, 8304, 7792},
    },
    {
        {16864, 16976, 17120, 17296, 17632, 17456, 16976},
        {17792, 17840, 17872, 17904, 17968, 17936, 17840},
        {18000, 18112, 18256, 18432, 18800, 18624, 18112},
        {18976, 19088, 19216, 19376, 19696, 19536, 19088},
        {19856, 19968, 20112, 20272, 20640, 20480, 19968},
        {20800, 20912, 21040, 21200, 21520, 21360, 20912},
        {21664, 21792, 21952, 22128, 22496, 22320, 21792},
        {22672, 22720, 22752, 22784, 22848, 22816, 22720},
        {22880, 22928, 22960, 22992, 23056, 23024, 22928},
    },
};

DATA_SECTION unsigned extraPauseOffsets[3][2][7] = {
    {
        {608, 608, 768, 608, 608, 608, 608},
        {944, 944, 1072, 944, 944, 944, 944},
    },
    {
        {0, 0, 144, 0, 0, 0, 0},
        {304, 304, 448, 304, 304, 304, 304},
    },
    {
        {1216, 1216, 1360, 1216, 1216, 1216, 1216},
        {1520, 1520, 1728, 1520, 1520, 1520, 1520},
    },
};

int loadCommonResources(StageLoad *load)
{
    int length;
    int ok = 0;
    int ready = ok;
    int index, extraStage;
    unsigned char *offset, *extraText;
    switch (load->phase) {
    case 0:
        if (currentStage >= 29) {
            length = 0x800;
            load->buffer = (unsigned char *)allocateFileBuffer(64, length);
            load->loaded = 0;
            load->modelPhase = 0;
            prepareResource(0);
            startFileRead("\\ARC\\PAUSE_X.BIN;1", load->buffer, length, (unsigned char *)&load->loaded);
        } else {
            length = 0x6000;
            load->buffer = (unsigned char *)allocateFileBuffer(64, length);
            load->loaded = 0;
            load->modelPhase = 0;
            prepareResource(0);
            startFileRead("\\ARC\\AL0000.BIN;1", load->buffer, length, (unsigned char *)&load->loaded);
        }
        ++load->phase;
    case 1:
        if (!load->loaded)
            break;
        if (textureCache.loadGroup("always.con", 0x200000))
            ++load->phase;
        break;
    case 2:
        if (textureCache.loadGroup("always1_E.con", 0x200000))
            ++load->phase;
        break;
    case 3:
        pauseMessage[0] = 0xff;
        pauseMessage[1] = 0xfe;
        if (!(gameFlags & SplitScreen) && currentStage <= 9) {
            index = currentStage;
            if (index == 9)
                index = 8;
            offset = load->buffer + pauseOffsets[stageLayout][index][gameLanguage];
            memcpy(pauseMessage, offset, sizeof(pauseMessage));
        } else if (currentStage >= 29) {
            extraStage = currentStage;
            extraText = load->buffer + extraPauseOffsets[stageLayout][extraStage - 29][gameLanguage];
            memcpy(pauseMessage, extraText, sizeof(pauseMessage));
        }
        freeFileBuffer(load->buffer);
        ++load->phase;
        break;
    case 4:
        if (textureCache.loadGroup("always2_E.con", 0x200000))
            ok = 1;
        if (ok) {
            if (!(gameFlags & SplitScreen) && (currentStage <= 9 || currentStage >= 29))
                load->phase = 5;
            else if (currentStage >= 20 && currentStage <= 25)
                load->phase = 6;
            else
                load->phase = 10;
        }
        break;
#define LOADING_ART(file) if (textureCache.loadGroup(file, 0x200000)) load->phase = 10
    case 5:
#include "loading_groups.inl"
        break;
    case 6:
#include "coop_groups.inl"
        break;
#undef LOADING_ART
    case 10:
        if (loadModelSlot(load, 84, 0))
            ++load->phase;
        break;
    case 11:
        if (loadModelSlot(load, 85, 0))
            ++load->phase;
        break;
    case 12:
        if (loadModelSlot(load, 86, 0))
            ++load->phase;
        break;
    case 13:
        if (loadModelSlot(load, 87, 0))
            ++load->phase;
        break;
    case 14:
        if (loadModelSlot(load, 88, 0))
            ++load->phase;
        break;
    case 15:
        if (loadModelSlot(load, 89, 0))
            ++load->phase;
        break;
    case 16:
        if (loadModelSlot(load, 90, 0))
            ++load->phase;
        break;
    case 17:
        ++load->phase;
        break;
    case 18:
        ++load->phase;
        break;
    case 19:
        ++load->phase;
        break;
    case 20:
        if (loadEnemyStageData(currentStage))
            ++load->phase;
        break;
    case 21:
        load->phase = 100;
        break;
    case 100:
        commonResourcesReady = 1;
        *load->ready = 1;
        ready = 1;
    }
    return ready;
}

int releaseCommonResources()
{
    int ready = 1;
    releaseEnemyStageData();
    textureCache.releaseGroup("always.con");
    textureCache.releaseGroup("always1_E.con");
    textureCache.releaseGroup("always2_E.con");
#define LOADING_ART(file) textureCache.releaseGroup(file)
    if (!(gameFlags & SplitScreen)) {
#include "loading_groups.inl"
    } else if (currentStage >= 20 && currentStage <= 25) {
#include "coop_groups.inl"
    }
#undef LOADING_ART
    releaseStageProps();
    return ready;
}
