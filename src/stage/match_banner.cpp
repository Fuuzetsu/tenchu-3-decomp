#include "match_banner.h"
#include "linkage.h"
#include "mission.h"
#include "packet_api.h"
#include "resource.h"
#include "screen.h"
#include "stage_hud.h"

DATA_SECTION int versusLayer = 0;
DATA_SECTION int missionLayer = 0;
DATA_SECTION int roundLayer = 0;

DATA_SECTION SpriteLayout versusBannerArt[] = {
    {160, 192, 0xffff00, 0, 64, 320, 64, 112, 0x00808080, EnableBlend},
    {160, 192, 0xffff00, 0, 0, 320, 64, 112, 0x80808080, EnableBlend},
    {48, 160, 0xffff00, 320, 0, 320, 64, 112, 0x80808080, EnableBlend},
    {272, 224, 0xffff00, 320, 64, 320, 64, 112, 0x80808080, EnableBlend},
    {0, 50, 0xffff00, 0, 128, 640, 144, 112, 0x80808080, EnableBlend},
    {0, 194, 0xffff00, 0, 272, 320, 40, 112, 0x00808080, EnableBlend},
    {320, 194, 0xffff00, 320, 272, 320, 40, 112, 0x00808080, EnableBlend},
    {0, 320, 0xffff00, 0, 312, 640, 88, 112, 0x80808080, EnableBlend},
};
DATA_SECTION SpriteLayout missionArt[] = {
    {0, 160, 0xffff00, 0, 128, 640, 64, 113, 0x80808080, EnableBlend},
    {0, 224, 0xffff00, 0, 192, 640, 64, 113, 0x80808080, EnableBlend},
    {0, 160, 0xffff00, 0, 0, 640, 64, 113, 0x80808080, EnableBlend},
    {0, 224, 0xffff00, 0, 64, 640, 64, 113, 0x80808080, EnableBlend},
    {0, 160, 0xffff00, 0, 256, 640, 64, 113, 0x80808080, EnableBlend},
    {0, 224, 0xffff00, 0, 320, 640, 64, 113, 0x80808080, EnableBlend},
    {0, 160, 0xffff00, 0, 384, 640, 64, 113, 0x80808080, EnableBlend},
};
DATA_SECTION SpriteLayout roundArt[] = {
    {64, 160, 0xffff00, 0, 0, 512, 60, 114, 0x80808080, EnableBlend},
    {64, 160, 0xffff00, 0, 60, 512, 60, 114, 0x80808080, EnableBlend},
    {64, 160, 0xffff00, 0, 120, 512, 60, 114, 0x80808080, EnableBlend},
    {64, 160, 0xffff00, 0, 180, 512, 60, 114, 0x80808080, EnableBlend},
    {64, 160, 0xffff00, 0, 300, 512, 60, 114, 0x80808080, EnableBlend},
    {64, 224, 0xffff00, 0, 360, 512, 60, 114, 0x80808080, EnableBlend},
};
DATA_SECTION SpriteLayout onlineVersusArt[] = {
    {160, 192, 0xffff00, 320, 0, 320, 64, 112, 0x80808080, EnableBlend},
    {160, 192, 0xffff00, 320, 64, 320, 64, 112, 0x80808080, EnableBlend},
    {0, 50, 0xffff00, 0, 128, 640, 264, 112, 0x80808080, EnableBlend},
    {0, 320, 0xffff00, 0, 392, 320, 88, 112, 0x80808080, EnableBlend},
    {320, 320, 0xffff00, 0, 392, 320, 88, 112, 0x80808080, EnableBlend},
    {105, 372, 0xffff00, 320, 392, 110, 32, 112, 0x80808080, EnableBlend},
    {0, 0, 0xffff00, 570, 422, 70, 30, 112, 0x80808080, EnableBlend},
    {0, 0, 0xffff00, 500, 422, 70, 30, 112, 0x80808080, EnableBlend},
    {0, 0, 0xffff00, 570, 392, 70, 30, 112, 0x80808080, EnableBlend},
    {0, 0, 0xffff00, 500, 392, 70, 30, 112, 0x80808080, EnableBlend},
    {0, 0, 0xffff00, 430, 392, 70, 30, 112, 0x80808080, EnableBlend},
};
DATA_SECTION SpriteLayout onlineMissionArt[] = {
    {0, 160, 0xffff00, 0, 128, 640, 64, 113, 0x80808080, EnableBlend},
    {0, 224, 0xffff00, 0, 192, 640, 64, 113, 0x80808080, EnableBlend},
    {0, 160, 0xffff00, 0, 0, 640, 64, 113, 0x80808080, EnableBlend},
    {0, 224, 0xffff00, 0, 64, 640, 64, 113, 0x80808080, EnableBlend},
    {0, 160, 0xffff00, 0, 256, 640, 64, 113, 0x80808080, EnableBlend},
    {0, 224, 0xffff00, 0, 320, 640, 64, 113, 0x80808080, EnableBlend},
    {0, 160, 0xffff00, 0, 384, 640, 64, 113, 0x80808080, EnableBlend},
};

MatchBanner *startVersusIntro(int *done)
{
    MatchBanner *task = (MatchBanner *)createTask(updateVersusIntro, 23000, sizeof(MatchBanner), "MltSt");
    task->phase = 0;
    task->result = done;
    return task;
}

MatchBanner *startVersusVerdict(int *done)
{
    MatchBanner *task;
    if (onlineSessionActive())
        task = (MatchBanner *)createTask(updateOnlineVerdict, 30000, sizeof(MatchBanner), "MltEn");
    else
        task = (MatchBanner *)createTask(updateVersusVerdict, 23000, sizeof(MatchBanner), "MltEn");
    task->phase = 0;
    task->result = done;
    changeGameMode(11);
    return task;
}

MatchPanel *startVersusResults(int *result)
{
    MatchPanel *task;
    if (onlineSessionActive())
        task = (MatchPanel *)createTask(initOnlineResults, 30000, sizeof(OnlineMatchPanel), "MRslt");
    else
        task = (MatchPanel *)createTask(initVersusResults, 30000, sizeof(MatchBanner), "MRslt");
    task->phase = 0;
    task->result = result;
    task->group = 3;
    changeGameMode(11);
    return task;
}

MatchBanner *startMissionIntro(int *done)
{
    MatchBanner *task = (MatchBanner *)createTask(updateMissionIntro, 23000, sizeof(MatchBanner), "MMSta");
    task->phase = 0;
    *done = 0;
    task->result = done;
    return task;
}

MatchPanel *startMissionVerdict(int *result, int verdict)
{
    MatchPanel *task;
    if (onlineSessionActive())
        task = (MatchPanel *)createTask(updateOnlineMissionVerdict, 23000, sizeof(OnlineMatchPanel), "MMClr");
    else
        task = (MatchPanel *)createTask(updateMissionVerdict, 23000, sizeof(MatchBanner), "MMClr");
    task->phase = 0;
    *result = 0;
    task->result = result;
    task->verdict = verdict;
    return task;
}

MatchBanner *startRoundIntro(int *done, int round)
{
    MatchBanner *task = (MatchBanner *)createTask(updateRoundIntro, 23000, sizeof(MatchBanner), "MMBtle");
    task->phase = 0;
    *done = 0;
    task->result = done;
    task->round = round;
    return task;
}

MatchBanner *startTimeUp(int *done)
{
    MatchBanner *task = (MatchBanner *)createTask(updateTimeUp, 23000, sizeof(MatchBanner), "TimUp");
    task->phase = 0;
    *done = 0;
    task->result = done;
    return task;
}

#define BEGIN_BANNER(layer)                                               \
    prepareResource(29);                                                  \
    selectPacketLayer(layer, 1);                                         \
    packetCursor = resetPacketBlend(packetCursor);                         \
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);        \
    packetCursor = clearPacketTexture(packetCursor);                       \
    packetCursor = setPacketTexture(packetCursor, task->labels[0].texture); \
    packetCursor = passPacket(packetCursor, 0)

void drawVersusIntro(void *data)
{
    MatchBanner *task = (MatchBanner *)data;
    if (stageSignals & 2) {
        destroyTask(task);
        return;
    }
    BEGIN_BANNER(versusLayer);
    packetCursor = submitSprite(packetCursor, &task->labels[0]);
    packetCursor = packetState(packetCursor, 1);
}

void updateVersusIntro(void *data)
{
    MatchBanner *task = (MatchBanner *)data;
    if (sessionInterrupted) {
        destroyTask(task);
        return;
    }
    if (stageSignals & 2) {
        destroyTask(task);
        return;
    }
    switch (task->phase) {
    case 0:
        buildSprite(&task->labels[0], &versusBannerArt[0]);
        prepareSprite(&task->labels[0], 2);
        task->frames = 50;
        ++task->phase;
        task->alternate = drawVersusIntro;
        return;
    case 1:
        if (--task->frames < 0)
            ++task->phase;
        return;
    case 2:
        task->labels[0].rgba += 0x04000000;
        if (task->labels[0].rgba == 0x80808080) {
            task->frames = 90;
            ++task->phase;
        }
        break;
    case 3:
        if (--task->frames < 0)
            ++task->phase;
        break;
    case 4:
        task->labels[0].rgba -= 0x04000000;
        if (task->labels[0].rgba == 0x00808080) {
            buildSprite(&task->labels[0], &versusBannerArt[1]);
            prepareSprite(&task->labels[0], 2);
            task->frames = 10;
            ++task->phase;
            return;
        }
        break;
    case 5:
        if (--task->frames < 0) {
            task->frames = 50;
            ++task->phase;
        }
        return;
    case 6:
        if (--task->frames < 0)
            ++task->phase;
        break;
    case 7:
        task->labels[0].rgba -= 0x08000000;
        if (task->labels[0].rgba == 0x00808080) {
            *task->result = 1;
            destroyTask(task);
            return;
        }
        break;
    }
    drawVersusIntro(data);
}

void drawVersusVerdict(void *data)
{
    MatchBanner *task = (MatchBanner *)data;
    if (stageSignals & 2) {
        destroyTask(task);
        return;
    }
    if (versusRecord.winner) {
        prepareResource(29);
        selectPacketLayer(versusLayer, 1);
        packetCursor = resetPacketBlend(packetCursor);
        packetCursor = clearPacketTexture(packetCursor);
        packetCursor = setPacketTexture(packetCursor, task->labels[0].texture);
        packetCursor = passPacket(packetCursor, 0);
        packetCursor = submitSprite(packetCursor, &task->labels[0]);
        packetCursor = submitSprite(packetCursor, &task->labels[1]);
        packetCursor = packetState(packetCursor, 1);
    }
}

void updateVersusVerdict(void *data)
{
    MatchBanner *banner = (MatchBanner *)data;
    int slot;
    SpritePacket *packet;
    if (stageSignals & 2) {
        destroyTask(banner);
        return;
    }
    switch (banner->phase) {
    case 0:
        switch (versusRecord.winner) {
        case 0:
            buildSprite(&banner->labels[0], &versusBannerArt[3]);
            buildSprite(&banner->labels[1], &versusBannerArt[3]);
            break;
        case 1:
            buildSprite(&banner->labels[0], &versusBannerArt[2]);
            buildSprite(&banner->labels[1], &versusBannerArt[3]);
            break;
        case 2:
            buildSprite(&banner->labels[0], &versusBannerArt[3]);
            buildSprite(&banner->labels[1], &versusBannerArt[2]);
            break;
        }
        for (slot = 0; slot < 2; ++slot) {
            packet = &banner->labels[slot];
            packet->corners[0].x = (versusBannerArt[slot + 2].x + 1728) << 4;
            packet->corners[1].x = packet->corners[0].x + packet->width;
            prepareSprite(&banner->labels[slot], 2);
        }
        banner->labels[0].corners[0].x -= 0x1800;
        banner->labels[0].corners[1].x -= 0x1800;
        banner->labels[1].corners[0].x += 0x1800;
        banner->labels[1].corners[1].x += 0x1800;
        banner->frames = 12;
        ++banner->phase;
        banner->alternate = drawVersusVerdict;
        return;
    case 1:
        banner->labels[0].corners[0].x += 0x200;
        banner->labels[0].corners[1].x += 0x200;
        banner->labels[1].corners[0].x -= 0x200;
        banner->labels[1].corners[1].x -= 0x200;
        if (--banner->frames <= 0) {
            banner->frames = 150;
            ++banner->phase;
        }
        break;
    case 2:
        if (--banner->frames < 0) {
            *banner->result = 1;
            destroyTask(banner);
            return;
        }
        break;
    }
    drawVersusVerdict(data);
}

void drawOnlineVerdict(void *data)
{
    MatchBanner *task = (MatchBanner *)data;
    if (stageSignals & 2) {
        destroyTask(task);
        return;
    }
    if (versusRecord.winner) {
        packetCursor = setPacketTexture(packetCursor, task->labels[0].texture);
        packetCursor = submitSprite(packetCursor, &task->labels[0]);
    }
}

void updateOnlineVerdict(void *data)
{
    MatchBanner *banner = (MatchBanner *)data;
    SpritePacket *label;
    switch (banner->phase) {
    case 0:
        switch (versusRecord.winner) {
        case 0:
            buildSprite(&banner->labels[0], &onlineVersusArt[1]);
            break;
        case 1:
            if (isSessionHost())
                buildSprite(&banner->labels[0], &onlineVersusArt[0]);
            else
                buildSprite(&banner->labels[0], &onlineVersusArt[1]);
            break;
        case 2:
            if (isSessionHost())
                buildSprite(&banner->labels[0], &onlineVersusArt[1]);
            else
                buildSprite(&banner->labels[0], &onlineVersusArt[0]);
            break;
        }
        label = &banner->labels[0];
        label->corners[0].x = (onlineVersusArt[0].x + 1728) << 4;
        label->corners[1].x = label->corners[0].x + label->width;
        if (isSessionHost()) {
            banner->labels[0].corners[0].x -= 0x1800;
            banner->labels[0].corners[1].x -= 0x1800;
        } else {
            banner->labels[0].corners[0].x += 0x1800;
            banner->labels[0].corners[1].x += 0x1800;
        }
        banner->frames = 12;
        ++banner->phase;
        // The alternate task still draws both local slots.
        banner->alternate = drawVersusVerdict;
        return;
    case 1:
        if (isSessionHost()) {
            banner->labels[0].corners[0].x += 0x200;
            banner->labels[0].corners[1].x += 0x200;
        } else {
            banner->labels[0].corners[0].x -= 0x200;
            banner->labels[0].corners[1].x -= 0x200;
        }
        if (--banner->frames <= 0) {
            banner->frames = 150;
            ++banner->phase;
        }
        break;
    case 2:
        if (--banner->frames < 0) {
            *banner->result = 1;
            destroyTask(banner);
            return;
        }
        break;
    }
    drawOnlineVerdict(data);
}

#define DRAW_PAIR(name, layer)                                            \
    void name(void *data) {                                               \
        MatchBanner *task = (MatchBanner *)data;                          \
        if (stageSignals & 2) {                                           \
            destroyTask(task);                                            \
            return;                                                       \
        }                                                                 \
        BEGIN_BANNER(layer);                                              \
        packetCursor = submitSprite(packetCursor, &task->labels[0]);       \
        packetCursor = submitSprite(packetCursor, &task->labels[1]);       \
        packetCursor = packetState(packetCursor, 1);                      \
    }

DRAW_PAIR(drawMissionIntro, missionLayer)
DRAW_PAIR(drawRoundIntro, roundLayer)

void updateMissionIntro(void *data)
{
    MatchBanner *banner = (MatchBanner *)data;
    SpritePacket *label;
    if (sessionInterrupted) {
        destroyTask(banner);
        return;
    }
    if (stageSignals & 2) {
        destroyTask(banner);
        return;
    }
    switch (banner->phase) {
    case 0:
        banner->frames = 24;
        ++banner->phase;
        banner->alternate = drawMissionIntro;
        break;
    case 1:
        if (banner->frames > 0)
            --banner->frames;
        else {
            banner->hold = 120;
            ++banner->phase;
        }
        break;
    case 2:
        if (--banner->hold < 0) {
            *banner->result = 1;
            destroyTask(banner);
            return;
        }
        break;
    }
    label = &banner->labels[0];
    buildSprite(label, &missionArt[4]);
    label->corners[0].x -= (banner->frames * 32) << 4;
    label->corners[1].x -= (banner->frames * 32) << 4;
    prepareSprite(label, 2);
    label = &banner->labels[1];
    buildSprite(label, &missionArt[5]);
    label->corners[0].x += (banner->frames * 32) << 4;
    label->corners[1].x += (banner->frames * 32) << 4;
    prepareSprite(label, 2);
    drawMissionIntro(data);
}

void updateRoundIntro(void *data)
{
    MatchBanner *banner = (MatchBanner *)data;
    SpritePacket *label;
    if (stageSignals & 2) {
        destroyTask(banner);
        return;
    }
    switch (banner->phase) {
    case 0:
        label = &banner->labels[0];
        buildSprite(label, &roundArt[banner->round]);
        prepareSprite(label, 2);
        label = &banner->labels[1];
        buildSprite(label, &roundArt[5]);
        prepareSprite(label, 2);
        setActorSuspension(1);
        banner->frames = gameFlags & Timing50Hz ? 50 : 60;
        ++banner->phase;
        banner->alternate = drawRoundIntro;
        break;
    case 1:
        if (banner->frames > 0)
            --banner->frames;
        else
            ++banner->phase;
        break;
    case 2:
        *banner->result = 1;
        setActorSuspension(0);
        destroyTask(banner);
        return;
    }
    drawRoundIntro(data);
}

void drawTimeUp(void *data)
{
    MatchBanner *task = (MatchBanner *)data;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = passPacket(packetCursor, 0);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = submitRectangle(packetCursor, &task->shade);
    packetCursor = packetState(packetCursor, 1);
    BEGIN_BANNER(missionLayer);
    packetCursor = submitSprite(packetCursor, &task->labels[0]);
    packetCursor = packetState(packetCursor, 1);
}

void updateTimeUp(void *data)
{
    MatchBanner *task = (MatchBanner *)data;
    if (stageSignals & 2) {
        destroyTask(task);
        return;
    }
    switch (task->phase) {
    case 0:
        buildSprite(&task->labels[0], &missionArt[6]);
        prepareSprite(&task->labels[0], 2);
        task->shade.corners[0].x = 0x6c00;
        task->shade.corners[1].x = 0x9400;
        task->shade.corners[0].y = 0x7900;
        task->shade.corners[1].y = 0x8900;
        task->shade.corners[0].z = 0xfff000;
        task->shade.rgba = 0x30000000;
        task->shade.flags = EnableBlend;
        hideOverlay = 1;
        setActorSuspension(1);
        task->frames = 120;
        ++task->phase;
        changeGameMode(11);
        task->alternate = drawTimeUp;
        break;
    case 1:
        if (--task->frames < 0)
            ++task->phase;
        break;
    case 2:
        *task->result = 1;
        destroyTask(task);
        return;
    }
    drawTimeUp(data);
}
