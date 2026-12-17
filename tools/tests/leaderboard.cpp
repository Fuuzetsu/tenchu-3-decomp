#include "leaderboard.h"
#include "friend_menu.h"
#include "game_state.h"
#include "input.h"
#include "packet_api.h"
#include "debug_text.h"
#include <cassert>
#include <cstdio>
#include <cstring>

static_assert(sizeof(RankedPlayer) == 44 && sizeof(LobbyAttribute) == 16);
SpriteLayout lobbyPrompts[41];
SessionAccount localAccount;
unsigned gameFlags, menuButtons[2], pressedButtons[2];
int menuRepeatBlocked;
PacketCursor *packetCursor;
static Leaderboard board;
static int result, starts, closes, polls, reads, status, token;
static int numbers, texts, submitted, highlighted, badges;
static bool top, active;
static const SpriteLayout *first;

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    assert(!active && callback == updateLeaderboard);
    assert(priority == 30001 && size == sizeof(board) && !std::strcmp(name, "LMain"));
    board = {};
    board.update = callback;
    active = true;
    return &board;
}
void destroyTask(Task *task)
{
    assert(task == &board && active && !leaderboardActive && !board.handle);
    active = false;
}
extern "C" int XOnlineStatLeaderEnumerate(SessionUser *user, int first, int count, int id,
                                           int columns, unsigned short *ids, void *event, void **handle)
{
    assert(first == 1 && id == 1 && !event && handle == &board.handle && !*handle);
    top = user == nullptr;
    assert(top ? count == 50 : count == 51 && user == &localAccount.user);
    assert(columns == 9 && ids[7] == 0xfffe && ids[8] == 0xffff);
    for (int i = 0; i < 7; ++i)
        assert(ids[i] == i);
    ++starts;
    *handle = &token;
    return 0;
}
extern "C" int XOnlineTaskContinue(void *handle)
{
    assert(handle == &token);
    ++polls;
    return status;
}
extern "C" int XOnlineTaskClose(void *handle)
{
    assert(handle == &token && starts == closes + 1);
    ++closes;
    return 0;
}
extern "C" int XOnlineStatLeaderEnumerateGetResults(void *handle, int capacity,
                RankedPlayer *players, int fieldCount, LobbyAttribute *fields,
                int *total, int *returned, int bytes, void *buffer)
{
    assert(handle == &token && fields == (top ? board.topFields : board.nearbyFields));
    assert(players == (top ? board.top : board.nearby) && fieldCount == capacity * 9);
    assert(bytes == 3366 && buffer == board.buffer);
    *total = 128;
    *returned = capacity;
    ++reads;
    for (int i = 0; i < capacity; ++i) {
        std::snprintf(players[i].name, sizeof(players[i].name), "%c%d", top ? 'T' : 'N', i);
        fields[i * 9].value = 5;
        fields[i * 9 + 1].value = 2;
        fields[i * 9 + 2].value = i % 5;
        fields[i * 9 + 7].value = 1000 - i;
        fields[i * 9 + 8].value = i + 1;
    }
    return 0;
}

static int currentIndex(int row)
{
    return row + (board.phase == 31 ? board.nearbyStart : board.topStart);
}
int buildSmallLobbyNumber(SpritePacket *out, int value, int x, int y, unsigned color)
{
    int row = numbers / 5;
    int index = currentIndex(row);
    int values[] = {index + 1, 1000 - index, 71, 5, 7};
    int positions[] = {103, 307, 462, 539, 591};
    assert(x == positions[numbers % 5] && value == values[numbers % 5]);
    assert(y == 59 + row * 13 && out == &board.sprites[board.count]);
    ++numbers;
    return 1;
}
int drawTextAtDepth(int x, int y, unsigned depth, const char *text, int size, unsigned color)
{
    int row = texts / 3;
    int index = currentIndex(row);
    assert(row < 10 && y == 59 + 13 * row && depth == 0xffffff && size == 4);
    if (texts % 3 == 0) {
        assert(x == 112 && text == (board.phase == 31 ? board.nearby : board.top)[index].name);
        if (!std::strcmp(text, localAccount.name)) {
            assert(color == 0x80008080);
            ++highlighted;
        } else
            assert(color == 0x80808080);
    } else if (texts % 3 == 1)
        assert(x == 464 && !std::strcmp(text, "%"));
    else
        assert(x == 540 && !std::strcmp(text, "/"));
    ++texts;
    return 0;
}
void buildSprite(SpritePacket *out, const SpriteLayout *layout)
{
    *out = {};
    if (out == board.sprites)
        first = layout;
    if (out >= board.sprites + 10) {
        assert(layout == &lobbyArt[34 + currentIndex(badges) % 5]);
        ++badges;
    }
}
PacketCursor *setPacketTexture(PacketCursor *cursor, int slot) { return cursor; }
PacketCursor *setPacketBlend(PacketCursor *cursor, unsigned alpha)
{
    assert(alpha == 68);
    return cursor;
}
PacketCursor *submitSprite(PacketCursor *cursor, const SpritePacket *sprite)
{
    assert(sprite == &board.sprites[submitted++]);
    return cursor;
}

static void frame(unsigned move = 0, unsigned press = 0)
{
    submitted = numbers = texts = highlighted = badges = 0;
    first = nullptr;
    menuButtons[0] = move;
    pressedButtons[0] = press;
    assert(active);
    board.update(&board);
    assert(!board.count);
    if (numbers)
        assert(numbers == 50 && texts == 30 && badges == 10 && submitted == 70);
}
static void start()
{
    starts = closes = polls = reads = result = status = 0;
    gameFlags = 0x800000;
    std::strcpy(localAccount.name, "N48");
    assert(openLeaderboard(&result) == &board && leaderboardActive);
    frame();
    frame();
    assert(board.phase == 11 && !top && starts == 1 && gameFlags == 0x1800000);
}
static void startTop()
{
    status = 1;
    frame();
    assert(board.phase == 12 && !board.handle && board.nearbyCount == 51);
    assert(board.nearbyTotal == 128 && reads == 1);
    for (int i = 0; i < 61; ++i) {
        frame();
        assert(board.phase == 12 && submitted == 1 && first == lobbyPrompts + 28);
    }
    frame();
    assert(board.phase == 20);
    frame();
    assert(board.phase == 21 && top);
}
static void pages()
{
    start();
    frame();
    assert(submitted == 1 && !closes && polls == 1);
    startTop();
    frame();
    assert(reads == 2 && closes == 2 && board.phase == 30 && !gameFlags);
    assert(board.topCount == 50 && board.topTotal == 128);
    frame();
    assert(board.nearbyIndex == 48 && board.nearbyStart == 41 && board.phase == 31);
    frame(Down);
    assert(board.nearbyStart == 41 && highlighted && first == friendMenuArt + 74);
    frame(Up);
    assert(board.nearbyStart == 40 && highlighted);
    menuRepeatBlocked = 1;
    frame(Up, ButtonB);
    assert(board.nearbyStart == 40 && board.phase == 31);
    menuRepeatBlocked = 0;
    frame(0, ButtonA);
    frame();
    assert(board.topStart == 0 && board.topIndex == 51 && board.phase == 41);
    frame(Down);
    assert(!highlighted && board.topStart == 1 && first == friendMenuArt + 75);
    frame(0, ButtonA);
    frame();
    assert(board.nearbyStart == 41);
    std::strcpy(board.top[3].name, localAccount.name);
    frame(0, ButtonA);
    frame();
    assert(board.topIndex == 3);
    frame(0, ButtonB);
    assert(highlighted && board.phase == 100);
    frame();
    assert(result == 10 && !active && closes == starts);
}

int main()
{
    pages();
    start();
    status = -1;
    frame();
    assert(board.phase == 10 && board.retries == 1 && closes == 1);
    frame();
    startTop();
    status = -1;
    frame();
    assert(board.phase == 20 && board.retries == 2);
    frame();
    frame();
    assert(board.phase == 100 && result == 100 && closes == 4);
    frame();
    assert(!active && result == 100 && starts == closes);

    start();
    frame(0, ButtonB);
    assert(board.phase == 100 && closes == 1 && !polls);
    frame();
    assert(!active && result == 10);
    start();
    result = 1;
    frame();
    assert(!active && result == 10 && closes == 1);
    start();
    startTop();
    leaderboardActive = 0;
    frame();
    assert(!active && !result && closes == starts);
}
