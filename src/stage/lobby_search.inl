    case PollSearch:
#include "lobby_searching.inl"
        if (hr) {
            if (hr < 0) {
                current->phase = ConnectionError;
                break;
            }
            int matches = publicSearch.size();
            if (matches > 0) {
                hr = publicSearch.measure();
                current->phase = PollQuality;
                entryPhase = current->phase;
            } else {
                if (current->action == QuickMatch) {
                    searchingLobby = 0;
                    current->phase = OfferHosting;
                } else {
                    current->phase = NoMatchFound;
                }
                current->timer = sessionMilliseconds();
            }
        }
        break;
    case OfferHosting:
        if (drawLobbyDialog(0)) {
            ADD_PANEL(20);
            ADD_PROMPT(0);
            ADD_PROMPT(9);
        }
        if (controls & ButtonB) {
            current->cursor = 0;
            current->phase = LeaveSearch;
            break;
        }
        if (controls & ButtonA) {
            current->action = CreateMatch;
            current->cursor = 0;
            current->phase = ResetHostOptions;
        }
        break;
    case NoMatchFound:
        if (drawLobbyDialog(0)) {
            ADD_PANEL(19);
            ADD_PROMPT(8);
            ADD_PROMPT(10);
        }
        if (abs(current->timer - sessionMilliseconds()) >= 60000) {
            current->cursor = 0;
            current->phase = StartSearch;
        }
        if (controls & ButtonB) {
            current->phase = LeaveSearch;
            break;
        }
        if (controls & ButtonX) {
            current->cursor = 0;
            current->phase = StartSearch;
        }
        break;
    case PollQuality:
#include "lobby_searching.inl"
        if (hr) {
            int measuring = publicSearch.measuring();
            if (!measuring) {
                if (current->action == QuickMatch)
                    current->phase = JoinFirstMatch;
                else if (current->action == CustomMatch)
                    current->phase = ChooseHost;
            }
        }
        break;
#define JOIN_TARGET selectedLobby
    case JoinFirstMatch: {
        selectedLobby = *publicSearch.at(0);
#include "lobby_connect.inl"
        break;
    }
    case ChooseHost:
        // Retail only obtains gameCount while drawing the dialog, but polls
        // navigation below even if the dialog is still opening.
        if (drawLobbyDialog(0)) {
            int number;
            char owner[32];
            int k;
            unsigned tint;
            LobbyResult record;

            ADD_PROMPT(33);
            BUILD_LABEL(lobbyArt[15]);
            MOVE_LABEL(304, 40);
            BUILD_LABEL(lobbyArt[16]);
            MOVE_LABEL(112, 40);
            ADD_PROMPT(14);
            ADD_PROMPT(15);
            gameCount = publicSearch.size();
            for (k = current->top, number = 0; k < gameCount && k < current->top + 5; ++k, ++number) {
                if (current->cursor == k)
                    tint = 0x80326480;
                else
                    tint = 0x40326480;
                record = *publicSearch.at(k);
                wcstombs(owner, record.name, 32);
                drawColoredPixelText(272, number * 18 + 61, owner, 3, tint);
                offset = 26;
                offset += connectionQuality(&record);
                BUILD_LABEL(lobbyArt[offset]);
                MOVE_LABEL(112, number * 18 + 60);
                graphic->rgba = tint;
            }
            if (current->top <= 0) {
                BUILD_LABEL(friendMenuArt[ListUp]);
                graphic->rgba = 0x40808080;
            } else {
                BUILD_LABEL(friendMenuArt[ListUp]);
                graphic->rgba = 0x80808080;
            }
            MOVE_LABEL(272, 48);
            if (current->top + 5 >= gameCount) {
                BUILD_LABEL(friendMenuArt[ListDown]);
                graphic->rgba = 0x40808080;
            } else {
                BUILD_LABEL(friendMenuArt[ListDown]);
                graphic->rgba = 0x80808080;
            }
            MOVE_LABEL(272, 146);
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
            if (current->cursor >= gameCount)
                current->cursor = gameCount - 1;
            if (current->cursor == current->top + 4) {
                ++current->top;
                if (current->top + 5 > gameCount)
                    current->top = gameCount - 5;
            }
        }
        if (controls & ButtonB) {
            current->phase = LeaveSearch;
            break;
        }
        if (controls & ButtonA) {
            selectedLobby = *publicSearch.at(current->cursor);
#include "lobby_connect.inl"
        }
        break;
#undef JOIN_TARGET
