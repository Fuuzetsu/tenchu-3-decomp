#pragma once

#include "session_join.h"
#include "lobby_display.h"

enum VersusWinner { MatchDraw, HostWin, GuestWin };

extern int provisionalLoss, provisionalPoints, provisionalDefeats;
void updateLobbyStreaks(int winner);
void updateLobbyPoints();
void applyProvisionalLoss();
void undoProvisionalLoss();
int sendLobbyUpdate();

struct StatRequest {
    SessionUser user;
    int board, count;
    LobbyAttribute *fields;
};

typedef LobbyPanelTask LobbyUpdateTask;

extern StatRequest statRequests[2];
extern LobbyAttribute rankingFields[2], rankingScore;
extern int updatingLobby;

extern "C" {
int __stdcall XOnlineTaskContinue(void *handle);
int __stdcall XOnlineTaskClose(void *handle);
int __stdcall XOnlineStatWrite(int count, StatRequest *requests, void *event, void **handle);
int __stdcall XOnlineStatRead(int count, StatRequest *requests, void *event, void **handle);
int __stdcall XOnlineStatReadGetResult(void *handle, int count, StatRequest *requests,
                                      void *data, void *size);
int __stdcall XOnlineStatReset(SessionUser user, int board, void *event, void **handle);
}

LobbyUpdateTask *beginLobbyUpdate(int broadcast);
void runLobbyUpdate(void *data);
