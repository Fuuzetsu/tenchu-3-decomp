#include "audio.h"
#include "character.h"
#include "fade.h"
#include "save.h"
#include "save_task.h"
#include "title.h"

enum TitleLayerMask {
    Flash = 1, FirstGlyph = 2, SecondGlyph = 4, ThirdGlyph = 8, Lettering = 16, StartPrompt = 32
};

void runJapaneseTitle(void *data)
{
    enum {
        MainList = 30, PlayerChoice = 40, LeaveForSubmenu = 50,
        CloseForSubmenu = 60, LaunchSubmenu = 70, ListDisplay = 3
    };
    TitleTask *menu = (TitleTask *)data;
    unsigned char before = menu->layers;
    int k, music;
    TitleLayer *entry;

    ++menu->frames;
    if (menu->display < 3 && titleReturn) {
        sharedPressed |= Start;
        changeGameMode(15);
    }
    if (sharedButtons | sharedStickButtons)
        menu->startTime = getTimer(UnpausedFrames);
    if (!menu->result && getGameMode() == TitleScreen &&
        getTimer(UnpausedFrames) - menu->startTime >= menu->timeout) {
        menu->result = -2;
        menu->phase = 100;
    }
    if (menu->display < 3 && (sharedPressed & Start)) {
        if (!titleReturn) {
            finishFade(FromBlack);
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
        }
        menu->layers |= FirstGlyph | SecondGlyph | ThirdGlyph | Lettering;
        menu->opacity = 0;
        menu->display = 3;
        menu->glyphIndex = 3;
        menu->phase = 20;
        menu->progress = 0;
        menu->previous = 0;
        menu->scrollY = 0;
    }
    menu->lastItem = progress.missions[Rikimaru][12].rank[0] >= 0 ? 5 : 4;
    switch (menu->phase) {
    case 0:
        playerPort[0] = playerPort[1] = UnassignedPort;
        menu->frames = 0;
        menu->layers = 0;
        menu->display = 0;
        startFade(10, FromBlack);
        menu->alternate = drawJapaneseTitle;
        ++menu->phase;
        break;
    case 1:
        if (fadeComplete())
            ++menu->phase;
        break;
    case 2:
        if (menu->frames >= 130) {
            menu->layers |= Flash;
            ++menu->phase;
        }
        break;
    case 3:
        if (menu->frames >= 190) {
            menu->layers |= FirstGlyph;
            ++menu->phase;
        }
        break;
    case 4:
        if (menu->frames >= 196) {
            menu->layers |= SecondGlyph;
            ++menu->phase;
        }
        break;
    case 5:
        if (menu->frames >= 230) {
            menu->display = 1;
            ++menu->phase;
        }
        break;
    case 6:
        if (menu->frames >= 234) {
            menu->layers |= ThirdGlyph | Lettering;
            ++menu->phase;
        }
        break;
    case 7:
        if (menu->frames >= 240) {
            menu->display = 2;
            menu->opacity = 0;
            ++menu->phase;
        }
        break;
    case 8:
        menu->opacity += .2f;
        if (menu->opacity > 1) {
            menu->opacity = 1;
            ++menu->phase;
        }
        break;
    case 9:
        if (menu->frames >= 300) {
            menu->layers |= StartPrompt;
            ++menu->phase;
        }
        break;

    // The nine smaller characters appear at four-frame intervals.
    case 20:
        entry = (TitleLayer *)createTask(updateTitleGlyph, 29960, sizeof(TitleLayer), "TKuji");
        entry->menu = menu;
        entry->choice = menu->choice;
        entry->index = menu->glyphIndex;
        entry->display = 3;
        entry->phase = 0;
        menu->frames = 1;
        ++menu->phase;
        // Fall through.
    case 21:
        if (menu->frames >= 4) {
            menu->frames = 1;
            ++menu->glyphIndex;
            menu->phase = menu->glyphIndex > 11 ? 22 : 20;
        }
        break;
    case 22:
        menu->opacity += .05f;
        if (menu->opacity > 1) {
            menu->opacity = 1;
            ++menu->phase;
            if (titleReturn) {
                titleReturn = 0;
                menu->cursor = 3;
                menu->previous = 3;
                menu->music = 26;
                menu->phase = LaunchSubmenu;
            }
            beginLoadWarning();
        }
        break;
    case 23:
        if (!activeSaveTask)
            menu->phase = MainList;
        else
            ++menu->startTime;
        break;

#define JAPANESE_TITLE
#define LAST_ITEM menu->lastItem
#include "menu_flow.inl"
#undef LAST_ITEM
#undef JAPANESE_TITLE
    }

    // Only the bits raised this tick start new layers.
    for (k = 0; k < 6; ++k) {
        if (!(before & (1 << k)) && (menu->layers & (1 << k))) {
            switch (k) {
            case 0:
                entry = (TitleLayer *)createTask(updateTitleFlash, 29960, sizeof(TitleLayer), "TFlsh");
                entry->menu = menu;
                entry->choice = menu->choice;
                entry->phase = 0;
                break;
            case 1:
            case 2:
            case 3:
                entry = (TitleLayer *)createTask(updateTitleGlyph, (short)(29980 - k), sizeof(TitleLayer), "TMoji");
                entry->menu = menu;
                entry->choice = menu->choice;
                entry->index = (short)(k - 1);
                entry->display = 0;
                entry->phase = 0;
                break;
            case 4:
                entry = (TitleLayer *)createTask(updateTitleLettering, 29970, sizeof(TitleLayer), "TEiji");
                entry->menu = menu;
                entry->choice = menu->choice;
                entry->display = 0;
                entry->phase = 0;
                entry = (TitleLayer *)createTask(updateTitleShadow, 29970, sizeof(TitleLayer), "TEiji");
                entry->menu = menu;
                entry->choice = menu->choice;
                entry->display = 0;
                entry->phase = 0;
                break;
            case 5:
                entry = (TitleLayer *)createTask(updateStartPrompt, 29990, sizeof(TitleLayer), "TStat");
                entry->menu = menu;
                entry->choice = menu->choice;
                entry->display = 0;
                entry->phase = 0;
                break;
            }
        }
    }
    drawJapaneseTitle(data);
}
