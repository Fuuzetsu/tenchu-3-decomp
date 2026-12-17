#pragma once

#include "voice_chat.h"

struct MatchKey {
    unsigned char bytes[16];
};

struct MatchProperty {
    unsigned id, changed;
    union {
        long long number;
        unsigned short *text;
    };
};

struct RetiredSession {
    NetworkSessionId id;
    unsigned stopped;
    RetiredSession *next;
};

struct RetiredSessions {
    RetiredSession *first, *last;

    RetiredSessions();
    RetiredSession *front();
    void add(const NetworkSessionId *id, unsigned now);
    void remove(const NetworkSessionId *id);
    void pop();
};

struct MatchProbe {
    unsigned short bytes;
    void *payload;
    MatchProbe();
    unsigned short size();
    void *data();
};

enum MatchState { MatchClosed, MatchCreating, MatchUpdating, MatchDeleting, MatchOpen };

struct HostedMatch {
    unsigned publicUsed, publicFree, privateUsed, privateFree;
    MatchKey key;
    NetworkSessionId id;
    MatchProperty properties[5];
    unsigned short name[18];
    RetiredSessions retired;
    int listening;
    MatchProbe probe;
    void *handle;
    int state, registered, pending;

    HostedMatch();
    ~HostedMatch();
    void clear();
    int create();
    int update();
    int cancel();
    int pollCreate();
    int pollUpdate();
    int pollDelete();
    int pollOpen();
    int poll();
    void close();
    void expire(int all);
    void releaseOldest();
    void listen(int enabled, unsigned bandwidth);
    void resetProperties();
    void setMode(long long mode);
    void setName(const unsigned short *text);
    void setRankFilter(long long filter);
    void setRule(long long rule);
    void setRank(long long rank);
};

extern HostedMatch hostedMatch;

extern "C" {
int __stdcall XOnlineMatchSessionCreate(unsigned publicUsed, unsigned publicFree,
                                        unsigned privateUsed, unsigned privateFree,
                                        int count, MatchProperty *properties, void *event, void **handle);
int __stdcall XOnlineMatchSessionUpdate(NetworkSessionId session, unsigned publicUsed,
                                        unsigned publicFree, unsigned privateUsed, unsigned privateFree,
                                        int count, MatchProperty *properties, void *event, void **handle);
int __stdcall XOnlineMatchSessionGetInfo(void *handle, NetworkSessionId *id, MatchKey *key);
int __stdcall XOnlineMatchSessionDelete(NetworkSessionId session, void *event, void **handle);
int __stdcall XNetRegisterKey(const NetworkSessionId *id, const MatchKey *key);
int __stdcall XNetUnregisterKey(const NetworkSessionId *id);
int __stdcall XNetQosListen(const NetworkSessionId *id, void *data, unsigned size,
                          unsigned bandwidth, unsigned flags);
}
