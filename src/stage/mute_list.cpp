#include "lobby_results.h"

extern "C" {
int __stdcall XOnlineMutelistStartup(void *event, void **task);
int __stdcall XOnlineMutelistGet(unsigned port, unsigned limit, void *event, void **task,
                                 MutedUser *users, unsigned *count);
int __stdcall XOnlineMutelistAdd(unsigned port, SessionUser user);
int __stdcall XOnlineMutelistRemove(unsigned port, SessionUser user);
void *memmove(void *dest, const void *source, unsigned size);
}

OnlineTasks onlineTasks;

OnlineTasks::OnlineTasks()
{
    mainTask = 0;
    for (unsigned i = 0; i < 4; ++i) {
        state[i] = Idle;
        task[i] = 0;
        users[i] = 0;
        count[i] = 0;
    }
}

OnlineTasks::~OnlineTasks()
{
    stopMuteLists();
}

int OnlineTasks::start()
{
    int result = XOnlineMutelistStartup(0, &mainTask);
    if (result < 0)
        return result;
    return result;
}

int OnlineTasks::pump()
{
    for (unsigned port = 0; port < 4; ++port) {
        if (state[port] == Loading) {
            int status = XOnlineTaskContinue(task[port]);
            if (status != 0) {
                XOnlineTaskClose(task[port]);
                task[port] = 0;
                state[port] = Ready;
            }
        }
    }
    XOnlineTaskContinue(mainTask);
    return 0;
}

int OnlineTasks::stopMuteLists()
{
    for (unsigned i = 0; i < 4; ++i)
        stopMuteList(i);
    return 0;
}

void OnlineTasks::stop()
{
    if (mainTask) {
        while (XOnlineTaskContinue(mainTask) != 0x1500f2) {}
        XOnlineTaskClose(mainTask);
    }
    mainTask = 0;
}

int OnlineTasks::startMuteList(unsigned port)
{
    int result;
    users[port] = new MutedUser[Limit];
    if (!users[port])
        return 0x8007000e;

    result = XOnlineMutelistGet(port, Limit, 0, &task[port], users[port], &count[port]);
    if (result < 0)
        state[port] = Ready;
    else
        state[port] = Loading;
    return 0;
}

int OnlineTasks::stopMuteList(unsigned port)
{
    int result = 0;
    if (task[port]) {
        do {
            result = XOnlineTaskContinue(task[port]);
        } while (!result);
        XOnlineTaskClose(task[port]);
        task[port] = 0;
        count[port] = 0;
    }
    if (users[port]) {
        delete[] users[port];
        users[port] = 0;
    }
    state[port] = Idle;
    return result;
}

int OnlineTasks::mute(unsigned port, SessionUser user)
{
    if (state[port] != Ready)
        return 0x80004005;
    int result = XOnlineMutelistAdd(port, user);
    if (result >= 0 && !isMuted(port, user)) {
        // Make room for a batch of new entries when the list fills.
        if (count[port] == Limit) {
            memmove(users[port], users[port] + Discard, (Limit - Discard) * sizeof(MutedUser));
            count[port] -= Discard;
        }
        users[port][count[port]].user = user;
        ++count[port];
    }
    return result;
}

int OnlineTasks::unmute(unsigned port, SessionUser user)
{
    if (state[port] != Ready)
        return 0x80004005;
    int result = XOnlineMutelistRemove(port, user);
    if (result >= 0) {
        // The menu only offers this action for a user already in the list.
        unsigned index = findMuted(port, user);
        memmove(&users[port][index], &users[port][index + 1],
                (count[port] - index - 1) * sizeof(MutedUser));
        --count[port];
    }
    return result;
}

int OnlineTasks::isMuted(unsigned port, SessionUser user)
{
    return findMuted(port, user) != Limit;
}

int OnlineTasks::ready()
{
    for (unsigned i = 0; i < 4; ++i) {
        if (state[i] == Loading)
            return 0;
    }
    return 1;
}

unsigned OnlineTasks::findMuted(unsigned port, SessionUser user)
{
    for (unsigned i = 0; i < count[port]; ++i) {
        if (user.id == users[port][i].user.id &&
            (user.flags & 3) == (users[port][i].user.flags & 3))
            return i;
    }
    return Limit;
}
