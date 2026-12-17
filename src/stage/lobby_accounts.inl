    case StartNetwork:
        current->noticeResult = 0;
        logonTask = 0;
        friendsTask = 0;
        friendEnumeration = 0;
        resumeLobby = 0;
        lobbyVoiceStarted = 0;
        gameFlags &= ~0x01800000;
        signedIn = 0;
        friendCount = 0;
        current->count = 0;
        for (i = 0; i < 3; ++i) {
            graphic = &current->background[i];
            buildSprite(graphic, &lobbyBackground[i]);
            prepareSprite(graphic, 2);
        }
        buildSprite(&current->leftPrompt, &lobbyPrompts[30]);
        buildSprite(&current->rightPrompt, &lobbyPrompts[29]);
        hr = startSessionNetwork();
        current->phase = StartLobbyMusic;
        break;
    case StartLobbyMusic:
        if (loadLoopingMusic(10)) {
            playMusic(10);
            ++current->phase;
        }
        break;
    case ResetSignIn:
        logonTask = 0;
        onlineTasksActive = 0;
        socketsOpen = 0;
        holdFade = 0;
        resumeLobby = 0;
        lobbyVoiceStarted = 0;
        gameFlags &= ~0x01800000;
        current->title = 0;
        openLobbyDialog(8, 0);
        current->count = 0;
        current->cursor = 0;
        current->top = 0;
        current->accountCount = 0;
        current->phase = CheckStorage;
        break;
    case CheckStorage:
        XGetDevices(&storageDeviceType);
        current->phase = ReadAccounts;
    case ReadAccounts:
        if (XGetDeviceEnumerationStatus() != 1) {
            hr = XOnlineGetUsers(current->accounts, &current->accountCount);
            if (hr == 0) {
                if (!current->accountCount) {
                    current->cursor = 0;
                    current->phase = NoAccounts;
                } else {
                    if (current->cursor >= current->accountCount)
                        current->cursor = current->accountCount - 1;
                    if (current->cursor >= current->top + 4) {
                        ++current->top;
                        if (current->top + 5 > current->accountCount)
                            current->top = current->accountCount - 5;
                    }
                    current->phase = PickAccount;
                }
            }
        }
        break;
    case NoAccounts: {
        unsigned added, removed;
        if (drawLobbyDialog(0)) {
            ADD_PANEL(10);
            ADD_PROMPT(0);
            ADD_PROMPT(9);
        }
        if (controls & ButtonB) {
            current->cursor = 0;
            current->accountCount = 0;
            current->phase = PickAccount;
        }
        if (controls & ButtonA)
            current->phase = AccountDashboard;
        if (XGetDeviceChanges(&storageDeviceType, &added, &removed)) {
            current->accountCount = 0;
            current->phase = ReadAccounts;
            break;
        }
        break;
    }
    case AccountDashboard:
        if (drawLobbyDialog(0)) {
            ADD_PANEL(32);
            ADD_PROMPT(0);
            ADD_PROMPT(9);
        }
        if (controls & ButtonB) {
            current->accountCount = 0;
            current->phase = ReadAccounts;
        }
        if (controls & ButtonA)
            launchDashboard(7);
        break;
    case PickAccount: {
        char nameText[256];
        unsigned added, removed;
        if (drawLobbyDialog(0)) {
            for (i = current->top, j = 0; i < current->accountCount && i < current->top + 5; ++i, ++j) {
                setTextMode(1);
                sprintf(nameText, "%s", current->accounts[i].name);
                if (current->cursor == i)
                    drawColoredPixelText(193, j * 18 + 57, nameText, 0, 0x80326480);
                else
                    drawColoredPixelText(193, j * 18 + 57, nameText, 0, 0x40326480);
            }
            ADD_PROMPT(31);
            if (current->top <= 0) {
                BUILD_LABEL(lobbyDialogLayouts[30]);
                graphic->rgba = 0x40808080;
            } else {
                BUILD_LABEL(lobbyDialogLayouts[30]);
                graphic->rgba = 0x80808080;
            }
            if (current->top + 5 >= current->accountCount) {
                BUILD_LABEL(lobbyDialogLayouts[31]);
                graphic->rgba = 0x40808080;
            } else {
                BUILD_LABEL(lobbyDialogLayouts[31]);
                graphic->rgba = 0x80808080;
            }
        }
        if (held & Up) {
            --current->cursor;
            if (current->cursor < 0)
                current->cursor = 0;
            if (current->cursor == current->top) {
                --current->top;
                if (current->top < 0)
                    current->top = 0;
            }
        } else if (held & Down) {
            ++current->cursor;
            if (current->cursor >= current->accountCount)
                current->cursor = current->accountCount - 1;
            if (current->cursor == current->top + 4) {
                ++current->top;
                if (current->top + 5 > current->accountCount)
                    current->top = current->accountCount - 5;
            }
        }
        if (controls & ButtonY) {
            current->phase = AccountDashboard;
            break;
        }
        if (controls & ButtonB) {
            *current->result = 1000;
            current->phase = LeaveLobby;
            break;
        }
        if ((controls & ButtonA) && current->accountCount) {
            localAccount = current->accounts[current->cursor];
            if (localAccount.options & 1) {
                current->phase = EnterPasscode;
                current->incorrect = 0;
                current->cursor = 0;
                current->passcode[0] = 0;
                current->passcode[1] = 0;
                current->passcode[2] = 0;
                current->passcode[3] = 0;
            } else {
                current->phase = ConfirmSignIn;
            }
            current->cursor = 0;
            current->top = 0;
            break;
        }
        if (XGetDeviceChanges(&storageDeviceType, &added, &removed)) {
            current->accountCount = 0;
            current->phase = ReadAccounts;
            break;
        }
        break;
    }
    case EnterPasscode: {
        unsigned char digit;
        unsigned added, removed;
        if (controls & ButtonB) {
            current->cursor = 0;
            current->accountCount = 0;
            current->phase = ReadAccounts;
        }
        if (controls & ButtonA) {
            if (!memcmp(current->passcode, localAccount.passcode, 4)) {
                current->phase = ConfirmSignIn;
                current->cursor = 0;
            } else {
                current->cursor = 0;
                current->passcode[0] = 0;
                current->passcode[1] = 0;
                current->passcode[2] = 0;
                current->passcode[3] = 0;
                current->incorrect = 1;
                playChannelEffect(39, 1, 0x3fff, 0x3fff);
            }
        }
        digit = 0;
        if (controls & ButtonX)
            digit = 5;
        else if (controls & ButtonY)
            digit = 6;
        else if (controls & LeftTrigger)
            digit = 9;
        else if (controls & RightTrigger)
            digit = 10;
        else if (controls & Up)
            digit = 1;
        else if (controls & Down)
            digit = 2;
        else if (controls & Right)
            digit = 4;
        else if (controls & Left)
            digit = 3;
        if (digit && current->cursor < 4) {
            current->passcode[current->cursor] = digit;
            ++current->cursor;
        }
        if (drawLobbyDialog(0)) {
            if (current->incorrect)
                ADD_PANEL(12);
            else
                ADD_PANEL(11);
            ADD_PROMPT(1);
            ADD_PROMPT(10);
            for (i = 0; i < 4; ++i) {
                if (i < current->cursor) {
                    BUILD_LABEL(lobbyDialogLayouts[26]);
                    graphic->corners[0].x += i * 42 << 4;
                    graphic->corners[1].x += i * 42 << 4;
                    prepareSprite(graphic, 2);
                } else {
                    BUILD_LABEL(lobbyDialogLayouts[27]);
                    graphic->corners[0].x += i * 42 << 4;
                    graphic->corners[1].x += i * 42 << 4;
                    prepareSprite(graphic, 2);
                }
            }
        }
        if (XGetDeviceChanges(&storageDeviceType, &added, &removed)) {
            current->accountCount = 0;
            current->phase = ReadAccounts;
            break;
        }
        break;
    }
    case ConfirmSignIn:
        if (drawLobbyDialog(0)) {
            ADD_PANEL(13);
            ADD_PROMPT(0);
            ADD_PROMPT(9);
        }
        if (controls & ButtonB) {
            current->cursor = 0;
            current->accountCount = 0;
            current->phase = ReadAccounts;
        }
        if (controls & ButtonA)
            current->phase = StartLogon;
        break;
    case StartLogon:
        if (logonTask) {
            XOnlineTaskClose(logonTask);
            logonTask = 0;
        }
        signedIn = 0;
        memset(current->users, 0, sizeof(current->users));
        current->users[onlinePort] = localAccount;
        lobbyServices[0] = 6;
        lobbyServices[1] = 8;
        lobbyServices[2] = 7;
        lobbyServices[3] = 2;
        hr = XOnlineLogon(current->users, lobbyServices, 4, 0, &logonTask);
        if (hr != 0) {
            if (logonTask) {
                XOnlineTaskClose(logonTask);
                logonTask = 0;
            }
            SET_NOTICE(hr, LostLinkPanel, -1, -1, -1);
            current->timer = 0;
            current->phase = ShowNotice;
            break;
        }
        current->pulse = 128;
        current->phase = PollLogon;
        break;
    case PollLogon:
        if (drawLobbyDialog(0)) {
            BUILD_LABEL(lobbyDialogLayouts[14]);
            PULSE_LABEL();
        }
        hr = XOnlineTaskContinue(logonTask);
        if (hr) {
            hr = XOnlineLogonTaskGetResults(logonTask);
            if (hr != 0x1510f0) {
                switch (hr) {
                default:
                    SET_NOTICE(hr, LostLinkPanel, -1, -1, -1);
                    current->phase = ShowNotice;
                    break;
                case (int)0x80151006:
                    SET_NOTICE(hr, 35, -1, -1, -1);
                    current->phase = ShowNotice;
                    break;
                case (int)0x80151005:
                    SET_NOTICE(hr, 47, -1, -1, -1);
                    current->phase = ShowNotice;
                    break;
                case (int)0x80151003:
                    SET_NOTICE(hr, 36, 5, 10, -1);
                    current->phase = ShowNotice;
                    break;
                case (int)0x80151002:
                    SET_NOTICE(hr, 34, 3, 10, -1);
                    current->phase = ShowNotice;
                    break;
                case (int)0x80151200:
                    SET_NOTICE(hr, 39, -1, -1, -1);
                    current->phase = ShowNotice;
                    break;
                }
                holdFade = 1;
                current->timer = 0;
            } else {
                SessionAccount *users = XOnlineGetLogonUsers();
                localAccount = users[onlinePort];
                hr = localAccount.logonResult;
                if (hr == 0) {
                    memset(lobbyServiceInfo, 0, sizeof(lobbyServiceInfo));
                    for (i = 0; i < 4; ++i)
                        hr = XOnlineGetServiceInfo(lobbyServices[i], &lobbyServiceInfo[i]);
                    signedIn = 1;
                    current->phase = SetUpFriends;
                }
                if (hr == 0x1512f0) {
                    SET_NOTICE(hr, 37, 6, 10, -1);
                    current->phase = ShowNotice;
                } else if (hr == (int)0x80151200) {
                    SET_NOTICE(hr, 39, -1, -1, -1);
                    current->phase = ShowNotice;
                }
            }
        }
        break;
    case SetUpFriends: {
        unsigned flags = Online;
        microphonePorts = XGetDevices(&microphoneType);
        headphonePorts = XGetDevices(&headphoneType);
        headsetReady = !(localAccount.user.flags & AccountVoiceBlocked) &&
                       (microphonePorts & (1 << onlinePort)) && (headphonePorts & (1 << onlinePort));
        if (headsetReady)
            flags |= VoiceAvailable;
        if (signedIn)
            XOnlineNotificationSetState(onlinePort, flags, NetworkSessionId(), 0, 0);
        showPresence = 1;
        if (headsetReady)
            voiceMode = VoiceOnHeadset;
        else if (localAccount.user.flags & AccountVoiceBlocked)
            voiceMode = VoiceOff;
        else
            voiceMode = VoiceOnSpeakers;
        voiceMaskIndex = 0;
        if (lastLobbyUser.id != localAccount.user.id ||
            (lastLobbyUser.flags & 3) != (localAccount.user.flags & 3)) {
            recentCount = 0;
            lastLobbyUser = localAccount.user;
        }
        openSessionSockets();
        if (!friendsTask)
            hr = XOnlineFriendsStartup(0, &friendsTask);
        startFriendEnumeration();
        onlineTasksActive = 1;
        if (onlineTasksActive) {
            onlineTasks.start();
            onlineTasks.startMuteList(onlinePort);
        }
        current->timer = 0;
        current->phase = WelcomePlayer;
        break;
    }
    case WelcomePlayer:
        if (drawLobbyDialog(0))
            ADD_PANEL(15);
        if (localAccount.user.flags & AccountVoiceBlocked)
            voiceDisabled = 1;
        ++current->timer;
        if (current->timer >= 60) {
            if (invitePending && acceptedInvite.recipient.id == localAccount.user.id &&
                (acceptedInvite.recipient.flags & 3) == (localAccount.user.flags & 3)) {
                current->phase = ConfirmStartupInvite;
                break;
            }
            current->phase = ReadLocalStats;
        }
        break;
    case ReadLocalStats:
        statRequests[0].user = localAccount.user;
        statRequests[0].board = 1;
        statRequests[0].count = 9;
        statRequests[0].fields = lobbyStats[LocalPlayerStats].data();
        if (readStatsTask) {
            XOnlineTaskClose(readStatsTask);
            readStatsTask = 0;
        }
        hr = XOnlineStatRead(1, statRequests, 0, &readStatsTask);
        gameFlags |= 0x1000000;
        current->phase = PollLocalStats;
        break;
    case PollLocalStats:
        if (readStatsTask) {
            hr = XOnlineTaskContinue(readStatsTask);
            if (hr) {
                if (hr < 0) {
                    lobbyStats[LocalPlayerStats].reset();
                    current->phase = ConnectionError;
                    break;
                }
                hr = XOnlineStatReadGetResult(readStatsTask, 1, statRequests, 0, 0);
                if (hr)
                    lobbyStats[LocalPlayerStats].reset();
                if (!lobbyStats[LocalPlayerStats].complete()) {
                    lobbyStats[LocalPlayerStats].reset();
                    beginLobbyUpdate(0);
                }
                if (readStatsTask) {
                    XOnlineTaskClose(readStatsTask);
                    readStatsTask = 0;
                }
                current->phase = ResetModes;
                gameFlags &= ~0x01800000;
            }
        }
        break;

    // Confirm sign-out, drain outstanding work and return to the account list.
    case ConfirmSignOut:
        if (drawLobbyDialog(0)) {
            ADD_PANEL(17);
            ADD_PROMPT(0);
            ADD_PROMPT(9);
        }
        if (controls & ButtonB) {
            current->phase = current->previous;
            break;
        }
        if (controls & ButtonA) {
            current->timer = 0;
            current->phase = StartSignOut;
        }
        break;
    case StartSignOut:
        if (updatingLobby) {
            gameFlags |= 0x1000000;
            break;
        }
        gameFlags &= ~0x01800000;
        changeGameMode(TitleScreen);
        sessionConnected = 0;
        onlineEnabled = 0;
        sessionHost = 0;
        returningToLobby = 0;
        sessionExit = 0;
        if (lobbyVoiceStarted) {
#include "lobby_stop_voice.inl"
        }
        if (onlineTasksActive) {
            onlineTasks.stopMuteLists();
            onlineTasks.stop();
        }
        onlineTasksActive = 0;
        lobbyVoiceStarted = 0;
        unusedLobbyState = 0;
        sessionStatus = 0;
        voiceDisabled = 0;
        speakerOutput = 0;
        closeSessionSockets();
        stopFriendEnumeration();
        current->phase = DrainFriends;
        break;
    case DrainFriends:
        if (friendsTask) {
            hr = XOnlineTaskContinue(friendsTask);
            if (hr == XOnlineTaskContinue(friendsTask)) {
                if (friendsTask) {
                    XOnlineTaskClose(friendsTask);
                    friendsTask = 0;
                }
                current->phase = FinishSignOut;
            }
        } else {
            current->phase = FinishSignOut;
        }
        break;
    case FinishSignOut:
        if (friendsTask) {
            XOnlineTaskClose(friendsTask);
            friendsTask = 0;
        }
        if (logonTask) {
            XOnlineTaskClose(logonTask);
            logonTask = 0;
        }
        signedIn = 0;
        current->leaving = 0;
        current->phase = ResetSignIn;
        break;
