#include "lobby_results.h"
#include <cassert>

static int handles[5], steps[5], closed[5], getStatus, changeStatus, startupStatus;
static unsigned adds, removes;

static SessionUser player(unsigned id, unsigned flags = 0)
{
    SessionUser user = {};
    user.low = id;
    user.high = 1;
    user.flags = flags;
    return user;
}

extern "C" int XOnlineMutelistStartup(void *event, void **task)
{
    assert(!event && !*task);
    if (startupStatus >= 0)
        *task = &handles[4];
    return startupStatus;
}

extern "C" int XOnlineMutelistGet(unsigned port, unsigned limit, void *event, void **task,
                                   MutedUser *users, unsigned *count)
{
    assert(port < 4 && limit == 250 && !event && !*task && users);
    if (getStatus < 0)
        return getStatus;
    users[0].user = player(1, 4);
    *count = 1;
    *task = &handles[port];
    return 0;
}

extern "C" int XOnlineTaskContinue(void *task)
{
    int port = static_cast<int *>(task) - handles;
    assert(port >= 0 && port <= 4 && !closed[port]);
    if (port == 4)
        return ++steps[4] < 4 ? 0 : 0x1500f2;
    if (!steps[port]++)
        return 0;
    return port == 3 ? -1 : 1;
}

extern "C" int XOnlineTaskClose(void *task)
{
    int port = static_cast<int *>(task) - handles;
    assert(port >= 0 && port <= 4 && !closed[port]++);
    return 0;
}

extern "C" int XOnlineMutelistAdd(unsigned port, SessionUser user)
{
    assert(port == 1 && user.high == 1);
    ++adds;
    return changeStatus;
}

extern "C" int XOnlineMutelistRemove(unsigned port, SessionUser user)
{
    assert(port == 1 && user.high == 1);
    ++removes;
    return changeStatus;
}

int main()
{
    static_assert(sizeof(MutedUser) == 16);
    OnlineTasks &lists = onlineTasks;
    assert(lists.ready() && !lists.mainTask);
    startupStatus = -5;
    assert(lists.start() == -5 && !lists.mainTask);
    startupStatus = 1;
    assert(lists.start() == 1 && lists.mainTask);
    assert(lists.startMuteList(1) == 0 && lists.startMuteList(3) == 0);
    assert(!lists.ready() && lists.pump() == 0 && !lists.ready());
    assert(lists.mute(1, player(2)) < 0 && !adds);
    assert(lists.unmute(1, player(1)) < 0 && !removes);
    assert(lists.pump() == 0 && lists.ready());
    assert(closed[1] && closed[3] && steps[4] == 2);
    assert(lists.isMuted(1, player(1)) && !lists.isMuted(1, player(1, 1)));
    SessionUser other = player(1);
    other.high = 2;
    assert(!lists.isMuted(1, other));
    assert(!lists.mute(1, player(1)) && adds == 1 && lists.count[1] == 1);
    changeStatus = -7;
    assert(lists.mute(1, player(2)) == -7 && lists.count[1] == 1);
    assert(lists.unmute(1, player(1)) == -7 && lists.isMuted(1, player(1)));
    changeStatus = 0;
    for (unsigned i = 2; i <= 250; ++i)
        assert(!lists.mute(1, player(i)));
    assert(lists.count[1] == 250 && !lists.mute(1, player(251)));
    assert(lists.count[1] == 226 && lists.count[3] == 1);
    for (unsigned i = 1; i <= 251; ++i)
        assert(lists.findMuted(1, player(i)) == (i <= 25 ? 250 : i - 26));
    assert(!lists.unmute(1, player(70)) && lists.findMuted(1, player(71)) == 44);
    assert(!lists.unmute(1, player(251)) && !lists.isMuted(1, player(251)));
    assert(lists.count[1] == 224 && removes == 3);

    assert(!lists.startMuteList(2) && !lists.ready());
    assert(lists.stopMuteList(2) == 1 && steps[2] == 2 && closed[2]);
    assert(!lists.users[2] && !lists.count[2] && lists.ready());
    getStatus = -1;
    assert(!lists.startMuteList(0) && lists.ready() && !lists.task[0]);
    assert(!lists.stopMuteLists());
    for (unsigned i = 0; i < 4; ++i)
        assert(!lists.state[i] && !lists.task[i] && !lists.users[i]);
    // Completed tasks keep their last count until the next enumeration.
    assert(lists.count[1] == 224);
    lists.stop();
    lists.stop();
    assert(!lists.mainTask && steps[4] == 4 && closed[4]);
}
