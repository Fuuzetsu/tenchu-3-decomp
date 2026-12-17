#include "lobby_results.h"
#include "linkage.h"

DATA_SECTION int updatingLobby = 0;
DATA_SECTION StatRequest statRequests[2] = {};
DATA_SECTION LobbyAttribute rankingFields[2] = {
    {0xfffc, 0, 1, {0}},
    {0xffff, 0, 1, {0}}
};
DATA_SECTION LobbyAttribute rankingScore = {0xfffe, 0, 2, {0}};

enum LobbyBoard { MatchStatistics = 1, RankingBoard = 2 };

LobbyUpdateTask *beginLobbyUpdate(int broadcast)
{
    if (!linkActive())
        return 0;
    if (sessionMode == 1)
        return 0;
    LobbyUpdateTask *task = (LobbyUpdateTask *)createTask(runLobbyUpdate, 30000,
                                                         sizeof(LobbyUpdateTask), "LMain");
    task->phase = 0;
    task->broadcast = broadcast;
    task->handle = 0;
    task->retries = 0;
    updatingLobby = 1;
    return task;
}

#define CLOSE_REQUEST()                         \
    if (task->handle) {                         \
        XOnlineTaskClose(task->handle);         \
        task->handle = 0;                       \
    }

// Every failed operation retries from the ranking write, including
// failures while submitting the regular match statistics.
#define RETRY_ON_ERROR()                        \
    if (hr < 0) {                               \
        ++task->retries;                        \
        CLOSE_REQUEST()                         \
        if (task->retries > 3)                  \
            task->phase = 100;                  \
        else                                    \
            task->phase = 1;                    \
        break;                                  \
    }

void runLobbyUpdate(void *data)
{
    LobbyUpdateTask *task = (LobbyUpdateTask *)data;
    int hr = 0;
    int amount = 0;
    int oldRank;
    float rate;
    switch (task->phase) {
    case 0:
        oldRank = lobbyStats[LocalPlayerStats].rank();
        amount = (int)lobbyStats[LocalPlayerStats].points();
        if (amount < 501)
            lobbyStats[LocalPlayerStats].setRank(0);
        else if (amount < 2001)
            lobbyStats[LocalPlayerStats].setRank(1);
        else if (amount < 4001) {
            lobbyStats[LocalPlayerStats].setRank(2);
            if (oldRank >= 3) {
                task->phase = 10;
                break;
            }
        } else {
            lobbyStats[LocalPlayerStats].setRank(3);
            ++task->phase;
            break;
        }
        task->phase = 20;
        break;

    case 1:
        rankingScore.points = lobbyStats[LocalPlayerStats].points();
        statRequests[0].board = RankingBoard;
        statRequests[0].user = localAccount.user;
        statRequests[0].count = 1;
        statRequests[0].fields = &rankingScore;
        CLOSE_REQUEST()
        hr = XOnlineStatWrite(1, statRequests, 0, &task->handle);
        ++task->phase;
        break;
    case 2:
        hr = XOnlineTaskContinue(task->handle);
        if (hr != 0) {
            RETRY_ON_ERROR()
            ++task->phase;
            CLOSE_REQUEST()
        }
        break;

    case 3:
        statRequests[0].user = localAccount.user;
        statRequests[0].board = RankingBoard;
        statRequests[0].count = 2;
        statRequests[0].fields = rankingFields;
        hr = XOnlineStatRead(1, statRequests, 0, &task->handle);
        ++task->phase;
        break;
    case 4:
        hr = XOnlineTaskContinue(task->handle);
        if (hr != 0) {
            RETRY_ON_ERROR()
            hr = XOnlineStatReadGetResult(task->handle, 1, statRequests, 0, 0);
            ++task->phase;
            CLOSE_REQUEST()
        }
        break;
    case 5:
        if (rankingFields[1].value < rankingFields[0].value * 0.3f) {
            lobbyStats[LocalPlayerStats].setRank(4);
            task->phase = 20;
            break;
        }
        rate = (float)lobbyStats[LocalPlayerStats].wins() /
               (lobbyStats[LocalPlayerStats].wins() + lobbyStats[LocalPlayerStats].losses());
        if (lobbyStats[LocalPlayerStats].points() >= 5000 && rate >= 0.6f) {
            lobbyStats[LocalPlayerStats].setRank(4);
            task->phase = 20;
            break;
        }
        task->phase = 20;
        break;

    case 10:
        hr = XOnlineStatReset(localAccount.user, RankingBoard, 0, &task->handle);
        ++task->phase;
        break;
    case 11:
        hr = XOnlineTaskContinue(task->handle);
        if (hr != 0) {
            RETRY_ON_ERROR()
            task->phase = 20;
            CLOSE_REQUEST()
        }
        break;

    case 20:
        statRequests[0].user = localAccount.user;
        statRequests[0].board = MatchStatistics;
        statRequests[0].count = 8;
        statRequests[0].fields = lobbyStats[LocalPlayerStats].data();
        CLOSE_REQUEST()
        hr = XOnlineStatWrite(1, statRequests, 0, &task->handle);
        ++task->phase;
        break;
    case 21:
        hr = XOnlineTaskContinue(task->handle);
        if (hr != 0) {
            RETRY_ON_ERROR()
            task->phase = 30;
            CLOSE_REQUEST()
        }
        break;

    case 30:
        if (!task->broadcast)
            task->phase = 100;
        else
            ++task->phase;
        break;
    case 31:
        sendLobbyUpdate();
        applyProvisionalLoss();
        task->phase = 100;
        break;
    case 100:
        updatingLobby = 0;
        destroyTask(task);
        break;
    }
}

#undef RETRY_ON_ERROR
#undef CLOSE_REQUEST
