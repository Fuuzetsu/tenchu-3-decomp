#pragma once

#include "hosted_match.h"

struct ProbeBatch {
    unsigned count, pending;
    ConnectionInfo replies[25];  // The game requests at most 25 targets.
};

struct MatchResult {
    unsigned length;
    NetworkSessionId id;
    NetworkAddress address;
    MatchKey key;
    unsigned publicUsed, publicFree, privateUsed, privateFree;
};

struct InvitedMatch {
    NetworkSessionId id;
    MatchKey key;
    NetworkAddress address;
    unsigned publicUsed, publicFree, privateUsed, privateFree;
    ConnectionInfo *quality;
};

struct MatchColumn {
    unsigned type, size;
};
extern const MatchColumn matchColumns[3];

template<class Record, int Capacity>
struct MatchList {
    Record entries[Capacity];
    unsigned count;
    MatchList();
    unsigned size();
    Record *at(unsigned index);
    void clear();
    void erase(unsigned index);
    void resize(unsigned length);
};

enum SearchStatus { SearchIdle, Searching, CheckingHosts, MeasuringQuality, SearchFinished };

template<class Record, int Capacity>
struct MatchSearch : MatchList<Record, Capacity> {
    NetworkAddress *addresses[Capacity];
    NetworkSessionId *ids[Capacity];
    MatchKey *keys[Capacity];
    ProbeBatch *checks;
    int state, result;
    void *handle;

    MatchSearch();
    ~MatchSearch();
    int measuring();
    void cancel();
    void release();
    int measure();
    int poll();
    int start(NetworkSessionId session);
    int start(long long mode, long long rule, long long access, long long minimum, long long maximum);
};

typedef MatchSearch<InvitedMatch, 1> InviteSearch;
typedef MatchSearch<LobbyResult, 25> PublicSearch;
extern InviteSearch inviteSearch;
extern PublicSearch publicSearch;

extern "C" {
unsigned __stdcall XOnlineMatchSearchGetBufferSize(unsigned limit, unsigned count,
                                                   const MatchColumn *columns);
int __stdcall XOnlineMatchSearch(int query, int limit, int count, MatchProperty *params,
                                unsigned size, void *event, void **handle);
int __stdcall XOnlineMatchSearchGetResults(void *handle, MatchResult ***entries, unsigned *count);
int __stdcall XOnlineMatchSearchParse(MatchResult *result, unsigned count,
                                      const MatchColumn *columns, void *out);
int __stdcall XNetQosLookup(unsigned count, NetworkAddress **addresses, NetworkSessionId **ids,
                           MatchKey **keys, unsigned extraCount, void *servers, void *services,
                           unsigned probes, unsigned bandwidth, unsigned flags, void *event,
                           ProbeBatch **checks);
int __stdcall XNetQosRelease(ProbeBatch *checks);
}
