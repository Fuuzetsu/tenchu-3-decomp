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
                menu->phase = 70;
            }
            beginLoadWarning();
        }
        break;
    case 23:
        if (!activeSaveTask)
            menu->phase = 30;
        else
            ++menu->startTime;
        break;

    case 30:
        if (sharedMenuButtons & Up) {
            menu->scrollY = 5;
            menu->previous = menu->cursor;
            --menu->cursor;
            if (menu->cursor < 0)
                menu->cursor = menu->lastItem;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        if (sharedMenuButtons & Down) {
            menu->scrollY = -5;
            menu->previous = menu->cursor;
            ++menu->cursor;
            if (menu->cursor > menu->lastItem)
                menu->cursor = 0;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        if (menu->cursor == 1 && !hasTwoControllers()) {
            if (sharedMenuButtons & Down)
                ++menu->cursor;
            else if (sharedMenuButtons & Up)
                --menu->cursor;
            else {
                menu->scrollY = 5;
                menu->previous = menu->cursor;
                --menu->cursor;
                ++menu->phase;
            }
        }
        if ((sharedMenuButtons & Down) || (sharedMenuButtons & Up)) {
            ++menu->phase;
            break;
        }
        if (sharedPressed & confirmButton) {
            playChannelEffect(39, 2, 0x3fff, 0x3fff);
            switch (menu->cursor) {
            case 0:
                currentStage = 0;
                setNextMode(1);
                menu->result = 1;
                selectPrimaryController();
                beginSpaceWarning();
                menu->phase = 100;
                break;
            case 1:
                menu->phase = 40;
                break;
            case 2:
                menu->music = 28;
                beginSpaceWarning();
                menu->phase = 50;
                break;
            case 3:
                menu->music = 26;
                menu->phase = 50;
                break;
            case 4:
                if (menu->lastItem == 4) {
                    gameFlags |= SplitScreen;
                    setNextMode(2);
                    menu->result = 5;
                    selectPrimaryController();
                    menu->phase = 100;
                    playChannelEffect(39, 2, 0x3fff, 0x3fff);
                } else {
                    currentStage = 17;
                    setNextMode(1);
                    menu->result = 2;
                    selectPrimaryController();
                    menu->phase = 100;
                }
                break;
            case 5:
                gameFlags |= SplitScreen;
                setNextMode(2);
                menu->result = 5;
                selectPrimaryController();
                menu->phase = 100;
                playChannelEffect(39, 2, 0x3fff, 0x3fff);
                break;
            }
        }
        break;
    case 31:
        menu->progress += 11;
        menu->scrollY += menu->scrollY > 0 ? 5 : -5;
        if (menu->progress >= 64) {
            if (menu->scrollY > 0) {
                menu->scrollY = 5;
                --menu->previous;
                if (menu->previous < 0)
                    menu->previous = menu->lastItem;
            } else {
                menu->scrollY = -5;
                ++menu->previous;
                if (menu->previous > menu->lastItem)
                    menu->previous = 0;
            }
            if (menu->previous == menu->cursor) {
                menu->scrollY = 0;
                menu->phase = 30;
            }
            menu->progress = 0;
        }
        break;

    case 40:
        menu->cursor = 0;
        menu->display = 4;
        ++menu->phase;
        // Fall through.
    case 41:
        if (sharedMenuButtons & Up) {
            --menu->cursor;
            if (menu->cursor < 0)
                menu->cursor = 1;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        if (sharedMenuButtons & Down) {
            ++menu->cursor;
            if (menu->cursor > 1)
                menu->cursor = 0;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        if (sharedPressed & confirmButton) {
            gameFlags |= SplitScreen;
            setNextMode(menu->cursor ? 3 : 2);
            menu->result = 1;
            selectPrimaryController();
            menu->phase = 100;
            playChannelEffect(39, 2, 0x3fff, 0x3fff);
            break;
        }
        if ((sharedPressed & cancelButton) || !hasTwoControllers()) {
            menu->cursor = hasTwoControllers() ? 1 : 0;
            menu->display = 3;
            menu->phase = 30;
            if (!hasTwoControllers()) {
                menu->scrollY = 5;
                menu->previous = 1;
                ++menu->phase;
            }
        }
        break;

    // Leave the title music for options or the tutorial menu.
    case 50:
        if (activeSaveTask)
            break;
        changeGameMode(15);
        music = musicState();
        if (music == MusicPlaying) {
            ++menu->phase;
        } else {
            if (music == MusicStopped)
                menu->phase = 60;
            break;
        }
        // Fall through.
    case 51:
        if (fadeMusic(1100)) {
            startFade(30, ToBlack);
            ++menu->phase;
        }
        break;
    case 52:
        if (fadeComplete())
            ++menu->phase;
        break;
    case 53:
        gameFlags |= 0x1000000;
        music = musicState();
        if (music == MusicStopped) {
            ++menu->phase;
            return;
        }
        if (music == MusicIdle)
            menu->phase = 70;
        return;
    case 54:
        if (closeMusic())
            menu->phase = 70;
        return;
    case 60:
        if (closeMusic()) {
            startFade(30, ToBlack);
            ++menu->phase;
        }
        break;
    case 61:
        if (fadeComplete())
            menu->phase = 70;
        break;
    case 70:
        gameFlags |= 0x1000000;
        if (!loadLoopingMusic(menu->music))
            return;
        menu->submenu = 0;
        menu->hidden = 1;
        if (menu->music == 28)
            openOptions(&menu->submenu);
        else
            openTutorialMenu(&menu->submenu);
        ++menu->phase;
        // Fall through.
    case 71:
        if (!playMusic(menu->music))
            return;
        ++menu->phase;
        // Fall through.
    case 72:
        if (menu->submenu)
            ++menu->phase;
        return;
    case 73:
        if (musicState() != MusicIdle)
            return;
        if (menu->submenu == 2) {
            currentStage = 28;
            setNextMode(1);
            menu->result = 4;
            selectPrimaryController();
            *menu->choice = menu->result;
            destroyTask(menu);
            return;
        }
        ++menu->phase;
        // Fall through.
    case 74:
        if (!loadMusic(2))
            return;
        beginResultTextures();
        for (k = 0; k <= 3; ++k)
            uploadResultPage(menu->pages[k], 0);
        uploadResultPage(menu->pages[5], 0);
        finishFade(ToBlack);
        ++menu->phase;
        // Fall through.
    case 75:
        if (playMusic(2)) {
            startFade(30, FromBlack);
            menu->startTime = getTimer(UnpausedFrames);
            changeGameMode(TitleScreen);
            menu->hidden = 0;
            menu->phase = 30;
        }
        break;

    // Finish selection or return to the attract sequence.
    case 100:
        if (activeSaveTask)
            break;
        music = musicState();
        if (music == MusicPlaying) {
            ++menu->phase;
        } else {
            if (music == MusicStopped)
                menu->phase = 110;
            break;
        }
        // Fall through.
    case 101:
        if (fadeMusic(550)) {
            startFade(menu->result == -2 ? 30 : 90, ToBlack);
            ++menu->phase;
        }
        break;
    case 102:
        if (fadeComplete())
            ++menu->phase;
        break;
    case 103:
        gameFlags |= 0x1000000;
        music = musicState();
        if (music == MusicStopped) {
            ++menu->phase;
            break;
        }
        if (music == MusicIdle)
            menu->phase = 120;
        break;
    case 104:
        if (closeMusic())
            menu->phase = 120;
        break;
    case 110:
        if (closeMusic()) {
            startFade(menu->result == -2 ? 30 : 90, ToBlack);
            ++menu->phase;
        }
        break;
    case 111:
        if (fadeComplete())
            menu->phase = 120;
        break;
    case 120:
        gameFlags |= 0x1000000;
        *menu->choice = menu->result;
        destroyTask(menu);
        return;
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
