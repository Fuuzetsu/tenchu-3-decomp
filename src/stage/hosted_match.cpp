#include "hosted_match.h"
#include "lobby_results.h"

extern "C" int memcmp(const void *first, const void *second, unsigned size);

enum MatchStatus {
    UnexpectedState = 0x8000ffff,
    NoMatchTask = 0x1500f0,
    RetryRegistration = 0x2776
};

HostedMatch::HostedMatch()
{
    state = MatchClosed;
    handle = 0;
    pending = 0;
    listening = 0;
    registered = 0;
    resetProperties();
}

HostedMatch::~HostedMatch()
{
    clear();
}

void HostedMatch::clear()
{
    close();
    listen(0, 1);
    expire(1);
    if (registered) {
        XNetUnregisterKey(&id);
        registered = 0;
    }
}

int HostedMatch::create()
{
    int status = XOnlineMatchSessionCreate(publicUsed, publicFree, privateUsed, privateFree,
                                            5, properties, 0, &handle);
    if (!status)
        state = MatchCreating;
    return status;
}

int HostedMatch::update()
{
    int status;
    switch (state) {
    case MatchClosed:
    case MatchDeleting:
        return UnexpectedState;
    case MatchCreating:
    case MatchUpdating:
        pending = 1;
        return 0;
    case MatchOpen:
        XOnlineTaskClose(handle);
        handle = 0;
        status = XOnlineMatchSessionUpdate(id, publicUsed, publicFree, privateUsed, privateFree,
                                            5, properties, 0, &handle);
        pending = 0;
        if (status >= 0)
            state = MatchUpdating;
        else
            close();
        return status;
    }
    return UnexpectedState;
}

int HostedMatch::cancel()
{
    int status = 0;
    switch (state) {
    case MatchCreating:
        close();
        break;
    case MatchUpdating:
        close();
        listen(0, 0);
        break;
    case MatchOpen:
        if (listening)
            listen(0, 0);
        else {
            int error = XNetUnregisterKey(&id);
        }
        registered = 0;
        close();
        status = XOnlineMatchSessionDelete(id, 0, &handle);
        if (status >= 0)
            state = MatchDeleting;
    }
    return status;
}

int HostedMatch::pollCreate()
{
    int status = XOnlineTaskContinue(handle);
    if (status) {
        if (status < 0) {
            close();
        } else {
            int result = XOnlineMatchSessionGetInfo(handle, &id, &key);
            state = MatchOpen;
            int error = XNetRegisterKey(&id, &key);
            if (error == RetryRegistration) {
                releaseOldest();
                error = XNetRegisterKey(&id, &key);
            }
            registered = error == 0;
            listen(1, 0);
            if (pending)
                status = update();
        }
    }
    return status;
}

int HostedMatch::pollUpdate()
{
    int status = XOnlineTaskContinue(handle);
    if (status) {
        if (status < 0)
            close();
        else {
            state = MatchOpen;
            if (pending)
                status = update();
        }
    }
    return status;
}

int HostedMatch::pollDelete()
{
    int status = XOnlineTaskContinue(handle);
    if (status)
        close();
    return status;
}

int HostedMatch::pollOpen()
{
    int status = XOnlineTaskContinue(handle);
    if (status < 0)
        close();
    return status;
}

int HostedMatch::poll()
{
    int status;
    expire(0);
    switch (state) {
    case MatchClosed:   status = NoMatchTask; break;
    case MatchCreating: status = pollCreate(); break;
    case MatchUpdating: status = pollUpdate(); break;
    case MatchDeleting: status = pollDelete(); break;
    case MatchOpen:     status = pollOpen(); break;
    default:            return UnexpectedState;
    }
    if (status < 0)
        clear();
    return status;
}

void HostedMatch::close()
{
    if (handle) {
        XOnlineTaskClose(handle);
        handle = 0;
        state = MatchClosed;
    }
    pending = 0;
}

void HostedMatch::expire(int all)
{
    const unsigned lifetime = 15000;
    RetiredSession *entry;
    while ((entry = retired.front()) != 0) {
        if (all || sessionMilliseconds() - entry->stopped >= lifetime)
            releaseOldest();
        else
            break;
    }
}

void HostedMatch::releaseOldest()
{
    RetiredSession *entry = retired.front();
    if (entry) {
        int error = XNetQosListen(&entry->id, 0, 0, 0, 16);
        if (!registered || memcmp(&entry->id, &id, sizeof(id))) {
            int result = XNetUnregisterKey(&entry->id);
        }
        retired.pop();
    }
}

void HostedMatch::listen(int enabled, unsigned bandwidth)
{
    if (enabled) {
        retired.remove(&id);
        int error = XNetQosListen(&id, probe.data(), probe.size(), bandwidth, 13);
        listening = 1;
    } else if (listening) {
        listening = 0;
        int result;
        if (bandwidth == 1)
            result = XNetQosListen(&id, 0, 0, 0, 16);
        else {
            retired.add(&id, sessionMilliseconds());
            result = XNetQosListen(&id, 0, 0, bandwidth, 10);
        }
    }
}
