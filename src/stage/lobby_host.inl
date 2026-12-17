    case ResetHostOptions:
        current->title = 4;
        current->cursor = 1;
        current->rankFilter = 0;
        current->rule = 0;
        current->access = 0;
        current->lengths[0] = 2;
        current->lengths[1] = 2;
        current->lengths[2] = 2;
        current->phase = EditHostOptions;
        break;
    case EditHostOptions:
        ADD_PROMPT(40);
        i = 1;
        offset = 0;
        OPTION_LABEL(lobbyArt[13], 158, offset);
        OPTION_LABEL(lobbyArt[23 + current->rule], 352, offset);
        if (current->cursor == offset + i)
            graphic->rgba = 0x80808080;
        ++offset;
        OPTION_LABEL(lobbyArt[14], 158, offset);
        OPTION_LABEL(lobbyArt[29 + current->access], 352, offset);
        if (current->cursor == offset + i)
            graphic->rgba = 0x80808080;
        ++offset;
        OPTION_LABEL(lobbyDialogLayouts[28], 328, current->cursor - i);
        OPTION_LABEL(lobbyDialogLayouts[29], 458, current->cursor - i);
        if (held & Up) {
            --current->cursor;
            if (current->cursor < 1)
                current->cursor = 1;
        } else if (held & Down) {
            ++current->cursor;
            if (current->cursor > 2)
                current->cursor = 2;
        } else if (held & Right) {
            ++current->options[current->cursor];
        } else if (held & Left) {
            --current->options[current->cursor];
        }
        current->options[current->cursor] =
            (current->options[current->cursor] + current->lengths[current->cursor]) %
            current->lengths[current->cursor];
        if (controls & ButtonY) {
            choosingInvite = 1;
            current->previous = current->phase;
            current->phase = PickInvitee;
            break;
        }
        if (controls & ButtonB) {
            current->title = 1;
            current->cursor = 0;
            current->phase = ChooseMatchAction;
            break;
        }
        if (controls & ButtonA) {
            current->cursor = 0;
            current->phase = AdvertiseMatch;
        }
        break;
    case AdvertiseMatch:
        privateLobby = current->access;
        hostedMatch.setMode(current->mode);
        hostedMatch.setRankFilter(current->rankFilter);
        hostedMatch.setRule(current->rule);
        if (current->mode == 0)
            hostedMatch.setRank(lobbyStats[LocalPlayerStats].rank());
        else
            hostedMatch.setRank(AnyRank);
        mbstowcs(playerName, localAccount.name, 32);
        hostedMatch.setName(playerName);
#include "lobby_slots.inl"
        hr = hostedMatch.create();
        if (hr < 0)
            break;
        advertisingSession = 1;
        hostingLobby = 1;
        strcpy(hostName, localAccount.name);
        lobbySpinner = 1;
        current->cursor = 0;
        current->phase = PollAdvertisement;
        break;
    case PollAdvertisement:
        hr = hostedMatch.poll();
        if (hr) {
            if (hr < 0) {
                if (hr == (int)0x80155100) {
                    SET_NOTICE(hr, 49, -1, -1, -1);
                    current->phase = ShowNotice;
                } else {
                    current->phase = ConnectionError;
                }
                break;
            }
            sessionHost = 1;
            unsigned flags = presenceFlags();
            if (signedIn)
                XOnlineNotificationSetState(onlinePort, flags, hostedMatch.id, 0, 0);
            streamSocket.listen(0x7fffffff);
            if (choosingInvite) {
                inviteFriend(findInviteSender(selectedFriend));
                choosingInvite = 0;
            }
            lobbySpinner = 0;
            current->pulse = 128;
            current->phase = WaitForGuest;
        }
        break;
    case WaitForGuest:
        offset = 0;
        outgoingInvite = hasOutgoingInvite();
        if (drawLobbyDialog(0)) {
            if (!outgoingInvite) {
                BUILD_LABEL(lobbyDialogLayouts[40]);
                graphic->rgba = (graphic->rgba & 0xffffff) | (unsigned(abs(current->pulse)) << 24);
            } else {
                BUILD_LABEL(lobbyDialogLayouts[54]);
                graphic->rgba = (graphic->rgba & 0xffffff) | (unsigned(abs(current->pulse)) << 24);
            }
            current->pulse -= 2;
            if (current->pulse < -128)
                current->pulse = 128;
            BUILD_LABEL(lobbyArt[13]);
            MOVE_LABEL(158, offset * 12 + 75);
            BUILD_LABEL(lobbyArt[23 + current->rule]);
            MOVE_LABEL(352, offset * 12 + 75);
            graphic->rgba = 0x80808080;
            ++offset;
            BUILD_LABEL(lobbyArt[14]);
            MOVE_LABEL(158, offset * 12 + 75);
            BUILD_LABEL(lobbyArt[29 + current->access]);
            MOVE_LABEL(352, offset * 12 + 75);
            graphic->rgba = 0x80808080;
            ++offset;
            BUILD_LABEL(lobbyPrompts[10]);
            graphic->corners[0].x = 0x7c00;
            graphic->corners[1].x = graphic->corners[1].x - graphic->corners[0].x + 0x7c00;
            graphic->corners[0].y = 0x8050;
            graphic->corners[1].y = graphic->corners[1].y - graphic->corners[0].y + 0x8050;
        }
        if (controls & ButtonB) {
            current->previous = current->phase;
            current->phase = ConfirmEndMatch;
            break;
        }
        if (receiveJoinPacket() == JoinRequest) {
            // This also runs for a private match with no free public slots.
            --hostedMatch.publicFree;
            ++hostedMatch.publicUsed;
            hostedMatch.privateFree = 0;
            hostingLobby = 0;
            unsigned flags = presenceFlags();
            if (signedIn)
                XOnlineNotificationSetState(onlinePort, flags, hostedMatch.id, 0, 0);
            menuRepeatBlocked = 0;
            current->timer = 0;
            current->previous = AnnounceGuest;
            current->phase = UpdateAdvertisement;
        }
        break;
    case AnnounceGuest:
        if (drawLobbyDialog(0))
            ADD_PANEL(41);
        if (receiveJoinPacket() == CancelJoin) {
#include "lobby_reopen.inl"
            current->ready = 0;
            current->timer = 0;
            current->previous = GuestLeft;
            current->phase = UpdateAdvertisement;
            break;
        }
        ++current->timer;
        if (current->timer >= 60) {
            current->timer = 0;
            current->cursor = 0;
            current->phase = ReviewGuest;
            entryPhase = current->phase;
        }
        break;
    case ReviewGuest:
        if (drawLobbyDialog(0)) {
            ADD_PANEL(50);
            ADD_PROMPT(0);
            ADD_PROMPT(9);
            BUILD_LABEL(lobbyArt[15]);
            MOVE_LABEL(106, 56);
            drawColoredPixelText(320, 56, guestName, 7, 0x80326480);
            if (sessionMode == 0) {
                char score[32];
                BUILD_LABEL(lobbyArt[18]);
                MOVE_LABEL(106, 69);
                offset = guestPoints;
                if (offset > 999999)
                    offset = 999999;
                sprintf(score, "%d", offset);
                drawColoredPixelText(320, 66, score, 3, 0x80326480);
                BUILD_LABEL(lobbyArt[17]);
                MOVE_LABEL(106, 82);
                BUILD_LABEL(lobbyArt[34 + guestRank]);
                MOVE_LABEL(320, 80);
            }
        }
        if (receiveJoinPacket() == CancelJoin) {
#include "lobby_reopen.inl"
            current->timer = 0;
            current->previous = GuestLeft;
            current->phase = UpdateAdvertisement;
            break;
        }
        if (controls & ButtonB) {
            if (!joinCancelled)
                sendJoinReply(0, 0);
#include "lobby_reopen.inl"
            if (friends[findInviteSender(peerUser)].state & InviteSent)
                cancelInvite(findInviteSender(peerUser));
            current->timer = 0;
            current->ready = 0;
            current->previous = GuestDeclined;
            current->phase = UpdateAdvertisement;
            break;
        }
        if (controls & ButtonA) {
            current->timer = 0;
            current->phase = AcceptGuest;
        }
        break;
    case AcceptGuest:
        sendJoinReply(1, current->mode);
        current->timer = 0;
        current->phase = AwaitGuestSignal;
        queueSessionSignal(2);
        break;
    case AwaitGuestSignal:
        receiveJoinPacket();
        if (joinCancelled) {
#include "lobby_reopen.inl"
            current->ready = 0;
            current->timer = 0;
            current->previous = GuestLeft;
            current->phase = UpdateAdvertisement;
        }
        if (sessionSignals() & 2) {
            clearSessionSignal(2);
            current->phase = PeersConnected;
        }
        if (current->timer++ > 20) {
            queueSessionSignal(2);
            current->timer = 0;
        }
        break;
    case GuestLeft:
        if (drawLobbyDialog(0))
            ADD_PANEL(45);
        if (controls & ButtonA)
            current->ready = 1;
        ++current->timer;
        if (current->timer >= 300 || (current->timer >= 60 && current->ready)) {
            current->ready = 0;
            current->timer = 0;
            current->cursor = 0;
            current->phase = WaitForGuest;
        }
        break;
    case GuestDeclined:
        if (drawLobbyDialog(0))
            ADD_PANEL(44);
        ++current->timer;
        if (current->timer >= 60) {
            current->timer = 0;
            current->cursor = 0;
            current->phase = WaitForGuest;
        }
        break;

    // Cancel or update the advertisement, then return to the saved phase.
    case RetireMatch:
        if (!current->timer) {
            if (linkActive()) {
                hr = hostedMatch.cancel();
                if (hr < 0) {
                    // Try again next frame.
                } else {
                    ++current->timer;
                }
            } else {
                hostedMatch.clear();
                if (current->previous == EditHostOptions)
                    current->cursor = 1;
                else
                    current->cursor = 0;
                current->timer = 0;
                current->phase = current->previous;
            }
        } else {
            hr = hostedMatch.poll();
            if (hr) {
                if (hr < 0) {
                    current->phase = ConnectionError;
                    break;
                }
                hostedMatch.clear();
                closeSessionSockets();
                openSessionSockets();
                sessionHost = 0;
                advertisingSession = 0;
                hostingLobby = 0;
                if (outgoingInvite) {
                    cancelInvite(findInviteSender(selectedFriend));
                    outgoingInvite = 0;
                }
                unsigned flags = presenceFlags();
                if (signedIn)
                    XOnlineNotificationSetState(onlinePort, flags, NetworkSessionId(), 0, 0);
                if (current->previous == EditHostOptions)
                    current->cursor = 1;
                else
                    current->cursor = 0;
                current->timer = 0;
                current->phase = current->previous;
            }
        }
        break;
    case UpdateAdvertisement:
        if (!current->timer) {
            hr = hostedMatch.update();
            if (hr < 0) {
                // Try again next frame.
            } else {
                ++current->timer;
            }
        } else {
            hr = hostedMatch.poll();
            if (hr) {
                if (hr < 0) {
                    if (hr == (int)0x80155100) {
                        SET_NOTICE(hr, 49, -1, -1, -1);
                        current->phase = ShowNotice;
                    } else {
                        current->phase = ConnectionError;
                    }
                    break;
                }
                current->timer = 0;
                current->cursor = 0;
                current->phase = current->previous;
            }
        }
        break;
    case ConfirmEndMatch:
        SET_NOTICE(0x8001, 51, 0, 9, -1);
        current->noticeResult = 0;
        openLobbyNotice(&current->noticeResult, current->notice);
        current->phase = WaitEndMatch;
        break;
    case WaitEndMatch:
        if (current->noticeResult == DismissNotice) {
            holdFade = 0;
            current->phase = current->previous;
        } else if (current->noticeResult == ConfirmNotice) {
            current->cursor = 1;
            holdFade = 0;
            current->timer = 0;
            current->previous = EditHostOptions;
            current->phase = RetireMatch;
        }
        break;
    case PickInvitee:
        current->friendResult = 0;
        openFriendList(&current->friendResult);
        menuRepeatBlocked = 1;
        current->friendMenuOpen = 1;
        current->phase = WaitInvitee;
        break;
    case WaitInvitee:
        if (current->friendResult == 10) {
            menuRepeatBlocked = 0;
            current->friendMenuOpen = 0;
            choosingInvite = 0;
            current->phase = current->previous;
        } else if (current->friendResult == 11) {
            menuRepeatBlocked = 0;
            current->friendMenuOpen = 0;
            current->access = 1;
            current->phase = AdvertiseMatch;
        }
        break;
