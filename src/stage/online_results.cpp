#include "match_banner.h"
#include "audio.h"
#include "debug_text.h"
#include "enemy.h"
#include "fade.h"
#include "lobby_results.h"
#include "mission.h"
#include "packet_api.h"
#include "screen.h"
#include "stage_hud.h"

extern "C" int abs(int value);
extern "C" int sprintf(char *out, const char *format, ...);

enum ResultSignal { PlayAgainSignal = 8, QuitSignal = 16, FinishSignal = 32 };

#define SET_SHADE()                                  \
    current->shade.corners[0].x = 0x6c00;             \
    current->shade.corners[1].x = 0x9400;             \
    current->shade.corners[0].y = 0x7900;             \
    current->shade.corners[1].y = 0x8900;             \
    current->shade.corners[0].z = 0xfff000;           \
    current->shade.rgba = 0x30000000;                 \
    current->shade.flags = EnableBlend

#define SET_CURSOR(side, left, right)                 \
    current->cursor[side].corners[0].x = left;        \
    current->cursor[side].corners[1].x = right;       \
    current->cursor[side].corners[0].y = 0x8330;      \
    current->cursor[side].corners[1].y = 0x83f0;      \
    current->cursor[side].corners[0].z = 0xfff000;    \
    current->cursor[side].rgba = 0x80800000;          \
    current->cursor[side].flags = EnableBlend

#define RESET_CHOICES()                                \
    current->phase = 0;                                \
    current->remoteChoice = 0;                         \
    current->choice = 0;                               \
    current->remoteConfirmed = 0;                      \
    current->confirmed = 0;                            \
    current->unknown354 = 0;                           \
    current->remotePulse = 0;                          \
    current->pulse = 0;                                \
    receiveMenuCursor(0);                              \
    clearSessionSignal(PlayAgainSignal);               \
    clearSessionSignal(QuitSignal);                    \
    clearSessionSignal(FinishSignal)

void initOnlineResults(void *data)
{
    OnlineMatchPanel *current = (OnlineMatchPanel *)data;
    int i;
    switch (current->phase) {
    case 0:
        finishFade(FromBlack);
        SET_SHADE();
        for (i = 0; i < 4; ++i)
            buildSprite(&current->labels[i], &onlineVersusArt[i + 2]);
        SET_CURSOR(0, 0x7080, 0x7b80);
        SET_CURSOR(1, 0x8480, 0x8fa0);
        ++current->phase;
    case 1:
        RESET_CHOICES();
        undoProvisionalLoss();
        updateLobbyPoints();
        hideOverlay = 1;
        setActorSuspension(1);
        current->update = updateOnlineResults;
        current->alternate = drawOnlineResults;
        break;
    }
}

#define PRINT_STAT(x, y, field)                              \
    points = (int)(field);                                    \
    if (points > 999999)                                      \
        points = 999999;                                      \
    sprintf(debugText, "%d", points);                         \
    drawTextAtDepth(x, y, 0xffff10, debugText, 3, 0x60606060)

#define PRINT_STREAK(side, x, slot)                                 \
    sprintf(debugText, "%d", lobbyStats[side].winStreak());           \
    drawTextAtDepth(x, 99, 0xffff10, debugText, 3, 0x60606060);       \
    current->labels[slot].rgba = 0x80808080

void drawOnlineResults(void *data)
{
    OnlineMatchPanel *current = (OnlineMatchPanel *)data;
    int i;
    SpritePacket *label;
    int points;
    if (stageSignals & 2) {
        destroyTask(current);
        return;
    }
    setTextMode(0);
    PRINT_STAT(210, 59, lobbyStats[LocalPlayerStats].wins());
    PRINT_STAT(210, 79, lobbyStats[LocalPlayerStats].losses());
    PRINT_STAT(532, 59, lobbyStats[RemotePlayerStats].wins());
    PRINT_STAT(532, 79, lobbyStats[RemotePlayerStats].losses());
    // The streak text follows the winner, the highlighted sprite follows the host.
    switch (versusRecord.winner) {
    case HostWin:
        if (isSessionHost()) {
            PRINT_STREAK(LocalPlayerStats, 210, 1);
        } else {
            PRINT_STREAK(RemotePlayerStats, 532, 2);
        }
        break;
    case GuestWin:
        if (isSessionHost()) {
            PRINT_STREAK(RemotePlayerStats, 532, 1);
        } else {
            PRINT_STREAK(LocalPlayerStats, 210, 2);
        }
        break;
    }
    PRINT_STAT(210, 119, lobbyStats[LocalPlayerStats].points());
    PRINT_STAT(532, 119, lobbyStats[RemotePlayerStats].points());
    label = &current->labels[4];
    buildSprite(label, &onlineVersusArt[lobbyStats[LocalPlayerStats].rank() + 6]);
    label->corners[0].x += 210 << 4;
    label->corners[1].x += 210 << 4;
    label->corners[0].y += 139 << 4;
    label->corners[1].y += 139 << 4;
    label = &current->labels[5];
    buildSprite(label, &onlineVersusArt[lobbyStats[RemotePlayerStats].rank() + 6]);
    label->corners[0].x += 532 << 4;
    label->corners[1].x += 532 << 4;
    label->corners[0].y += 139 << 4;
    label->corners[1].y += 139 << 4;
    if (isSessionHost()) {
        drawSessionName(50, 64, 0xffff10, 0, 0x80326480, 1);
        drawSessionName(344, 64, 0xffff10, 0, 0x80326480, 0);
    } else {
        drawSessionName(50, 64, 0xffff10, 0, 0x80326480, 0);
        drawSessionName(344, 64, 0xffff10, 0, 0x80326480, 1);
    }
    packetCursor = setPacketTexture(packetCursor, current->labels[0].texture);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = submitRectangle(packetCursor, &current->shade);
    for (i = 0; i < 6; ++i)
        packetCursor = submitSprite(packetCursor, &current->labels[i]);
    packetCursor = submitRectangle(packetCursor, &current->cursor[0]);
    packetCursor = submitRectangle(packetCursor, &current->cursor[1]);
}

void drawOnlineMissionVerdict(void *data)
{
    OnlineMatchPanel *current = (OnlineMatchPanel *)data;
    int i;
    if (stageSignals & 2) {
        destroyTask(current);
        return;
    }
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = setPacketTexture(packetCursor, current->labels[0].texture);
    packetCursor = submitRectangle(packetCursor, &current->shade);
    packetCursor = submitSprite(packetCursor, &current->labels[0]);
    packetCursor = submitSprite(packetCursor, &current->labels[1]);
    if (current->phase >= 1) {
        packetCursor = setPacketTexture(packetCursor, current->labels[2].texture);
        packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
        packetCursor = submitRectangle(packetCursor, &current->shade);
        for (i = 0; i < 3; ++i)
            packetCursor = submitSprite(packetCursor, &current->labels[i + 2]);
    }
    packetCursor = submitRectangle(packetCursor, &current->cursor[0]);
    packetCursor = submitRectangle(packetCursor, &current->cursor[1]);
}

#define LOCK_CHOICE()                                             \
    playChannelEffect(39, 1, 0x3fff, 0x3fff);                       \
    current->confirmed = 1;                                        \
    if (!current->choice) {                                        \
        queueSessionSignal(PlayAgainSignal);                       \
    } else {                                                       \
        queueSessionSignal(QuitSignal);                            \
        queueSessionSignal(FinishSignal);                          \
    }

#define PULSE_CURSOR(side, locked, intensity)                                          \
    if (!current->locked) {                                                           \
        current->cursor[side].rgba = (current->cursor[side].rgba & 0xffffff) |         \
                                     (unsigned(abs(current->intensity)) << 24);         \
        current->intensity -= 2;                                                      \
        if (current->intensity < 16 && current->intensity > 0)                         \
            current->intensity *= -1;                                                 \
        else if (current->intensity < -128)                                            \
            current->intensity = 128;                                                 \
    } else {                                                                          \
        current->cursor[side].rgba = 0x80800000;                                       \
    }

#define CHOICE_PHASE 0
#include "online_choice.inl"
#undef CHOICE_PHASE

#define CHOICE_PHASE 2
#define MISSION_RESULTS
#include "online_choice.inl"
