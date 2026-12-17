#include "match_search.h"
#include "lobby_results.h"
#include <cassert>
#include <cstring>

static MatchResult rows[25];
static MatchResult *matches[25];
static ProbeBatch batch;
static unsigned length, expected, releases, closes, probes;
static int token, status, error, lookup;
static const long long unrestricted = 0x7fffffffffffffffLL;
static NetworkSessionId invited = {22, 9};
static long long minimum, maximum;

extern "C" unsigned XOnlineMatchSearchGetBufferSize(unsigned limit, unsigned count,
                                                    const MatchColumn *columns)
{
    if (limit == 25) {
        assert(count == 3 && columns == matchColumns);
        assert(columns[0].size == 8 && columns[1].size == 34 && columns[2].size == 8);
        assert(columns[1].type == 0x100000);
    } else
        assert(limit == 1 && !count && !columns);
    return limit * 200;
}

extern "C" int XOnlineMatchSearch(int query, int limit, int count, MatchProperty *params,
                                 unsigned bytes, void *event, void **handle)
{
    assert(bytes == unsigned(limit * 200) && !event && !*handle);
    if (query == 2) {
        assert(limit == 1 && count == 1 && !params[0].id);
        assert(params[0].session.low == 22 && params[0].session.high == 9);
    } else {
        assert(query == 3 && limit == 25 && count == 5);
        assert(params[0].number == 1 && params[1].number == 2 && params[2].number == 3);
        assert(params[3].number == minimum && params[4].number == maximum);
        assert(params[3].id == (minimum == unrestricted ? 0xf00000 : 0));
        assert(params[4].id == (maximum == unrestricted ? 0xf00000 : 0));
    }
    for (int i = 0; i < count; ++i)
        assert(!params[i].changed);
    if (!error)
        *handle = &token;
    return error;
}
extern "C" int XOnlineMatchSearchGetResults(void *handle, MatchResult ***out, unsigned *count)
{
    assert(handle == &token);
    *out = matches;
    *count = length;
    return error;
}
extern "C" int XOnlineMatchSearchParse(MatchResult *row, unsigned count,
                                       const MatchColumn *columns, void *out)
{
    assert(count == 3 && columns == matchColumns);
    LobbyResult *entry = (LobbyResult *)out;
    entry->mode = 1;
    entry->name[0] = 'A' + (row - rows);
    entry->rank = row - rows;
    return 0;
}
extern "C" int XOnlineTaskContinue(void *handle) { assert(handle == &token); return status; }
extern "C" int XOnlineTaskClose(void *handle) { assert(handle == &token); ++closes; return 0; }
extern "C" int XNetQosLookup(unsigned count, NetworkAddress **addresses, NetworkSessionId **ids,
                             MatchKey **keys, unsigned extra, void *servers, void *services,
                             unsigned samples, unsigned bandwidth, unsigned flags, void *event,
                             ProbeBatch **checks)
{
    assert(count == expected && !extra && !servers && !services && !event && !flags);
    assert(bandwidth == 64000 && samples == probes);
    batch = {};
    batch.count = count;
    batch.pending = count;
    for (unsigned i = 0; i < count; ++i) {
        NetworkSessionId id;
        std::memcpy(&id, ids[i], sizeof(id));
        assert(id.low == addresses[i]->bytes[0] && id.low == keys[i]->bytes[0]);
        batch.replies[i].sent = batch.replies[i].received = 8;
        batch.replies[i].medianDelay = 30;
        batch.replies[i].upstream = batch.replies[i].downstream = 200000;
    }
    if (!lookup)
        *checks = &batch;
    return lookup;
}
extern "C" int XNetQosRelease(ProbeBatch *data)
{
    assert(data == &batch);
    ++releases;
    return 0;
}

static void byId()
{
    InviteSearch &search = inviteSearch;
    length = expected = 1;
    assert(!search.start(invited) && search.state == Searching);
    assert(search.start(invited) < 0);
    assert(search.measure() < 0 && !search.poll());
    status = 1;
    assert(search.poll() == 0 && search.state == CheckingHosts && closes == 1);
    assert(!search.poll() && search.size() == 1);
    batch.pending = 0;
    batch.replies[0].flags = 2;
    assert(search.poll() == 1 && search.state == SearchFinished);
    assert(search.at(0)->quality == &batch.replies[0]);
    assert(search.at(0)->id.low == 1 && search.at(0)->publicFree == 1);
    probes = 8;
    assert(!search.measure() && search.measuring() && !search.at(0)->quality);
    batch.replies[0].flags = 1;
    assert(!search.poll() && search.at(0)->quality == &batch.replies[0]);
    batch.pending = 0;
    assert(search.poll() == 1 && !search.measuring());
    search.cancel();
    assert(!search.size() && !search.poll() && releases == 2);
}

static void browser()
{
    PublicSearch &search = publicSearch;
    probes = 0;
    length = expected = 3;
    minimum = 1;
    maximum = unrestricted;
    assert(!search.start(1, 2, 3, minimum, maximum));
    assert(!search.poll() && closes == 2 && search.size() == 3);
    batch.replies[0].flags = 2;
    batch.replies[1].flags = 6;
    batch.replies[2].flags = 2;
    batch.pending = 0;
    assert(search.poll() == 1 && search.size() == 2);
    assert(search.at(0)->id.low == 1 && search.at(1)->id.low == 3);
    assert(search.at(1)->rank == 2 && search.at(1)->name[0] == 'C');
    assert(search.at(1)->quality == &batch.replies[2]);
    assert(connectionQuality(search.at(1)) == 0);
    expected = 2;
    probes = 8;
    assert(!search.measure() && search.measuring());
    batch.pending = 1;
    batch.replies[1].flags = 1;
    assert(!search.poll() && !search.at(0)->quality && search.at(1)->quality == &batch.replies[1]);
    batch.pending = 0;
    assert(search.poll() == 1);

    minimum = unrestricted;
    length = expected = 25;
    probes = 0;
    assert(!search.start(1, 2, 3, minimum, maximum) && !search.size());
    assert(!search.poll() && search.size() == 25);
    for (unsigned i = 0; i < 25; ++i)
        batch.replies[i].flags = 2;
    batch.pending = 0;
    assert(search.poll() == 1 && search.at(24)->quality == &batch.replies[24]);
    lookup = -1;
    probes = 8;
    assert(search.measure() < 0 && !search.measuring());
    lookup = 0;
    search.cancel();
}

static void errors()
{
    minimum = maximum = 4;
    error = -1;
    assert(publicSearch.start(1, 2, 3, minimum, maximum) < 0 && publicSearch.state == SearchIdle);
    error = 0;
    assert(!inviteSearch.start(invited));
    status = -2;
    assert(inviteSearch.poll() == -2 && inviteSearch.poll() == -2);
    assert(!inviteSearch.start(invited));
    status = 1;
    length = 0;
    assert(!inviteSearch.poll() && inviteSearch.poll() == 1 && !inviteSearch.size());
    inviteSearch.cancel();
    assert(!inviteSearch.start(invited));
    inviteSearch.cancel();
    assert(!inviteSearch.handle && closes == 6);
}

int main()
{
    for (unsigned i = 0; i < 25; ++i) {
        rows[i].id.low = rows[i].address.bytes[0] = rows[i].key.bytes[0] = i + 1;
        rows[i].publicFree = 1;
        matches[i] = &rows[i];
    }
    byId();
    browser();
    errors();
}
