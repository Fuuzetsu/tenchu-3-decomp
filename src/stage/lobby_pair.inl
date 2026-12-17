    // Once both peers acknowledge the join, only versus needs ranking data.
    case PeersConnected:
        if (drawLobbyDialog(0))
            ADD_PANEL(25);
        isSessionHost();
        if (!sessionMode) {
            current->phase = ReadBothStats;
            entryPhase = current->phase;
        } else {
            current->phase = SetUpVoice;
        }
        break;
    case ReadBothStats:
        if (drawLobbyDialog(0))
            ADD_PANEL(25);
        statRequests[0].user = localAccount.user;
        statRequests[0].board = 1;
        statRequests[0].count = 9;
        statRequests[0].fields = lobbyStats[LocalPlayerStats].data();
        statRequests[1].user = peerUser;
        statRequests[1].board = 1;
        statRequests[1].count = 9;
        statRequests[1].fields = lobbyStats[RemotePlayerStats].data();
        hr = 0;
        if (readStatsTask) {
            XOnlineTaskClose(readStatsTask);
            readStatsTask = 0;
        }
        hr = XOnlineStatRead(2, statRequests, 0, &readStatsTask);
        current->phase = PollBothStats;
        entryPhase = current->phase;
        break;
    case PollBothStats:
        if (drawLobbyDialog(0))
            ADD_PANEL(25);
        if (readStatsTask) {
            hr = XOnlineTaskContinue(readStatsTask);
            if (hr) {
                if (hr < 0) {
                    lobbyStats[LocalPlayerStats].reset();
                    lobbyStats[RemotePlayerStats].reset();
                } else {
                    hr = XOnlineStatReadGetResult(readStatsTask, 2, statRequests, 0, 0);
                    if (!lobbyStats[LocalPlayerStats].complete())
                        lobbyStats[LocalPlayerStats].reset();
                    if (!lobbyStats[RemotePlayerStats].complete())
                        lobbyStats[RemotePlayerStats].reset();
                }
                if (readStatsTask) {
                    XOnlineTaskClose(readStatsTask);
                    readStatsTask = 0;
                }
                current->phase = SetUpVoice;
            }
        }
        break;
    case SetUpVoice: {
        lobbyVoiceStarted = 1;
        startVoiceChat();
        if (!voiceDisabled)
            voiceService.registerRemote(peerUser);
        if (voiceState() > VoiceRestricted)
            voiceService.setPriority(peerUser, onlinePort, rand() % 10);
        beginVoiceSession();
        if (onlineTasks.isMuted(onlinePort, peerUser)) {
            voiceService.setMuted(peerUser, onlinePort, 1);
            voiceService.unregisterLocal(onlinePort);
            voiceRegistered = 0;
        }
        rememberPeer();
        current->title = 5;
        onlineEnabled = 1;
        sessionConnected = 1;
        unsigned flags = presenceFlags();
        onlineEnabled = 0;
        sessionConnected = 0;
        if (signedIn) {
            if (isSessionHost())
                XOnlineNotificationSetState(onlinePort, flags, hostedMatch.id, 0, 0);
            else
                XOnlineNotificationSetState(onlinePort, flags, joinedSession, 0, 0);
        }
        current->timer = 0;
        if (sessionMode == 0)
            current->phase = VersusSummary;
        else if (sessionMode == 1)
            current->phase = CoopSummary;
        break;
    }

#define MATCH_LABEL(index, x, y) \
    BUILD_LABEL(lobbyArt[index]); \
    MOVE_LABEL(x, y)

#define PLAYER_STATS(player, x, numberX) \
    MATCH_LABEL(18, x, 72); \
    current->count += buildLobbyNumber(&current->sprites[current->count], \
                                      (int)lobbyStats[player].points(), numberX, 72); \
    MATCH_LABEL(17, x, 84); \
    MATCH_LABEL(34 + lobbyStats[player].rank(), x + 150, 84); \
    MATCH_LABEL(19, x, 96); \
    current->count += buildLobbyNumber(&current->sprites[current->count], \
                                      lobbyStats[player].wins(), numberX, 96); \
    MATCH_LABEL(20, x, 108); \
    current->count += buildLobbyNumber(&current->sprites[current->count], \
                                      lobbyStats[player].losses(), numberX, 108)

#define MATCH_OPTIONS(x, y, qualityY) \
    MATCH_LABEL(12, x, y); \
    MATCH_LABEL(21 + i, x + 150, y); \
    graphic->rgba = 0x80808080; \
    MATCH_LABEL(13, x, y + 12); \
    MATCH_LABEL(23 + j, x + 150, y + 12); \
    graphic->rgba = 0x80808080; \
    MATCH_LABEL(16, x, y + 24); \
    MATCH_LABEL(offset, x + 150, qualityY); \
    graphic->rgba = 0x80808080

    case VersusSummary:
        ADD_PROMPT(34);
#include "lobby_pair_options.inl"
        ADD_ART(39);
        MATCH_LABEL(15, 56, 48);
        if (isSessionHost())
            drawColoredPixelText(88, 60, hostName, 7, 0x800e1f47);
        else
            drawColoredPixelText(88, 60, guestName, 7, 0x800e1f47);
        PLAYER_STATS(LocalPlayerStats, 56, 275);
        MATCH_OPTIONS(56, 120, 144);
        ADD_ART(40);
        MATCH_LABEL(15, 329, 48);
        if (isSessionHost())
            drawColoredPixelText(361, 60, guestName, 7, 0x800e1f47);
        else
            drawColoredPixelText(361, 60, hostName, 7, 0x800e1f47);
        PLAYER_STATS(RemotePlayerStats, 329, 546);
        MATCH_OPTIONS(329, 120, 144);
        ++current->timer;
        if (current->timer >= 240) {
            menuRepeatBlocked = 0;
            current->title = -1;
            returningToLobby = 0;
            *current->result = 10;
            current->phase = WaitForMatchEnd;
            if (sessionMode == 0) {
                applyProvisionalLoss();
                beginLobbyUpdate(0);
            }
            gameFlags |= 0x1000000;
        }
        break;
    case CoopSummary:
#include "lobby_pair_options.inl"
        ADD_ART(39);
        MATCH_LABEL(15, 56, 48);
        if (isSessionHost())
            drawColoredPixelText(88, 60, hostName, 7, 0x800e1f47);
        else
            drawColoredPixelText(88, 60, guestName, 7, 0x800e1f47);
        MATCH_OPTIONS(56, 72, 96);
        ADD_ART(40);
        MATCH_LABEL(15, 329, 48);
        if (isSessionHost())
            drawColoredPixelText(361, 60, guestName, 7, 0x800e1f47);
        else
            drawColoredPixelText(361, 60, hostName, 7, 0x800e1f47);
        MATCH_OPTIONS(329, 72, 93);
        ++current->timer;
        if (current->timer >= 240) {
            menuRepeatBlocked = 0;
            current->title = -1;
            returningToLobby = 0;
            *current->result = 10;
            current->phase = WaitForMatchEnd;
            gameFlags |= 0x1000000;
        }
        break;
#undef MATCH_OPTIONS
#undef PLAYER_STATS
#undef MATCH_LABEL
