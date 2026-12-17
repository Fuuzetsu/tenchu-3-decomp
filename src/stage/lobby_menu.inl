    case ShowLeaderboard:
        current->title = -1;
        current->noticeResult = 0;
        openLeaderboard(&current->noticeResult);
        current->phase = WaitLeaderboard;
        break;
    case WaitLeaderboard:
        if (current->noticeResult == 100)
            current->phase = ConnectionError;
        if (current->noticeResult == 10)
            current->phase = ResetModes;
        break;
    case ResetModes:
        current->title = 1;
        current->count = 0;
        current->cursor = 0;
        current->mode = 0;
        sessionMode = 0;
        joiningInvite = 0;
        holdFade = 0;
        resumeLobby = 0;
        leaderboardActive = 0;
        gameFlags &= ~0x01800000;
        current->phase = ChooseMode;
        break;
    case ChooseMode:
        offset = current->count;
        ADD_ART(6);
        ADD_ART(7);
        ADD_ART(8);
        graphic = &current->sprites[offset + current->cursor];
        graphic->rgba = 0x80808080;
        if (current->cursor == 0)
            ADD_PROMPT(38);
        else if (current->cursor == 1)
            ADD_PROMPT(39);
        ADD_PROMPT(14);
        ADD_PROMPT(16);
        if (held & Up) {
            --current->cursor;
            if (current->cursor < 0)
                current->cursor = 0;
        } else if (held & Down) {
            ++current->cursor;
            if (current->cursor > 2)
                current->cursor = 2;
        }
        if (controls & ButtonB) {
            current->previous = current->phase;
            current->phase = ConfirmSignOut;
            break;
        }
        if (controls & ButtonA) {
            if (current->cursor == 2) {
                current->phase = ShowLeaderboard;
            } else {
                current->mode = current->cursor;
                sessionMode = current->mode;
                current->cursor = 0;
                current->phase = ChooseMatchAction;
            }
        }
        break;
    case ChooseMatchAction:
        offset = current->count;
        ADD_ART(9);
        ADD_ART(10);
        ADD_ART(11);
        graphic = &current->sprites[offset + current->cursor];
        graphic->rgba = 0x80808080;
        if (current->cursor == 0)
            ADD_PROMPT(37);
        else if (current->cursor == 1)
            ADD_PROMPT(36);
        else
            ADD_PROMPT(35);
        ADD_PROMPT(14);
        ADD_PROMPT(15);
        if (held & Up) {
            --current->cursor;
            if (current->cursor < 0)
                current->cursor = 0;
        } else if (held & Down) {
            ++current->cursor;
            if (current->cursor >= 3)
                current->cursor = 2;
        }
        if (controls & ButtonB) {
            current->cursor = 0;
            current->phase = ChooseMode;
        }
        if (controls & ButtonA) {
            if (current->cursor == 0) {
                current->action = QuickMatch;
                current->phase = ResetSearch;
            } else if (current->cursor == 1) {
                current->action = CustomMatch;
                current->phase = ResetSearch;
            } else {
                current->action = CreateMatch;
                current->phase = ResetHostOptions;
            }
        }
        break;
    case ResetSearch:
        if (current->action == QuickMatch)
            current->title = 2;
        else
            current->title = 3;
        if (current->mode == 0)
            current->cursor = 0;
        else
            current->cursor = 2;
        current->rankFilter = 1;
        current->rule = 0;
        current->access = 0;
        current->lengths[0] = 3;
        current->lengths[1] = 2;
        current->lengths[2] = 2;
        searchingLobby = 0;
        if (current->action == QuickMatch)
            current->phase = StartSearch;
        else if (current->action == CustomMatch)
            current->phase = EditSearch;
        break;

    // The rule field is transmitted but skipped by the option cursor.
    case EditSearch:
        searchingLobby = 0;
        ADD_PROMPT(32);
        offset = 0;
        i = 1;
        if (current->mode == 0) {
            OPTION_LABEL(lobbyArt[17], 158, offset);
            OPTION_LABEL(lobbyArt[31 + current->rankFilter], 352, offset);
            if (current->cursor == offset)
                graphic->rgba = 0x80808080;
            ++offset;
        }
        OPTION_LABEL(lobbyArt[13], 158, offset);
        OPTION_LABEL(lobbyArt[23 + current->access], 352, offset);
        if (current->cursor == offset + current->mode + i)
            graphic->rgba = 0x80808080;
        ++offset;
        if (current->cursor < 2)
            i = 0;
        OPTION_LABEL(lobbyDialogLayouts[28], 328, current->cursor - current->mode - i);
        OPTION_LABEL(lobbyDialogLayouts[29], 458, current->cursor - current->mode - i);
        ADD_PROMPT(14);
        ADD_PROMPT(15);
        if (held & Up) {
            --current->cursor;
            if (current->cursor < current->mode || current->cursor == 1) {
                if (current->mode == 0)
                    current->cursor = current->mode;
                else
                    current->cursor = current->mode + i;
            }
        } else if (held & Down) {
            ++current->cursor;
            if (current->cursor > 2 || current->cursor == 1)
                current->cursor = 2;
        } else if (held & Right) {
            ++current->options[current->cursor];
        } else if (held & Left) {
            --current->options[current->cursor];
        }
        current->options[current->cursor] =
            (current->options[current->cursor] + current->lengths[current->cursor]) %
            current->lengths[current->cursor];
        if (controls & ButtonB) {
            current->cursor = 0;
            current->phase = ChooseMatchAction;
            current->title = 1;
            break;
        }
        if (controls & ButtonA) {
            current->cursor = 0;
            current->top = 0;
            current->phase = StartSearch;
        }
        break;
    case StartSearch:
        searchingLobby = 1;
        publicSearch.cancel();
        publicSearch.release();
        if (current->mode == 0) {
            long long minRank, maxRank;
            if (current->rankFilter == 0) {
                minRank = AnyRank;
                maxRank = lobbyStats[LocalPlayerStats].rank();
            } else if (current->rankFilter == 1) {
                i = lobbyStats[LocalPlayerStats].rank() - 1;
                if (i < 0)
                    minRank = 0;
                else
                    minRank = i;
                maxRank = (long long)lobbyStats[LocalPlayerStats].rank() + 1;
            } else if (current->rankFilter == 2) {
                minRank = lobbyStats[LocalPlayerStats].rank();
                maxRank = AnyRank;
            }
            hr = publicSearch.start(current->mode, current->rule, current->access, minRank, maxRank);
        } else {
            hr = publicSearch.start(current->mode, current->rule, current->access, AnyRank, AnyRank);
        }
        if (hr < 0) {
            if (hr == (int)0x80155100) {
                SET_NOTICE(hr, 49, -1, -1, -1);
            }
            current->phase = ShowNotice;
            break;
        }
        current->pulse = 128;
        current->phase = PollSearch;
        break;
