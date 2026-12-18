#include "match_banner.h"
#include "audio.h"
#include "debug_text.h"
#include "enemy.h"
#include "fade.h"
#include "linkage.h"
#include "message_window.h"
#include "mission.h"
#include "packet_api.h"
#include "resource.h"
#include "screen.h"
#include "stage_hud.h"

extern "C" int sprintf(char *out, const char *format, ...);

DATA_SECTION MessageWindow *matchPrompt = 0;
DATA_SECTION int matchPromptReady = 0;

void initVersusResults(void *data)
{
    MatchBanner *banner = (MatchBanner *)data;
    int slot;
    switch (banner->phase) {
    case 0:
        finishFade(FromBlack);
        banner->shade.corners[0].x = 0x6c00;
        banner->shade.corners[1].x = 0x9400;
        banner->shade.corners[0].y = 0x7900;
        banner->shade.corners[1].y = 0x8900;
        banner->shade.corners[0].z = 0xfff000;
        banner->shade.rgba = 0x30000000;
        banner->shade.flags = EnableBlend;
        for (slot = 0; slot < 4; ++slot) {
            buildSprite(&banner->labels[slot], &versusBannerArt[slot + 4]);
            prepareSprite(&banner->labels[slot], 2);
        }
        ++banner->phase;
    case 1:
        banner->phase = 0;
        hideOverlay = 1;
        setActorSuspension(1);
        if (onlineSessionActive()) {
            banner->update = updateOnlineResults;
            banner->alternate = drawOnlineResults;
        } else {
            banner->update = updateVersusResults;
            banner->alternate = drawVersusResults;
        }
        break;
    }
}

void updateVersusResults(void *data)
{
    MatchBanner *banner = (MatchBanner *)data;
    unsigned accept;
    unsigned keys = pressedButtons[0] | pressedButtons[1];
    if (stageSignals & 2) {
        destroyTask(banner);
        return;
    }
    switch (banner->phase) {
    case 0:
        accept = ButtonA;
        if (keys & accept)
            *banner->result = 1;
        if (keys & ButtonB)
            *banner->result = 2;
        if ((keys & ButtonY) && !*banner->result) {
            WindowLayout window;
            window.type = 0;
            window.x = 48;
            window.y = 184;
            window.width = 544;
            window.height = 112;
            window.depth = 0x4ffffff;
            matchPromptReady = 0;
            matchPrompt = openMessageWindow<ExitPrompt>(&window, &matchPromptReady);
            banner->phase = 10;
            break;
        }
        if (*banner->result) {
            gameFlags |= 0x1000000;
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            ++banner->phase;
        }
        break;
    case 1:
        hideOverlay = 0;
        setActorSuspension(0);
        finishFade(ToBlack);
        destroyTask(banner);
        return;
#define RETURN_TO_CHOICES 0
#include "match_prompt.inl"
    }
    drawVersusResults(data);
}

void drawVersusResults(void *data)
{
    MatchBanner *banner = (MatchBanner *)data;
    int slot;
    if (stageSignals & 2) {
        destroyTask(banner);
        return;
    }
    setTextMode(0);
    sprintf(debugText, "%2d", versusRecord.firstWins);
    drawColoredText(205, 59, debugText, 3, 0x60606060);
    sprintf(debugText, "%2d", versusRecord.secondWins);
    drawColoredText(566, 59, debugText, 3, 0x60606060);
    sprintf(debugText, "%2d", versusRecord.secondWins);
    drawColoredText(205, 79, debugText, 3, 0x60606060);
    sprintf(debugText, "%2d", versusRecord.firstWins);
    drawColoredText(566, 79, debugText, 3, 0x60606060);
    sprintf(debugText, "%2d", versusRecord.streak);
    switch (versusRecord.winner) {
    case 1:
        drawColoredText(205, 99, debugText, 3, 0x60606060);
        banner->labels[1].rgba = 0x80808080;
        break;
    case 2:
        drawColoredText(566, 99, debugText, 3, 0x60606060);
        banner->labels[2].rgba = 0x80808080;
        break;
    }
    prepareResource(29);
    selectPacketLayer(versusLayer, 1);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, banner->labels[0].texture);
    packetCursor = passPacket(packetCursor, 0);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = submitRectangle(packetCursor, &banner->shade);
    for (slot = 0; slot < 4; ++slot)
        packetCursor = submitSprite(packetCursor, &banner->labels[slot]);
    packetCursor = packetState(packetCursor, 1);
}

void updateMissionVerdict(void *data)
{
    MatchBanner *banner = (MatchBanner *)data;
    SpritePacket *label;
    unsigned choose;
    unsigned keys = pressedButtons[0] | pressedButtons[1];
    if (stageSignals & 2) {
        destroyTask(banner);
        return;
    }
    switch (banner->phase) {
    case 0:
        finishFade(FromBlack);
        banner->shade.corners[0].x = 0x6c00;
        banner->shade.corners[1].x = 0x9400;
        banner->shade.corners[0].y = 0x7900;
        banner->shade.corners[1].y = 0x8900;
        banner->shade.corners[0].z = 0xfff000;
        banner->shade.rgba = 0x30000000;
        banner->shade.flags = EnableBlend;
        label = &banner->labels[2];
        buildSprite(label, &versusBannerArt[7]);
        prepareSprite(label, 2);
        hideOverlay = 1;
        setActorSuspension(1);
        banner->frames = 24;
        ++banner->phase;
        changeGameMode(11);
        banner->alternate = drawMissionVerdict;
        break;
    case 1:
        if (banner->frames > 0)
            --banner->frames;
        else
            ++banner->phase;
        break;
    case 2:
        choose = ButtonA;
        if (keys & choose)
            *banner->result = 1;
        if (keys & ButtonB)
            *banner->result = 2;
        if ((keys & ButtonY) && !*banner->result) {
            WindowLayout window;
            window.type = 0;
            window.x = 48;
            window.y = 184;
            window.width = 544;
            window.height = 112;
            window.depth = 0x4ffffff;
            matchPromptReady = 0;
            matchPrompt = openMessageWindow<ExitPrompt>(&window, &matchPromptReady);
            banner->phase = 10;
            break;
        }
        if (*banner->result) {
            gameFlags |= 0x1000000;
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            hideOverlay = 0;
            setActorSuspension(0);
            finishFade(ToBlack);
            destroyTask(banner);
            return;
        }
        break;
#define RETURN_TO_CHOICES 2
#include "match_prompt.inl"
    }
    label = &banner->labels[0];
    buildSprite(label, &missionArt[banner->verdict + 1]);
    label->corners[0].x -= (banner->frames * 32) << 4;
    label->corners[1].x -= (banner->frames * 32) << 4;
    prepareSprite(label, 2);
    label = &banner->labels[1];
    buildSprite(label, &missionArt[banner->verdict + 2]);
    label->corners[0].x += (banner->frames * 32) << 4;
    label->corners[1].x += (banner->frames * 32) << 4;
    prepareSprite(label, 2);
    drawMissionVerdict(data);
}

void drawMissionVerdict(void *data)
{
    MatchBanner *banner = (MatchBanner *)data;
    if (stageSignals & 2) {
        destroyTask(banner);
        return;
    }
    prepareResource(29);
    selectPacketLayer(missionLayer, 1);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, banner->labels[0].texture);
    packetCursor = passPacket(packetCursor, 0);
    packetCursor = submitRectangle(packetCursor, &banner->shade);
    packetCursor = submitSprite(packetCursor, &banner->labels[0]);
    packetCursor = submitSprite(packetCursor, &banner->labels[1]);
    packetCursor = packetState(packetCursor, 1);
    prepareResource(29);
    selectPacketLayer(versusLayer, 1);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, banner->labels[2].texture);
    packetCursor = passPacket(packetCursor, 0);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = submitRectangle(packetCursor, &banner->shade);
    packetCursor = submitSprite(packetCursor, &banner->labels[2]);
    packetCursor = packetState(packetCursor, 1);
}
