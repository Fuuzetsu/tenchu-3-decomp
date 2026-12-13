// Shared cases in the two title controllers. The intro sets the phase
// numbers, and each controller draws its own menu after the switch.
// The Japanese menu checks the timeout before entering this switch.
// The stage 17 unlock shifts the session option from index four to five.
#define CHOOSE_SESSION_MENU() \
    gameFlags |= SplitScreen; \
    setNextMode(2); \
    menu->result = 5; \
    selectPrimaryController(); \
    menu->phase = 100; \
    playChannelEffect(39, 2, 0x3fff, 0x3fff)

    case MainList:
#ifndef JAPANESE_TITLE
        if (getTimer(UnpausedFrames) - menu->startTime >= menu->timeout) {
            menu->result = -2;
            menu->phase = 100;
            break;
        }
#endif
        if (sharedMenuButtons & Up) {
            menu->scrollY = 5;
            menu->previous = menu->cursor;
            --menu->cursor;
            if (menu->cursor < 0)
                menu->cursor = LAST_ITEM;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        if (sharedMenuButtons & Down) {
            menu->scrollY = -5;
            menu->previous = menu->cursor;
            ++menu->cursor;
            if (menu->cursor > LAST_ITEM)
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
#ifndef JAPANESE_TITLE
                menu->result = 1;
#endif
                menu->phase = PlayerChoice;
                break;
            case 2:
                menu->music = 28;
                beginSpaceWarning();
                menu->phase = LeaveForSubmenu;
                break;
            case 3:
                menu->music = 26;
                menu->phase = LeaveForSubmenu;
                break;
#ifndef JAPANESE_TITLE
            case 5:
                CHOOSE_SESSION_MENU();
                break;
#endif
            case 4:
                if (LAST_ITEM == 4) {
                    CHOOSE_SESSION_MENU();
                } else {
                    currentStage = 17;
                    setNextMode(1);
                    menu->result = 2;
                    selectPrimaryController();
                    menu->phase = 100;
                }
#ifdef JAPANESE_TITLE
                break;
            case 5:
                CHOOSE_SESSION_MENU();
                break;
#endif
            }
        }
        break;
    case MainList + 1:
        menu->progress += 11;
        menu->scrollY += menu->scrollY > 0 ? 5 : -5;
        if (menu->progress >= 64) {
            if (menu->scrollY > 0) {
                menu->scrollY = 5;
                --menu->previous;
                if (menu->previous < 0)
                    menu->previous = LAST_ITEM;
            } else {
                menu->scrollY = -5;
                ++menu->previous;
                if (menu->previous > LAST_ITEM)
                    menu->previous = 0;
            }
            if (menu->previous == menu->cursor) {
                menu->scrollY = 0;
                menu->phase = MainList;
            }
            menu->progress = 0;
        }
        break;

    case PlayerChoice:
        menu->cursor = 0;
        menu->display = ListDisplay + 1;
        ++menu->phase;
        // Fall through.
    case PlayerChoice + 1:
#ifndef JAPANESE_TITLE
        if (getTimer(UnpausedFrames) - menu->startTime >= menu->timeout) {
            menu->result = -2;
            menu->phase = 100;
            break;
        }
#endif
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
#ifdef JAPANESE_TITLE
            menu->result = 1;
#endif
            selectPrimaryController();
            menu->phase = 100;
            playChannelEffect(39, 2, 0x3fff, 0x3fff);
            break;
        }
        if ((sharedPressed & cancelButton) || !hasTwoControllers()) {
            menu->cursor = hasTwoControllers() ? 1 : 0;
            menu->display = ListDisplay;
            menu->phase = MainList;
            if (!hasTwoControllers()) {
                menu->scrollY = 5;
                menu->previous = 1;
                ++menu->phase;
            }
        }
        break;

    // Leave the title music for options or the tutorial menu.
    case LeaveForSubmenu:
        if (activeSaveTask)
            break;
        changeGameMode(15);
        music = musicState();
        if (music == MusicPlaying) {
            ++menu->phase;
        } else {
            if (music == MusicStopped)
                menu->phase = CloseForSubmenu;
            break;
        }
        // Fall through.
    case LeaveForSubmenu + 1:
        if (fadeMusic(1100)) {
            startFade(30, ToBlack);
            ++menu->phase;
        }
        break;
    case LeaveForSubmenu + 2:
        if (fadeComplete())
            ++menu->phase;
        break;
    case LeaveForSubmenu + 3:
        gameFlags |= 0x1000000;
        music = musicState();
        if (music == MusicStopped) {
            ++menu->phase;
            return;
        }
        if (music == MusicIdle)
            menu->phase = LaunchSubmenu;
        return;
    case LeaveForSubmenu + 4:
        if (closeMusic())
            menu->phase = LaunchSubmenu;
        return;
    case CloseForSubmenu:
        if (closeMusic()) {
            startFade(30, ToBlack);
            ++menu->phase;
        }
        break;
    case CloseForSubmenu + 1:
        if (fadeComplete())
            menu->phase = LaunchSubmenu;
        break;
    case LaunchSubmenu:
        gameFlags |= 0x1000000;
        if (!loadLoopingMusic(menu->music))
            return;
        menu->submenu = 0;
#ifdef JAPANESE_TITLE
        menu->hidden = 1;
#endif
        if (menu->music == 28)
            openOptions(&menu->submenu);
        else
            openTutorialMenu(&menu->submenu);
        ++menu->phase;
        // Fall through.
    case LaunchSubmenu + 1:
        if (!playMusic(menu->music))
            return;
        ++menu->phase;
        // Fall through.
    case LaunchSubmenu + 2:
        if (menu->submenu)
            ++menu->phase;
        return;
    case LaunchSubmenu + 3:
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
    case LaunchSubmenu + 4:
        if (!loadMusic(2))
            return;
        beginResultTextures();
#ifdef JAPANESE_TITLE
        for (k = 0; k <= 3; ++k)
            uploadResultPage(menu->pages[k], 0);
        uploadResultPage(menu->pages[5], 0);
#else
        for (drawItem = 0; drawItem < 3; ++drawItem)
            uploadResultPage(menu->pages[drawItem], 0);
#endif
        finishFade(ToBlack);
        ++menu->phase;
        // Fall through.
    case LaunchSubmenu + 5:
        if (playMusic(2)) {
            startFade(30, FromBlack);
            menu->startTime = getTimer(UnpausedFrames);
            changeGameMode(TitleScreen);
#ifdef JAPANESE_TITLE
            menu->hidden = 0;
#endif
            menu->phase = MainList;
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
#ifndef JAPANESE_TITLE
        textureCache.releaseGroup("title_E.con");
#endif
        *menu->choice = menu->result;
        destroyTask(menu);
        return;

#undef CHOOSE_SESSION_MENU
