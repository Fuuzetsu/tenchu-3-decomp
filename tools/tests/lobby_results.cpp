#include "lobby_results.h"
#include "mission.h"
#include <cassert>
#include <cstring>

static bool connected = true, running;
static int host, writes, reads, resets, closes, packets, status;
static int players, position;
static LobbyUpdateTask storage;
static LobbyMessage sent;
static LobbyAttributes &local = lobbyStats[LocalPlayerStats];
static LobbyAttributes &remote = lobbyStats[RemotePlayerStats];

VersusRecord versusRecord;
SessionAccount localAccount;
int sessionMode;

int linkActive() { return connected; }
int isSessionHost() { return host; }
Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    assert(!running && callback == runLobbyUpdate && priority == 30000);
    assert(size == sizeof(storage) && !std::strcmp(name, "LMain"));
    running = true;
    storage.update = callback;
    return &storage;
}
void destroyTask(Task *task)
{
    assert(running && task == &storage && !updatingLobby && !storage.handle);
    running = false;
}

static void start(int count, StatRequest *requests, void *event, void **handle)
{
    assert(requests == statRequests && count == 1 && !event && !*handle);
    assert(!std::memcmp(&requests[0].user, &localAccount.user, sizeof(SessionUser)));
    *handle = &storage;
}
int XOnlineStatWrite(int count, StatRequest *requests, void *event, void **handle)
{
    start(count, requests, event, handle);
    if (requests->board == 2) {
        assert(requests->count == 1 && requests->fields == &rankingScore);
        assert(rankingScore.id == 0xfffe && rankingScore.type == 2);
        assert(rankingScore.points == local.points());
    } else {
        assert(requests->board == 1 && requests->count == 8 && requests->fields == local.fields);
    }
    ++writes;
    return 0;
}
int XOnlineStatReset(SessionUser user, int board, void *event, void **handle)
{
    assert(!std::memcmp(&user, &localAccount.user, sizeof(SessionUser)));
    assert(board == 2 && !event && !*handle);
    *handle = &storage;
    ++resets;
    return 0;
}
int XOnlineStatRead(int count, StatRequest *requests, void *event, void **handle)
{
    start(count, requests, event, handle);
    assert(requests->count == 2 && requests->board == 2 && requests->fields == rankingFields);
    ++reads;
    return 0;
}
int XOnlineStatReadGetResult(void *handle, int count, StatRequest *requests, void *data, void *size)
{
    assert(handle == &storage && count == 1 && requests == statRequests && !data && !size);
    assert(rankingFields[0].id == 0xfffc && rankingFields[1].id == 0xffff);
    rankingFields[0].value = players;
    rankingFields[1].value = position;
    return 0;
}
int XOnlineTaskClose(void *handle)
{
    assert(handle == &storage);
    ++closes;
    return 0;
}
int XOnlineTaskContinue(void *handle)
{
    assert(handle == &storage);
    return status;
}
int sendSessionPacket(SessionPacket *packet, SessionAddress *to)
{
    assert(!to && packet->kind() == LobbyUpdate && packet->size() == 148);
    std::memcpy(&sent, packet->data(), sizeof(sent));
    ++packets;
    return packet->size();
}

static void play()
{
    for (host = 0; host <= 1; ++host) {
        int win = host ? HostWin : GuestWin;
        int lose = host ? GuestWin : HostWin;
        local.reset();
        remote.reset();
        updateLobbyStreaks(win);
        updateLobbyStreaks(win);
        assert(local.wins() == 2 && !local.losses() && local.winStreak() == 2);
        assert(remote.losses() == 2 && !remote.wins() && remote.lossStreak() == 2);
        updateLobbyStreaks(lose);
        assert(local.longestWinStreak() == 2 && !local.winStreak() && local.lossStreak() == 1);
        assert(remote.longestLossStreak() == 2 && !remote.lossStreak() && remote.winStreak() == 1);
        updateLobbyStreaks(MatchDraw);
        assert(!local.lossStreak() && !local.winStreak() && remote.winStreak() == 1);

        for (int a = 0; a <= 4; ++a) {
            local.setRank(a);
            for (int b = 0; b <= 4; ++b) {
                remote.setRank(b);
                local.setPoints(125);
                remote.setPoints(150);
                versusRecord.winner = MatchDraw;
                updateLobbyPoints();
                assert(local.points() == 125 && remote.points() == 150);
                constexpr int wins[] = {5, 10, 15, 20, 25, 30, 60, 100, 150};
                constexpr int losses[] = {-80, -45, -20, -5, 0, 0, 0, 0, 0};
                versusRecord.winner = win;
                updateLobbyPoints();
                assert(local.points() == 125 + wins[b - a + 4]);
                assert(remote.points() == 150 + losses[a - b + 4]);
                versusRecord.winner = lose;
                updateLobbyPoints();
                assert(local.points() == 125 + wins[b - a + 4] + losses[b - a + 4]);
                assert(remote.points() == 150 + losses[a - b + 4] + wins[a - b + 4]);
            }
        }
    }
}

static void provisional()
{
    local.reset();
    local.setRank(2);
    local.setPoints(3000);
    sessionMode = 1;
    applyProvisionalLoss();
    assert(!provisionalLoss && local.points() == 3000 && !local.losses());
    sessionMode = 0;
    applyProvisionalLoss();
    assert(provisionalLoss && local.points() == 2955 && local.losses() == 1);
    undoProvisionalLoss();
    assert(!provisionalLoss && local.points() == 3000 && !local.losses());
    local.setPoints(44);
    applyProvisionalLoss();
    assert(!local.points() && !provisionalPoints);
    undoProvisionalLoss();
    assert(!local.points() && !local.rank() && !local.losses());
}

static void finish()
{
    for (int i = 0; i < 25 && running; ++i)
        storage.update(&storage);
    assert(!running && !updatingLobby && closes == writes + reads + resets);
}

static void upload()
{
    connected = false;
    assert(!beginLobbyUpdate(0));
    connected = true;
    sessionMode = 1;
    assert(!beginLobbyUpdate(0));
    sessionMode = 0;
    localAccount.user = {1, 34, 2};
    players = 50;
    position = 16;
    status = 1;
    local.reset();
    local.setWins(6);
    local.setLosses(4);
    const int values[] = {500, 501, 2000, 2001, 4000, 4001, 4999, 5000};
    const int ranks[] = {0, 1, 1, 2, 2, 3, 3, 4};
    for (int i = 0; i < 8; ++i) {
        local.setPoints(values[i]);
        assert(beginLobbyUpdate(0) == &storage && running && updatingLobby);
        finish();
        assert(local.rank() == ranks[i]);
    }
    assert(reads == 3 && writes == 11 && !resets && !packets);
    local.setPoints(4000);
    beginLobbyUpdate(0);
    finish();
    assert(resets == 1 && local.rank() == 2);
    position = 14;
    local.setPoints(4001);
    beginLobbyUpdate(1);
    finish();
    assert(local.rank() == 4 && packets == 1 && sent.fields[7].points == 4001);
    assert(provisionalLoss && local.points() == 3876 && local.losses() == 5);
    undoProvisionalLoss();
    assert(local.rank() == 4 && local.points() == 4001 && local.losses() == 4);

    int before = writes;
    local.reset();
    beginLobbyUpdate(0);
    status = 0;
    runLobbyUpdate(&storage);
    assert(storage.phase == 20);
    runLobbyUpdate(&storage);
    runLobbyUpdate(&storage);
    assert(storage.phase == 21 && storage.handle && !storage.retries);
    status = -1;
    runLobbyUpdate(&storage);
    assert(storage.phase == 1 && !storage.handle && storage.retries == 1);
    finish();
    assert(storage.retries == 4 && writes == before + 4 && packets == 1);
}

int main()
{
    play();
    provisional();
    upload();
}
