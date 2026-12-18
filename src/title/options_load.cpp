#include "block_pool.h"
#include "fade.h"
#include "options.h"
#include "packet_api.h"
#include "settings.h"
#include "texture_cache.h"

OptionsTask *openOptions(int *result)
{
    OptionsTask *menu = (OptionsTask *)createTask(loadOptions, 30000, sizeof(OptionsTask), "Optio");
    menu->phase = 0;
    menu->result = result;
    return menu;
}

void loadOptions(void *data)
{
    OptionsTask *current = (OptionsTask *)data;
    OptionsBackground *back;
    int loaded;
    unsigned bytes;
    switch (current->phase) {
    case 0:
        playerPort[0] = playerPort[1] = UnassignedPort;
        gameFlags |= 0x1000000;
        finishFade(ToBlack);
        bytes = optionFiles[gameLanguage].size;
        resourcePool.allocate(&current->archive, bytes);
        current->ready = 0;
        current->ready = 1;
        ++current->phase;
        // Fall through.
    case 1:
        if (!current->ready)
            break;
        if (textureCache.loadGroup("option_E.con", 0x200000))
            loaded = 1;
        else
            break;
        beginResultTextures();
        resourcePool.release(&current->archive);
        if (loaded)
            ++current->phase;
        // Fall through.
    case 2:
        if (current->ready) {
            back = (OptionsBackground *)createTask(updateOptionsBackground, 29900, sizeof(OptionsBackground), "Scren");
            back->menu = current;
            back->result = current->result;
            back->phase = 0;
            packetCursor = resetPacketBlend(packetCursor);
            packetCursor = packetStatePair(packetCursor, 1, 1);
            packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
            packetCursor = packetState(packetCursor, 0);
            startFade(15, FromBlack);
            current->cursor = 0;
            current->column = -1;
            current->page = 0;
            current->phase = 0;
            gameFlags &= ~0x1800000;
            current->update = enterOptionPage;
        }
        break;
    }
}

typedef OptionsBackground Background;
#define UPDATE_BACKGROUND updateOptionsBackground
#define BACKGROUND_ART optionBackdrop
#include "menu_background.inl"
