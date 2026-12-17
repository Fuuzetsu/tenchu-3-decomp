#include "hosted_match.h"
#include "lobby_results.h"
#include <cassert>
#include <cstring>

static int status, token, opened, closed, updates, deletes, registrations, registrationError;
static int listens, retired, released, unregistered;
static unsigned ticks, expiredId, lastId;
static NetworkSessionId newId = {7, 41};

extern "C" unsigned short *copyMatchName(unsigned short *out, const unsigned short *in)
{
    unsigned short *p = out;
    while ((*p++ = *in++)) {}
    return out;
}

unsigned sessionMilliseconds() { return ticks; }
static int start(void **handle)
{
    assert(!*handle && opened == closed);
    ++opened;
    *handle = &token;
    return 0;
}
extern "C" int XOnlineMatchSessionCreate(unsigned used, unsigned freeSlots, unsigned privateUsed,
                                         unsigned privateFree, int count, MatchProperty *fields,
                                         void *event, void **handle)
{
    assert(!event && used == 0 && freeSlots == 1 && privateUsed == 0 && privateFree == 1);
    assert(count == 5 && fields == hostedMatch.properties);
    return start(handle);
}
extern "C" int XOnlineMatchSessionUpdate(NetworkSessionId id, unsigned, unsigned, unsigned,
                                         unsigned, int count, MatchProperty *fields, void *, void **handle)
{
    assert(id.low == newId.low && id.high == newId.high && count == 5);
    assert(fields == hostedMatch.properties);
    ++updates;
    return start(handle);
}
extern "C" int XOnlineMatchSessionDelete(NetworkSessionId id, void *, void **handle)
{
    assert(id.low == newId.low && id.high == newId.high);
    ++deletes;
    return start(handle);
}
extern "C" int XOnlineMatchSessionGetInfo(void *handle, NetworkSessionId *id, MatchKey *key)
{
    assert(handle == &token && key == &hostedMatch.key);
    *id = newId;
    return 0;
}
extern "C" int XOnlineTaskContinue(void *handle) { assert(handle == &token); return status; }
extern "C" int XOnlineTaskClose(void *handle)
{
    assert(handle == &token && opened == closed + 1);
    ++closed;
    return 0;
}
extern "C" int XNetRegisterKey(const NetworkSessionId *id, const MatchKey *key)
{
    assert(id == &hostedMatch.id && key == &hostedMatch.key);
    ++registrations;
    int error = registrationError;
    registrationError = 0;
    return error;
}
extern "C" int XNetUnregisterKey(const NetworkSessionId *id)
{
    ++unregistered;
    lastId = id->low;
    return 0;
}
extern "C" int XNetQosListen(const NetworkSessionId *id, void *data, unsigned size,
                            unsigned bandwidth, unsigned flags)
{
    assert(!data && !size);
    switch (flags) {
    case 13: ++listens; break;
    case 10: ++retired; break;
    case 16: ++released; expiredId = id->low; break;
    default: assert(false);
    }
    return 0;
}

static void properties(HostedMatch &host)
{
    unsigned ids[] = {1, 0x100002, 3, 4, 6};
    for (int i = 0; i < 5; ++i) {
        assert(host.properties[i].id == ids[i]);
        assert(!host.properties[i].changed);
    }
    unsigned short name[] = {'P', '1', 0};
    host.setMode(1);
    host.setName(name);
    host.setRankFilter(2);
    host.setRule(3);
    host.setRank(0x7fffffffffffffffLL);
    assert(host.properties[1].text == host.name && !std::memcmp(name, host.name, sizeof(name)));
    assert(host.properties[0].number == 1 && host.properties[2].number == 2);
    assert(host.properties[3].number == 3 && host.properties[4].number == 0x7fffffffffffffffLL);
    for (int i = 0; i < 5; ++i)
        assert(host.properties[i].changed);
    host.resetProperties();
    assert(!host.name[0] && host.properties[4].number == 0);
}

static void updateAndRetire(HostedMatch &host)
{
    assert(host.state == MatchClosed && host.update() < 0);
    host.publicFree = host.privateFree = 1;
    assert(!host.create() && host.state == MatchCreating);
    assert(!host.update() && host.pending);
    assert(!host.poll() && !updates);
    status = 1;
    assert(!host.poll() && updates == 1 && registrations == 1);
    assert(host.state == MatchUpdating && !host.pending && host.registered && host.listening);
    host.update();
    host.update();
    assert(!host.poll() && updates == 2 && !host.pending);
    assert(host.poll() == 1 && host.state == MatchOpen);
    ticks = 0xfffffff0;
    assert(!host.cancel() && deletes == 1 && retired == 1);
    assert(host.state == MatchDeleting && !host.listening && !host.registered);
    assert(host.poll() == 1 && host.state == MatchClosed && closed == opened);
    ticks += 14999;
    host.poll();
    assert(!released && host.retired.front());
    ++ticks;
    host.poll();
    assert(released == 1 && expiredId == 7 && unregistered == 1 && lastId == 7);
    assert(!host.retired.first && !host.retired.last);
}

static void olderSessions(HostedMatch &host)
{
    NetworkSessionId first = {4, 9}, second = {7, 40}, last = {99, 1};
    host.retired.add(&first, ticks);
    host.retired.add(&newId, ticks);
    host.retired.add(&second, ticks);
    host.retired.add(&last, ticks);
    host.retired.remove(&last);
    assert(host.retired.last->id.high == 40);
    registrationError = 0x2776;
    assert(!host.create());
    assert(host.poll() == 1 && registrations == 3 && host.registered && listens == 2);
    assert(released == 2 && expiredId == 4 && unregistered == 2);
    assert(host.retired.first == host.retired.last && host.retired.first->id.high == 40);
    host.retired.add(&newId, ticks);
    host.expire(1);
    assert(released == 4 && unregistered == 3 && !host.retired.front());
    status = -1;
    assert(host.poll() == -1 && host.state == MatchClosed);
    assert(!host.registered && !host.listening && released == 5 && unregistered == 4);
    assert(closed == opened);
}

int main()
{
    properties(hostedMatch);
    updateAndRetire(hostedMatch);
    olderSessions(hostedMatch);
    assert(!hostedMatch.create());
    assert(!hostedMatch.cancel() && hostedMatch.state == MatchClosed && deletes == 1);
    hostedMatch.clear();
    assert(opened == closed);
}
