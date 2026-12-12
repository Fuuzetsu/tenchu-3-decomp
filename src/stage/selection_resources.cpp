#include "model_draw.h"
#include "save.h"
#include "settings.h"
#include "stage_resources.h"
#include "texture_cache.h"

// This path loads one slot per phase and skips slot 87 for Ayame.
#define LOAD_SLOT(number, slot)                       \
    case number:                                      \
        if (loadModelSlot(load, slot, 0))             \
            ++load->phase;                            \
        break

int loadStage18Resources(StageLoad *load)
{
    int done = 0;
    switch (load->phase) {
    case 0:
        ++load->phase;
        break;
    case 1:
        ++load->phase;
        load->modelPhase = 0;
        break;
    LOAD_SLOT(2, 32);
    LOAD_SLOT(3, 33);
    LOAD_SLOT(4, 34);
    LOAD_SLOT(5, 36);
    LOAD_SLOT(6, 47);
    LOAD_SLOT(7, playerModels[stageLayout]);
    case 8:
        if (playerModels[stageLayout] != 6) {
            if (loadModelSlot(load, 87, 0))
                ++load->phase;
        } else {
            ++load->phase;
        }
        break;
    LOAD_SLOT(9, 86);
    LOAD_SLOT(10, 85);
    LOAD_SLOT(11, 92);
    LOAD_SLOT(12, 88);
    LOAD_SLOT(13, 89);
    LOAD_SLOT(14, 90);
    case 15:
        ++load->phase;
        break;
    case 16:
    case 17:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseStage18Resources()
{
    int ready = 0;
    ready = releaseModelResource(32);
    ready *= releaseModelResource(33);
    ready *= releaseModelResource(34);
    ready *= releaseModelResource(36);
    ready *= releaseModelResource(47);
    ready *= releaseModelResource(2);
    ready *= releaseModelResource(6);
    ready *= releaseModelResource(9);
    ready *= releaseModelResource(86);
    ready *= releaseModelResource(85);
    ready *= releaseModelResource(88);
    ready *= releaseModelResource(89);
    ready *= releaseModelResource(90);
    ready *= releaseModelResource(87);
    ready *= releaseModelResource(92);
    ready *= releaseModelResource(100);
    return ready;
}

// The character selection screen passes flag 0x100 through the normal
// loader. Neither the mesh nor motion omission bits are set.
int loadCharacterSelectResources(StageLoad *load)
{
    int done = 0;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
    case 1:
        if (!load->loaded)
            break;
        if (textureCache.loadGroup("chr_sel_effect.con", 0x200000))
            ++load->phase;
        break;
    case 2:
        ++load->phase;
    case 3:
        if (!(progress.flags[1] & 1)) {
            if (loadModelAs(load, 1, 2, 0x100))
                ++load->phase;
        } else {
            if (loadModelAs(load, 2, 2, 0x100))
                ++load->phase;
        }
        break;
    case 4:
        if (loadModelSlot(load, 6, 0x100))
            ++load->phase;
        break;
    case 5:
        if (!gameLanguage) {
            if (loadModelAs(load, 8, 9, 0x100))
                ++load->phase;
        } else {
            if (loadModelSlot(load, 9, 0x100))
                ++load->phase;
        }
        break;
    case 6:
        ++load->phase;
        break;
    case 7:
    case 100:
        *load->ready = 1;
        done = 1;
    }
    return done;
}

int releaseCharacterSelectResources()
{
    int ready = 0;
    ready = releaseModelResource(2);
    ready *= releaseModelResource(6);
    ready *= releaseModelResource(9);
    ready *= releaseModelResource(94);
    textureCache.releaseGroup("chr_sel_effect.con");
    return ready;
}
