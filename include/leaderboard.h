#pragma once

#include "lobby_results.h"

struct RankedPlayer {
    SessionUser user;
    char name[16];
    unsigned reserved[4];
};

struct Leaderboard : Task {
    int *result;
    int phase, timer, retries, unknown30;
    int nearbyStart, topStart, nearbyIndex, topIndex, nearbyTotal, topTotal;
    void *handle;
    int nearbyCount;
    RankedPlayer nearby[51];
    LobbyAttribute nearbyFields[51 * 9];
    unsigned char buffer[3366];
    int topCount;
    // The service fills 50 records. The name search also probes slot
    // 50, which overlaps the start of the attribute storage.
    union {
        RankedPlayer top[51];
        struct {
            unsigned char topStorage[50 * sizeof(RankedPlayer) + 4];
            LobbyAttribute topFields[50 * 9];
        };
    };
    SpritePacket sprites[340];
    int count, reserved;
};

extern int leaderboardActive;
extern unsigned short leaderboardColumns[9];
extern SpriteLayout lobbyArt[41];

Leaderboard *openLeaderboard(int *result);
void updateLeaderboard(void *data);

extern "C" {
int __stdcall XOnlineStatLeaderEnumerate(SessionUser *user, int first, int count, int board,
                                        int columns, unsigned short *ids, void *event, void **handle);
int __stdcall XOnlineStatLeaderEnumerateGetResults(void *handle, int capacity, RankedPlayer *players,
                                                   int fieldCount, LobbyAttribute *fields, int *total,
                                                   int *returned, int bytes, void *buffer);
}
