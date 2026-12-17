    case WaitForMatchEnd:
        if (returningToLobby) {
#include "lobby_stop_voice.inl"
            beginLobbyUpdate(0);
            if (isSessionHost())
                current->phase = EndAsHost;
            else
                current->phase = EndAsGuest;
            current->timer = 0;
            current->cursor = 0;
        }
        break;
    case EndAsHost:
        onlineEnabled = 0;
        sessionHost = 0;
        hostingLobby = 0;
        current->previous = ResetSession;
        current->phase = RetireMatch;
        break;
    case EndAsGuest:
        XNetUnregisterKey(&joinedSession);
        publicSearch.release();
        gameSave.data.settings[0] = savedStealthKills;
        onlineEnabled = 0;
        hostingLobby = 0;
        current->phase = ResetSession;
        break;
    case ResetSession: {
        *current->result = 0;
        changeGameMode(TitleScreen);
        advertisingSession = 0;
        searchingLobby = 0;
        joiningInvite = 0;
        closeSessionSockets();
        openSessionSockets();
        unsigned flags = presenceFlags();
        if (signedIn)
            XOnlineNotificationSetState(onlinePort, flags, hostedMatch.id, 0, 0);
        returningToLobby = 0;
        current->phase = RestoreMusic;
        break;
    }
    case RestoreMusic:
        if (loadLoopingMusic(10)) {
            playMusic(10);
            if (current->leaving)
                current->phase = StartSignOut;
            else
                current->phase = ResetModes;
        }
        break;

    // Fade back to the title screen, handling music that already stopped.
    case LeaveLobby:
        current->phase = CheckExitMusic;
    case CheckExitMusic:
        sound = musicState();
        if (sound == MusicPlaying) {
            current->phase = FadeExitMusic;
        } else {
            if (sound == MusicStopped)
                current->phase = CloseStoppedMusic;
            break;
        }
        break;
    case FadeExitMusic:
        if (fadeMusic(550)) {
            startFade(30, ToBlack);
            current->phase = WaitExitFade;
        }
        break;
    case WaitExitFade:
        if (fadeComplete())
            current->phase = PollExitMusic;
        break;
    case PollExitMusic:
        sound = musicState();
        if (sound == MusicStopped) {
            current->phase = CloseExitMusic;
            break;
        }
        if (sound == MusicIdle)
            current->phase = PrepareRelease;
        break;
    case CloseExitMusic:
        if (closeMusic())
            current->phase = PrepareRelease;
        break;
    case CloseStoppedMusic:
        if (closeMusic()) {
            startFade(30, ToBlack);
            current->phase = WaitStoppedFade;
        }
        break;
    case WaitStoppedFade:
        if (fadeComplete())
            current->phase = PrepareRelease;
        break;
    case PrepareRelease:
        current->phase = ReleaseLobby;
        break;
    case ReleaseLobby:
        XNetCleanup();
        WSACleanup();
        XOnlineCleanup();
        textureCache.releaseGroup("live_E.con");
        gameFlags |= 0x1000000;
        if (!*current->result)
            *current->result = 100;
        destroyTask(current);
        break;

    // Notices can retry sign-in, request account management, or interrupt play.
    case ConnectionError:
        SET_NOTICE(0x8008, LostLinkPanel, -1, -1, -1);
        current->phase = ShowNotice;
    case ShowNotice:
        lobbySpinner = 0;
        leaderboardActive = 0;
        current->noticeResult = 0;
        openLobbyNotice(&current->noticeResult, current->notice);
        current->phase = WaitNotice;
        break;
    case WaitNotice:
        if (current->noticeResult == CancelLogin) {
            if (logonTask) {
                XOnlineTaskClose(logonTask);
                logonTask = 0;
            }
            current->phase = ResetSignIn;
            holdFade = 0;
        } else if (current->noticeResult == ResetLogin) {
            if (signedIn) {
                signedIn = 0;
                current->phase = InterruptForError;
            } else {
                if (logonTask) {
                    XOnlineTaskClose(logonTask);
                    logonTask = 0;
                }
                current->phase = ResetSignIn;
                holdFade = 0;
            }
        } else if (current->noticeResult == RetryLogin) {
            if (logonTask) {
                XOnlineTaskClose(logonTask);
                logonTask = 0;
            }
            current->timer = 0;
            current->phase = StartLogon;
            holdFade = 0;
        } else if (current->noticeResult == SkipMessage) {
            current->phase = SetUpFriends;
            holdFade = 0;
        } else if (current->noticeResult == AccountOptions) {
            if (logonTask) {
                XOnlineTaskClose(logonTask);
                logonTask = 0;
            }
            if (unsigned(current->accountCount) > 0)
                current->phase = AccountDashboard;
            else
                current->phase = NoAccounts;
            holdFade = 0;
        } else if (current->noticeResult == ReturnToLobby) {
            current->phase = InterruptForError;
        }
        break;
    case WaitDisconnect:
        if (current->noticeResult == DismissNotice)
            current->phase = InterruptForError;
        break;
    case InterruptForError:
#include "lobby_stop_voice.inl"
        sessionExit = 1;
        if (onlineSessionActive()) {
            sessionInterrupted = 1;
            current->phase = AwaitSessionExit;
        } else {
            sessionInterrupted = 0;
            if (isSessionHost())
                current->phase = RecoverHost;
            else
                current->phase = RecoverGuest;
        }
        break;
    case AwaitSessionExit:
        if (!sessionInterrupted) {
#include "lobby_stop_voice.inl"
            changeGameMode(TitleScreen);
            if (isSessionHost())
                current->phase = RecoverHost;
            else
                current->phase = RecoverGuest;
        }
        break;
    case RecoverHost:
        onlineEnabled = 0;
        sessionHost = 0;
        current->previous = RestoreAfterError;
        current->phase = RetireMatch;
        break;
    case RecoverGuest:
        XNetUnregisterKey(&joinedSession);
        gameSave.data.settings[0] = savedStealthKills;
        closeSessionSockets();
        openSessionSockets();
        onlineEnabled = 0;
        current->phase = RestoreAfterError;
        break;
    case RestoreAfterError: {
        changeGameMode(TitleScreen);
        returningToLobby = 0;
        sessionExit = 0;
        menuRepeatBlocked = 0;
        current->friendMenuOpen = 0;
        closeSessionSockets();
        openSessionSockets();
        gameFlags &= ~0x01800000;
        unsigned flags = presenceFlags();
        if (signedIn)
            XOnlineNotificationSetState(onlinePort, flags, hostedMatch.id, 0, 0);
        if (linkActive() && signedIn)
            current->previous = ResetModes;
        else
            current->previous = StartSignOut;
        current->phase = ResumeMusic;
        break;
    }
    case ResumeMusic:
        if (loadLoopingMusic(10)) {
            playMusic(10);
            hostingLobby = 0;
            current->phase = current->previous;
        }
        break;
