#include "block_pool.h"
#include "fade.h"
#include "packet_api.h"
#include "settings.h"
#include "texture_cache.h"
#include "tutorial.h"

TutorialMenu *openTutorialMenu(int *result)
{
    TutorialMenu *menu = (TutorialMenu *)createTask(loadTutorial, 30000, sizeof(TutorialMenu), "Tutor");
    menu->phase = 0;
    menu->result = result;
    return menu;
}

void loadTutorial(void *data)
{
    TutorialMenu *current = (TutorialMenu *)data;
    int i;
    TutorialBackground *back;
    unsigned bytes;
    switch (current->phase) {
    case 0:
        playerPort[0] = playerPort[1] = UnassignedPort;
        gameFlags |= 0x1000000;
        finishFade(ToBlack);
        bytes = tutorialFiles[gameLanguage].size;
        resourcePool.allocate(&current->archive, bytes);
        current->ready = 0;
        current->ready = 1;
        for (i = 0; i < 9; ++i)
            buildSprite(&current->art.categories[i], &tutorialCategories[i]);
        ++current->phase;
        // Fall through.
    case 1:
        if (!current->ready)
            break;
        if (textureCache.loadGroup("tutorial_E.con", 0x200000)) {
            beginResultTextures();
            current->unknown34 = 0;
            ++current->phase;
        }
        break;
    case 2:
        resourcePool.release(&current->archive);
        current->archive = 0;
        uploadResultPage(current->art.pages[31], 0);
        back = (TutorialBackground *)createTask(updateTutorialBackground, 29900, sizeof(TutorialBackground), "Scren");
        back->menu = current;
        back->result = current->result;
        back->phase = 0;
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = packetStatePair(packetCursor, 1, 1);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        packetCursor = packetState(packetCursor, 0);
        startFade(15, FromBlack);
        current->unknown20 = 0;
        current->focus = 0;
        current->category = 0;
        current->lesson = 0;
        current->unknown3e = 0;
        current->phase = 0;
        gameFlags &= ~0x1800000;
        current->update = runTutorial;
        break;
    }
}

typedef TutorialBackground Background;
#define UPDATE_BACKGROUND updateTutorialBackground
#define BACKGROUND_ART tutorialBackdrop
#include "menu_background.inl"
