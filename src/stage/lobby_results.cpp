#include "lobby_results.h"
#include "controller.h"
#include "linkage.h"
#include "mission.h"

extern "C" int abs(int value);
extern "C" void *memcpy(void *dest, const void *src, unsigned size);

DATA_SECTION int provisionalLoss = 0;
DATA_SECTION int provisionalPoints = 0;
DATA_SECTION int provisionalDefeats = 0;

// The game updates the local record first on both consoles.
#define RECORD_WIN(player)                                      \
    count = lobbyStats[player].wins();                           \
    ++count;                                                     \
    lobbyStats[player].setWins(count);                           \
    count = lobbyStats[player].winStreak();                      \
    ++count;                                                     \
    lobbyStats[player].setWinStreak(count);                      \
    lobbyStats[player].setLossStreak(0);                         \
    if (count > lobbyStats[player].longestWinStreak())           \
        lobbyStats[player].setLongestWinStreak(count)

#define RECORD_LOSS(player)                                     \
    count = lobbyStats[player].losses();                         \
    ++count;                                                     \
    lobbyStats[player].setLosses(count);                         \
    count = lobbyStats[player].lossStreak();                     \
    ++count;                                                     \
    lobbyStats[player].setLossStreak(count);                     \
    lobbyStats[player].setWinStreak(0);                          \
    if (count > lobbyStats[player].longestLossStreak())          \
        lobbyStats[player].setLongestLossStreak(count)

void updateLobbyStreaks(int winner)
{
    int count;
    if (winner == MatchDraw) {
        lobbyStats[LocalPlayerStats].setWinStreak(0);
        lobbyStats[LocalPlayerStats].setLossStreak(0);
    } else if (winner == GuestWin) {
        if (isSessionHost()) {
            RECORD_LOSS(LocalPlayerStats);
            RECORD_WIN(RemotePlayerStats);
        } else {
            RECORD_WIN(LocalPlayerStats);
            RECORD_LOSS(RemotePlayerStats);
        }
    } else if (winner == HostWin) {
        if (isSessionHost()) {
            RECORD_WIN(LocalPlayerStats);
            RECORD_LOSS(RemotePlayerStats);
        } else {
            RECORD_LOSS(LocalPlayerStats);
            RECORD_WIN(RemotePlayerStats);
        }
    }
}

#undef RECORD_WIN
#undef RECORD_LOSS

// The points field is 64 bits on the service. The game performs
// both adjustments using the low 32 bits.
#define ADJUST_POINTS(player, other, win, lose)                          \
    gap = lobbyStats[other].rank() - lobbyStats[player].rank();          \
    if (versusRecord.winner == win) {                                    \
        if (gap > 0)                                                     \
            change = (gap + 2) * 5 * (gap + 1);                          \
        else                                                             \
            change = (gap + 2) * 5 + 15;                                 \
    } else if (versusRecord.winner == lose) {                            \
        if (gap > 0)                                                     \
            change = 0;                                                  \
        else                                                             \
            change = -1 * gap * gap * 5;                                 \
    }                                                                    \
    change = (int)lobbyStats[player].points() + change;                   \
    lobbyStats[player].setPoints(change)

void updateLobbyPoints()
{
    int local, gap, opponent;
    int change = 0;
    if (!versusRecord.winner)
        return;
    if (isSessionHost()) {
        local = HostWin;
        opponent = GuestWin;
    } else {
        local = GuestWin;
        opponent = HostWin;
    }

    ADJUST_POINTS(LocalPlayerStats, RemotePlayerStats, local, opponent);
    ADJUST_POINTS(RemotePlayerStats, LocalPlayerStats, opponent, local);
}

#undef ADJUST_POINTS

void applyProvisionalLoss()
{
    int amount, gap, defeats;
    if (sessionMode != 0)
        return;
    defeats = lobbyStats[LocalPlayerStats].losses();
    provisionalDefeats = 1;
    defeats += provisionalDefeats;
    if (defeats < 0) {
        defeats = 0;
        provisionalDefeats = 0;
    }
    lobbyStats[LocalPlayerStats].setLosses(defeats);
    gap = 0 - (lobbyStats[LocalPlayerStats].rank() + 1);
    provisionalPoints = -1 * gap * gap * 5;
    amount = (int)lobbyStats[LocalPlayerStats].points() + provisionalPoints;
    if (amount < 0) {
        amount = 0;
        provisionalPoints = 0;
    }
    lobbyStats[LocalPlayerStats].setPoints(amount);
    provisionalLoss = 1;
}

void undoProvisionalLoss()
{
    int amount, rank, losses;
    if (sessionMode != 0)
        return;
    losses = lobbyStats[LocalPlayerStats].losses();
    if (losses > 0)
        losses -= provisionalDefeats;
    lobbyStats[LocalPlayerStats].setLosses(losses);
    amount = (int)lobbyStats[LocalPlayerStats].points() + abs(provisionalPoints);
    lobbyStats[LocalPlayerStats].setPoints(amount);

    rank = lobbyStats[LocalPlayerStats].rank();
    amount = (int)lobbyStats[LocalPlayerStats].points();
    if (rank < 4) {
        if (amount < 501)
            lobbyStats[LocalPlayerStats].setRank(0);
        else if (amount < 2001)
            lobbyStats[LocalPlayerStats].setRank(1);
        else if (amount < 4001)
            lobbyStats[LocalPlayerStats].setRank(2);
        else
            lobbyStats[LocalPlayerStats].setRank(3);
    } else {
        if (amount < 4001)
            lobbyStats[LocalPlayerStats].setRank(2);
    }
    provisionalLoss = 0;
}

int sendLobbyUpdate()
{
    SessionPacket record(LobbyUpdate);
    LobbyMessage *body = (LobbyMessage *)record.data();
    memcpy(body, lobbyStats[LocalPlayerStats].data(), sizeof(*body));
    sendSessionPacket(&record, 0);
    return 0;
}
