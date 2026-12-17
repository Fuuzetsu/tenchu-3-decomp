#include "session_join.h"
#include "session_frames.h"
#include "controller.h"
#include "character.h"
#include "multiplayer_menu.h"
#include "save.h"
#include "linkage.h"

extern "C" char *strcpy(char *dest, const char *src);

DATA_SECTION SessionAccount localAccount = {};
DATA_SECTION int sessionMode = 0;
DATA_SECTION char hostName[16] = {};
DATA_SECTION unsigned short onlineSkills[2] = {};
DATA_SECTION signed char savedStealthKills = 0;

int sendJoinRequest()
{
    SessionPacket packet(JoinRequest);
    JoinMessage *request = (JoinMessage *)packet.data();
    strcpy(request->name, localAccount.name);
    request->user = localAccount.user;
    request->rank = lobbyStats[LocalPlayerStats].rank();
    request->points = (int)lobbyStats[LocalPlayerStats].points();
    sessionQuality = connectionQuality(0);
    request->quality = sessionQuality;
    for (int i = 0; i < 8; ++i)
        request->controls[i] = gameSave.data.controls[playerPort[0]][i];
    sendSessionPacket(&packet, 0);
    return 1;
}

int cancelJoin()
{
    SessionPacket packet(CancelJoin);
    sendSessionPacket(&packet, 0);
    return 1;
}

int sendJoinReply(int accepted, int mode)
{
    int sent;
    if (accepted) {
        long long counter;
        SessionPacket packet(JoinAccepted);
        JoinReply *accept = (JoinReply *)packet.data();
        strcpy(accept->name, localAccount.name);
        accept->user = localAccount.user;
        accept->mode = mode;
        accept->characterFlags = progress.flags[1];
        accept->rosterMask = progress.unlocks;
        for (int i = 0; i < 6; ++i)
            accept->stageRanks[i] = progress.extra[i].rank[0];
        onlineSkills[0] = accept->skills[0] = savedSkills(0);
        onlineSkills[1] = accept->skills[1] = savedSkills(1);
        accept->stealthKills = gameSave.data.settings[0];

        sessionCharacterFlags = progress.flags[1];
        sessionRosterMask = progress.unlocks;
        for (int j = 0; j < 6; ++j)
            sessionStageRanks[j] = progress.extra[j].rank[0];
        QueryPerformanceCounter(&counter);
        sessionSeed = (unsigned)counter;
        accept->seed = sessionSeed;
        sent = sendSessionPacket(&packet, 0);
    } else {
        SessionPacket declined(JoinDeclined);
        sent = sendSessionPacket(&declined, 0);
    }
    return 1;
}

int receiveJoinReply(JoinReply reply, SessionAddress *sender)
{
    strcpy(hostName, reply.name);
    peerUser = reply.user;
    sessionMode = reply.mode;
    sessionCharacterFlags = reply.characterFlags;
    sessionRosterMask = reply.rosterMask;
    for (int i = 0; i < 6; ++i)
        sessionStageRanks[i] = reply.stageRanks[i];
    onlineSkills[0] = reply.skills[0];
    onlineSkills[1] = reply.skills[1];
    savedStealthKills = gameSave.data.settings[0];
    gameSave.data.settings[0] = reply.stealthKills;
    sessionSeed = reply.seed;
    return 1;
}
