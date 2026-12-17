#include "match_search.h"
#include "lobby_results.h"
#include "linkage.h"

extern "C" void *memcpy(void *out, const void *in, unsigned bytes);

template<class Record, int Capacity>
MatchList<Record, Capacity>::MatchList()
{
    count = 0;
}

template<class Record, int Capacity>
unsigned MatchList<Record, Capacity>::size()
{
    return count;
}

template<class Record, int Capacity>
Record *MatchList<Record, Capacity>::at(unsigned index)
{
    return &entries[index];
}

template<class Record, int Capacity>
void MatchList<Record, Capacity>::clear()
{
    count = 0;
}

template<class Record, int Capacity>
void MatchList<Record, Capacity>::erase(unsigned index)
{
    if (index < count) {
        --count;
        memcpy(&entries[index], &entries[index + 1], (count - index) * sizeof(Record));
    }
}

template<class Record, int Capacity>
void MatchList<Record, Capacity>::resize(unsigned length)
{
    count = length;
}

enum { InvalidSearchState = 0x8000ffff, ProbeFailure = 0x80004005 };

template<class Record, int Capacity>
MatchSearch<Record, Capacity>::MatchSearch()
{
    state = SearchIdle;
    result = 1;
    handle = 0;
    checks = 0;
}

template<class Record, int Capacity>
MatchSearch<Record, Capacity>::~MatchSearch()
{
    cancel();
}

template<class Record, int Capacity>
int MatchSearch<Record, Capacity>::measuring()
{
    return state == MeasuringQuality;
}

template<class Record, int Capacity>
void MatchSearch<Record, Capacity>::cancel()
{
    switch (state) {
    case Searching:
    case CheckingHosts:
    case MeasuringQuality:
    case SearchFinished:
        if (handle) {
            XOnlineTaskClose(handle);
            handle = 0;
        }
        release();
        state = SearchIdle;
        result = 1;
    }
}

template<class Record, int Capacity>
void MatchSearch<Record, Capacity>::release()
{
    if (checks) {
        XNetQosRelease(checks);
        checks = 0;
    }
    this->clear();
}

template<> int MatchSearch<InvitedMatch, 1>::start(NetworkSessionId session)
{
    const int procedure = 2;
    if (state == SearchFinished) {
        release();
        state = SearchIdle;
    }
    if (state != SearchIdle)
        return InvalidSearchState;
    MatchProperty params[1] = {{0}};
    params[0].id = 0;
    params[0].session = session;
    unsigned bytes = XOnlineMatchSearchGetBufferSize(1, 0, 0);
    int hr = XOnlineMatchSearch(procedure, 1, 1, params, bytes, 0, &handle);
    if (hr >= 0)
        state = Searching;
    return hr;
}

template<> int MatchSearch<LobbyResult, 25>::start(long long mode, long long rule, long long access,
                        long long minimum, long long maximum)
{
    const int procedure = 3;
    if (state == SearchFinished) {
        release();
        state = SearchIdle;
    }
    if (state != SearchIdle)
        return InvalidSearchState;
    MatchProperty params[5] = {0};
    params[0].id = 0;
    params[0].number = mode;
    params[1].id = 0;
    params[1].number = rule;
    params[2].id = 0;
    params[2].number = access;
    params[3].id = minimum == 0x7fffffffffffffffLL ? 0xf00000 : 0;
    params[3].number = minimum;
    params[4].id = maximum == 0x7fffffffffffffffLL ? 0xf00000 : 0;
    params[4].number = maximum;
    unsigned bytes = XOnlineMatchSearchGetBufferSize(25, 3, matchColumns);
    int hr = XOnlineMatchSearch(procedure, 25, 5, params, bytes, 0, &handle);
    if (hr >= 0)
        state = Searching;
    return hr;
}

template<class Record, int Capacity>
int MatchSearch<Record, Capacity>::measure()
{
    if (state != SearchFinished)
        return InvalidSearchState;
    if (checks) {
        XNetQosRelease(checks);
        checks = 0;
    }
    unsigned total = this->size();
    if (total) {
        for (unsigned i = 0; i < total; ++i) {
            this->at(i)->quality = 0;
            addresses[i] = &this->at(i)->address;
            ids[i] = &this->at(i)->id;
            keys[i] = &this->at(i)->key;
        }
        int error = XNetQosLookup(total, addresses, ids, keys, 0, 0, 0, 8, 64000, 0, 0, &checks);
        if (!error)
            state = MeasuringQuality;
        else
            return ProbeFailure;
    }
    return 0;
}

template struct MatchList<InvitedMatch, 1>;
template struct MatchList<LobbyResult, 25>;

// Only the public query parses the three additional title fields.
template<> int MatchSearch<InvitedMatch, 1>::poll()
{
#include "poll_match_search.inl"
}

template<> int MatchSearch<LobbyResult, 25>::poll()
{
#define PUBLIC_SEARCH
#include "poll_match_search.inl"
#undef PUBLIC_SEARCH
}

template void MatchSearch<InvitedMatch, 1>::cancel();
template void MatchSearch<LobbyResult, 25>::cancel();
template void MatchSearch<InvitedMatch, 1>::release();
template void MatchSearch<LobbyResult, 25>::release();
template int MatchSearch<InvitedMatch, 1>::measure();
template int MatchSearch<LobbyResult, 25>::measure();
template int MatchSearch<InvitedMatch, 1>::measuring();
template int MatchSearch<LobbyResult, 25>::measuring();

DATA_SECTION PublicSearch publicSearch;
DATA_SECTION InviteSearch inviteSearch;
DATA_SECTION const MatchColumn matchColumns[3] = {{0, 8}, {0x100000, 34}, {0, 8}};
