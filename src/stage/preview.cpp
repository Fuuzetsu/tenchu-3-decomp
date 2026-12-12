#include "settings.h"
#include "stage_resources.h"
#include "texture_cache.h"

// The variant is selected by mission number in the character's campaign.
// Both Tenrai entries have their own branches.
int loadMissionPreviewResources(StageLoad *load)
{
    unsigned short character = stageLayout;
    unsigned short lang = textLanguage == 6 ? English : textLanguage;
    int ready = 0;
    switch (load->phase) {
    case 0:
        load->loaded = 1;
        ++load->phase;
    case 1:
        ++load->phase;
    case 2:
        // The language value is calculated but all group names end in _E.
#define PREVIEW_LAYOUT character
#define PREVIEW(file) if (textureCache.loadGroup(file, 0x200000)) ++load->phase
#include "preview_groups.inl"
#undef PREVIEW
#undef PREVIEW_LAYOUT
        break;
    case 3:
        load->phase = 100;
        break;
    case 100:
        *load->ready = 1;
        ready = 1;
    }
    return ready;
}

int releaseMissionPreviewResources()
{
    int ready = 1;
#define PREVIEW_LAYOUT stageLayout
#define PREVIEW(file) textureCache.releaseGroup(file)
#include "preview_groups.inl"
#undef PREVIEW
#undef PREVIEW_LAYOUT
    return ready;
}
