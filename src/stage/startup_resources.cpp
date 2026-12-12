#include "model_draw.h"
#include "screen.h"
#include "stage_resources.h"
#include "texture_cache.h"

int loadStartupResources(StageLoad *load)
{
    int ready = 0;
    switch (load->phase) {
    case 0:
        if (textureCache.loadGroup("always_font_E.con", 0x200000)) {
            gameFlags |= 0x1000000;
            ++load->phase;
        }
        break;
    case 1:
        if (textureCache.loadGroup("items.con", 0x200000))
            ++load->phase;
        break;
    case 2:
        if (loadModelSlot(load, 93, LoadLegacy))
            ++load->phase;
        break;
    case 3:
        if (loadModelSlot(load, 94, LoadLegacy))
            ++load->phase;
        break;
    case 4:
        if (textureCache.loadGroup("system.con", 0x200000))
            ++load->phase;
        break;
    case 5:
        if (textureCache.loadGroup("ESRB.con", 0x200000))
            ++load->phase;
        break;
    case 6:
        gameFlags &= ~0x1800000;
        *load->ready = 1;
        ready = 1;
    }
    return ready;
}

int releaseStartupResources()
{
    return 1;
}

int loadNpc14Resources(StageLoad *load)
{
    if (!loadModelSlot(load, 80, OmitMotion))
        return 0;
    *load->ready = 1;
    return 1;
}

int releaseNpc14Resources()
{
    int ready = 1;
    ready = releaseModelResource(80);
    return ready;
}
