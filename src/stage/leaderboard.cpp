#include "leaderboard.h"
#include "debug_text.h"
#include "friend_menu.h"
#include "game_state.h"
#include "input.h"
#include "linkage.h"
#include "packet_api.h"

extern "C" int strcmp(const char *first, const char *second);

DATA_SECTION int leaderboardActive = 0;
DATA_SECTION unsigned short leaderboardColumns[9] = {
    0, 1, 2, 3, 4, 5, 6, 0xfffe, 0xffff
};

Leaderboard *openLeaderboard(int *result)
{
    Leaderboard *task = (Leaderboard *)createTask(updateLeaderboard, 30001,
                                                 sizeof(Leaderboard), "LMain");
    task->result = result;
    task->phase = 0;
    leaderboardActive = 1;
    return task;
}

#define CLOSE_BOARD() \
    if (current->handle) { \
        XOnlineTaskClose(current->handle); \
        current->handle = 0; \
    }

#define POLL_BOARD() \
    if (keys & ButtonB) { \
        CLOSE_BOARD() \
        current->phase = 100; \
        break; \
    } \
    hr = XOnlineTaskContinue(current->handle)

// Both queries draw from the same retry allowance.
#define RETRY_BOARD(restart) \
    if (hr < 0) { \
        if (current->retries < 2) { \
            ++current->retries; \
            current->phase = restart; \
            CLOSE_BOARD() \
            break; \
        } \
        *current->result = 100; \
        current->phase = 100; \
        CLOSE_BOARD() \
        break; \
    }

void updateLeaderboard(void *data)
{
    int screenRow;
    int hr;
    unsigned keys;
    int field;
    SpritePacket *label;
    int person;
    unsigned buttons;
    int baseline;
    unsigned color;
    Leaderboard *current = (Leaderboard *)data;
    hr = 0;
    buttons = menuButtons[0];
    keys = pressedButtons[0];
    if (menuRepeatBlocked) {
        buttons = 0;
        keys = 0;
    }
    if (*current->result == 1 || !leaderboardActive)
        current->phase = 100;
    switch (current->phase) {
    case 0:
        current->handle = 0;
        current->nearbyStart = 0;
        current->topStart = 0;
        current->count = 0;
        current->nearbyCount = 0;
        current->topCount = 0;
        current->unknown30 = 0;
        current->retries = 0;
        current->phase = 10;
        break;
    case 10:
        hr = XOnlineStatLeaderEnumerate(&localAccount.user, 1, 51, 1, 9, leaderboardColumns,
                                        0, &current->handle);
        gameFlags |= 0x01000000;
        ++current->phase;
        break;
    case 11:
        POLL_BOARD();
        if (hr) {
            RETRY_BOARD(10)
            hr = XOnlineStatLeaderEnumerateGetResults(current->handle, 51, current->nearby,
                    51 * 9, current->nearbyFields, &field, &current->nearbyCount,
                    sizeof(current->buffer), current->buffer);
            current->nearbyTotal = field;
            CLOSE_BOARD()
            ++current->phase;
            current->timer = 0;
        }
        buildSprite(&current->sprites[current->count++], &lobbyPrompts[28]);
        break;
    case 12:
        if (keys & ButtonB) {
            current->phase = 100;
            break;
        }
        if (current->timer++ > 60)
            current->phase = 20;
        buildSprite(&current->sprites[current->count++], &lobbyPrompts[28]);
        break;
    case 20:
        hr = XOnlineStatLeaderEnumerate(0, 1, 50, 1, 9, leaderboardColumns,
                                        0, &current->handle);
        ++current->phase;
        break;
    case 21:
        POLL_BOARD();
        if (hr) {
            RETRY_BOARD(20)
            hr = XOnlineStatLeaderEnumerateGetResults(current->handle, 50, current->top,
                    50 * 9, current->topFields, &field, &current->topCount,
                    sizeof(current->buffer), current->buffer);
            current->topTotal = field;
            CLOSE_BOARD()
            current->phase = 30;
            gameFlags &= ~0x01800000;
        }
        buildSprite(&current->sprites[current->count++], &lobbyPrompts[28]);
        break;
    case 30:
        for (person = 0; person < 51; ++person) {
            if (!strcmp(localAccount.name, current->nearby[person].name))
                break;
        }
        current->nearbyIndex = person;
        current->nearbyStart = person;
        if (current->nearbyStart + 10 >= current->nearbyCount)
            current->nearbyStart = current->nearbyCount - 10;
        ++current->phase;
        break;
    case 31:
#define BOARD_PLAYERS nearby
#define BOARD_FIELDS nearbyFields
#define BOARD_START nearbyStart
#define BOARD_COUNT nearbyCount
#define BOARD_INDEX nearbyIndex
#define BOARD_HEADING 74
#define BOARD_PROMPT 26
#define OTHER_BOARD 40
#include "leaderboard_page.inl"
        break;
    case 40:
        for (person = 0; person < 51; ++person) {
            if (!strcmp(localAccount.name, current->top[person].name))
                break;
        }
        current->topStart = 0;
        current->topIndex = person;
        ++current->phase;
        break;
    case 41:
#define BOARD_PLAYERS top
#define BOARD_FIELDS topFields
#define BOARD_START topStart
#define BOARD_COUNT topCount
#define BOARD_INDEX topIndex
#define BOARD_HEADING 75
#define BOARD_PROMPT 25
#define OTHER_BOARD 30
#include "leaderboard_page.inl"
        break;
    case 100:
        if (leaderboardActive && (!*current->result || *current->result == 1))
            *current->result = 10;
        leaderboardActive = 0;
        CLOSE_BOARD()
        destroyTask(current);
    }
#include "submit_lobby_sprites.inl"
}

#undef POLL_BOARD
#undef RETRY_BOARD
#undef CLOSE_BOARD
