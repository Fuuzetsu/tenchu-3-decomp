    // Leave an existing session before following a friend.
    case FollowFriend:
        current->title = 1;
        current->action = QuickMatch;
        leaderboardActive = 0;
        if (onlineSessionActive() || advertisingSession) {
            current->phase = ConfirmSessionChange;
        } else {
            closeSessionSockets();
            openSessionSockets();
            current->phase = CheckInvitedTitle;
        }
        break;
    case ConfirmSessionChange:
        SET_NOTICE(0x8001, 51, 0, 9, -1);
        current->noticeResult = 0;
        openLobbyNotice(&current->noticeResult, current->notice);
        current->phase = WaitSessionChange;
        break;
    case WaitSessionChange:
        if (current->noticeResult == DismissNotice) {
            holdFade = 0;
            current->phase = current->previous;
        } else if (current->noticeResult == ConfirmNotice) {
            holdFade = 0;
            current->timer = 0;
            current->phase = InterruptSession;
        }
        break;
    case InterruptSession:
#include "lobby_stop_voice.inl"
        sessionExit = 1;
        if (onlineSessionActive())
            sessionInterrupted = 1;
        else
            sessionInterrupted = 0;
        current->phase = WaitInterruption;
        break;
    case WaitInterruption:
        if (!sessionInterrupted) {
            changeGameMode(TitleScreen);
            current->timer = 0;
            if (isSessionHost())
                current->phase = CloseHostForInvite;
            else
                current->phase = CloseGuestForInvite;
        }
        break;
    case CloseHostForInvite:
        if (!current->timer) {
            onlineEnabled = 0;
            sessionHost = 0;
            if (linkActive()) {
                hr = hostedMatch.cancel();
                if (hr < 0) {
                    // Leave the timer at zero to retry next frame.
                } else {
                    ++current->timer;
                }
            } else {
                hostedMatch.clear();
                current->timer = 0;
                current->phase = RestoreAfterInvite;
            }
        } else {
            hr = hostedMatch.poll();
            if (hr) {
                if (hr < 0) {
                    current->phase = ConnectionError;
                    break;
                }
                hostedMatch.clear();
                advertisingSession = 0;
                closeSessionSockets();
                openSessionSockets();
                if (outgoingInvite) {
                    cancelInvite(findInviteSender(selectedFriend));
                    outgoingInvite = 0;
                }
                unsigned flags = presenceFlags();
                if (signedIn)
                    XOnlineNotificationSetState(onlinePort, flags, NetworkSessionId(), 0, 0);
                current->phase = RestoreAfterInvite;
            }
        }
        break;
    case CloseGuestForInvite:
        XNetUnregisterKey(&joinedSession);
        closeSessionSockets();
        openSessionSockets();
        gameSave.data.settings[0] = savedStealthKills;
        onlineEnabled = 0;
        current->phase = RestoreAfterInvite;
        break;
    case RestoreAfterInvite: {
        changeGameMode(TitleScreen);
        returningToLobby = 0;
        sessionExit = 0;
        menuRepeatBlocked = 0;
        current->friendMenuOpen = 0;
        gameFlags &= ~0x01800000;
        unsigned flags = presenceFlags();
        if (signedIn)
            XOnlineNotificationSetState(onlinePort, flags, hostedMatch.id, 0, 0);
        current->phase = RestartInviteMusic;
        break;
    }
    case RestartInviteMusic:
        if (loadLoopingMusic(10)) {
            playMusic(10);
            current->phase = CheckInvitedTitle;
            current->phase = CheckInvitedTitle;  // Both writes occur in the original.
        }
        break;
    case CheckInvitedTitle:
        if (compatibleTitle(friends[findInviteSender(selectedFriend)].invitedTitle)) {
            if (byInvitation) {
                // This branch answers a friend request even though we came from an invitation.
                acceptFriend(findInviteSender(selectedFriend));
                joiningInvite = 1;
            } else {
                joinFriendGame(onlinePort, &friends[findInviteSender(selectedFriend)]);
            }
            current->phase = SearchInvitation;
        } else {
            if (byInvitation) {
                current->phase = ConfirmOtherTitle;
            } else {
                joinFriendGame(onlinePort, &friends[findInviteSender(selectedFriend)]);
                current->phase = OtherTitleNotice;
            }
        }
        break;
    case OtherTitleNotice:
        SET_NOTICE(0x8002, 58, -1, 10, -1);
        current->noticeResult = 0;
        openLobbyNotice(&current->noticeResult, current->notice);
        current->phase = WaitOtherTitle;
        break;
    case WaitOtherTitle:
        if (current->noticeResult == DismissNotice) {
            if (byInvitation)
                declineGameInvite(findInviteSender(selectedFriend));
            hostingLobby = 0;
            holdFade = 0;
            current->phase = ResetModes;
        }
        break;
    case SearchInvitation:
        hr = inviteSearch.start(acceptedInvite.sender.session);
        current->pulse = 128;
        searchingLobby = 1;
        current->phase = PollInvitation;
        break;
    case PollInvitation:
        if (drawLobbyDialog(0)) {
            BUILD_LABEL(lobbyDialogLayouts[38]);
            PULSE_LABEL();
        }
        hr = inviteSearch.poll();
        if (hr) {
            if (hr < 0) {
                current->phase = ConnectionError;
                break;
            }
            unsigned matches = inviteSearch.size();
            if (matches > 0) {
                hr = inviteSearch.measure();
                current->phase = MeasureInvitation;
                entryPhase = current->phase;
            } else {
                current->timer = 0;
                current->phase = InviteExpired;
            }
        }
        break;
    case MeasureInvitation:
        if (drawLobbyDialog(0)) {
            BUILD_LABEL(lobbyDialogLayouts[38]);
            PULSE_LABEL();
        }
        inviteSearch.poll();
        if (!inviteSearch.measuring())
            current->phase = JoinInvitation;
        break;
    case JoinInvitation: {
        invitedLobby = *inviteSearch.at(0);
#define JOIN_TARGET invitedLobby
#include "lobby_connect.inl"
#undef JOIN_TARGET
        break;
    }
    case ConfirmOtherTitle:
        SET_NOTICE(0x8004, 59, 1, 10, -1);
        current->noticeResult = 0;
        openLobbyNotice(&current->noticeResult, current->notice);
        current->phase = WaitTitleConfirmation;
        break;
    case WaitTitleConfirmation:
        if (current->noticeResult == DismissNotice) {
            hostingLobby = 0;
            holdFade = 0;
            current->phase = ResetModes;
        } else if (current->noticeResult == ConfirmNotice) {
            acceptGameInvite(findInviteSender(selectedFriend));
            current->phase = OtherTitleNotice;
        }
        break;
    case ConfirmStartupInvite:
        if (acceptedInviteFlags()) {
            byInvitation = 1;
            current->notice.layout = 61;
        } else {
            byInvitation = 0;
            current->notice.layout = 62;
        }
        hostingLobby = 1;
        selectedFriend = acceptedInvite.sender.user;
        current->notice.code = 0x8005;
        current->notice.firstPrompt = 0;
        current->notice.secondPrompt = 9;
        current->notice.thirdPrompt = -1;
        current->noticeResult = 0;
        openLobbyNotice(&current->noticeResult, current->notice);
        current->phase = WaitStartupInvite;
        break;
    case WaitStartupInvite:
        if (current->noticeResult == DismissNotice) {
            invitePending = 0;
            hostingLobby = 0;
            joiningFriend = 0;
            byInvitation = 0;
            holdFade = 0;
            current->phase = ReadLocalStats;
        } else if (current->noticeResult == ConfirmNotice) {
            invitePending = 0;
            holdFade = 0;
            current->phase = SearchInvitation;
        }
        break;
    case InviteExpired:
        SET_NOTICE(0x8006, GuestDisconnectPanel, -1, -1, -1);
        current->noticeResult = 0;
        openLobbyNotice(&current->noticeResult, current->notice);
        current->phase = WaitInviteFailure;
        break;
    case WaitInviteFailure:
        if (current->noticeResult == ConfirmNotice) {
            closeSessionSockets();
            openSessionSockets();
            hostingLobby = 0;
            holdFade = 0;
            joiningInvite = 0;
            current->phase = ResetModes;
        }
        break;
    case SessionBusyNotice:
        SET_NOTICE(0x8006, 49, -1, -1, -1);
        current->noticeResult = 0;
        openLobbyNotice(&current->noticeResult, current->notice);
        current->phase = WaitInviteFailure;
        break;
    case WaitBusyNotice:
        if (current->noticeResult == ConfirmNotice) {
            closeSessionSockets();
            openSessionSockets();
            hostingLobby = 0;
            holdFade = 0;
            joiningInvite = 0;
            current->phase = ResetModes;
        }
        break;
