#include "audio.h"
#include "credits.h"
#include "environment.h"
#include "fade.h"
#include "input.h"
#include "packet_api.h"
#include "screen.h"
#include "texture_cache.h"

Credits *startCredits(unsigned *finished, int mode)
{
    Credits *roll = (Credits *)createTask(updateCredits, 32690, sizeof(Credits), "Staff");
    roll->unknown22 = 0;
    roll->phase = 0;
    roll->finished = finished;
    roll->unknown28 = 0;
    roll->unknown7c = 0;
    roll->unknown78 = 0;
    if (mode)
        roll->eventMode = 1;
    else
        roll->eventMode = 0;
    roll->speed = CreditPages * 480.0f / CreditScrollFrames;
    int slot;
    for (slot = 0; slot < CreditPages; ++slot) {
        roll->pages[slot][0].x = roll->pages[slot][2].x = 64;
        roll->pages[slot][1].x = roll->pages[slot][3].x = 576;
        roll->pages[slot][0].y = roll->pages[slot][1].y = (slot + 1) * 480.0f;
        roll->pages[slot][2].y = roll->pages[slot][3].y = (slot + 2) * 480.0f;
        roll->pages[slot][0].z = roll->pages[slot][1].z =
            roll->pages[slot][2].z = roll->pages[slot][3].z = 0xffffff / 150994944.0f;
        roll->pages[slot][0].u = roll->pages[slot][2].u = 0;
        roll->pages[slot][1].u = roll->pages[slot][3].u = 1;
        roll->pages[slot][0].v = roll->pages[slot][1].v = 0;
        roll->pages[slot][2].v = roll->pages[slot][3].v = 1;
        roll->pages[slot][0].color = roll->pages[slot][1].color =
            roll->pages[slot][2].color = roll->pages[slot][3].color = 0x80808080;
    }
    return roll;
}

void updateCredits(void *data)
{
    Credits *roll = (Credits *)data;
    int slot;
    RectPacket area;
    switch (roll->phase) {
    case 0:
        if (textureCache.loadGroup("staff_E.con", 0x200000))
            roll->phase = 2;
        return;
    case 2:
        switch (musicState()) {
        case MusicIdle: roll->phase = 5; break;
        case MusicFading: roll->phase = 4; break;
        case MusicPlaying:
        case MusicStopped: roll->phase = 3; break;
        }
        return;
    case 3:
        if (closeMusic())
            roll->phase = 4;
        return;
    case 4:
        if (musicState() == MusicIdle)
            roll->phase = 5;
        return;
    case 5:
        if (!loadLoopingMusic(32))
            return;
        roll->phase = 10;
        return;
    case 10:
        if (!playMusic(32))
            return;
        roll->startFrame = getTimer(UnpausedFrames);
        startFade(60, FromBlack);
        setFog(7000, 10000, 0, 0, 0, 0, 1);
        stageValue674 = 24;
        projectionDepthMax = 230000000.0f;
        stageValue1d8 = 0;
        screenEffects = (screenEffects & ~BlendModeMask) | BlendPreviousFrame;
        frameBlend = 56;
        ++roll->phase;
        return;
    case 11:
        if (getTimer(UnpausedFrames) - roll->startFrame > CreditScrollFrames) {
            if (!closeMusic())
                break;
            ++roll->phase;
        }
    case 12:
        if (getTimer(UnpausedFrames) - roll->startFrame > CreditScrollFrames + 480) {
            roll->phase = 25;
        } else if (pressedButtons[0] & Start) {
            if (musicState() == MusicPlaying)
                roll->phase = 15;
            else
                roll->phase = 25;
        }
        break;
    case 15:
        if (!fadeMusic(850))
            break;
        roll->startFrame = getTimer(UnpausedFrames);
        startFade(180, ToBlack);
        roll->phase = 20;
    case 20:
        if (getTimer(UnpausedFrames) - roll->startFrame > 180)
            roll->phase = 26;
        break;
    case 25:
        startFade(300, ToBlack);
        ++roll->phase;
        break;
    case 26:
        if (fadeComplete())
            roll->phase = 30;
        break;
    case 30:
        if (musicState() != MusicIdle)
            break;
        textureCache.releaseGroup("staff.con");
        *roll->finished = 1;
        stageValue674 = 0;
        screenEffects &= ~BlendModeMask;
        frameBlend = 0;
        destroyTask(roll);
        return;
    }

    area.corners[0].x = 0x6c00;
    area.corners[1].x = 0x9400;
    area.corners[0].y = 0x7880;
    area.corners[1].y = 0x8780;
    area.rgba = 0x80000000;
    area.flags = 0;
    area.corners[0].z = 0xfffff0;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = submitRectangle(packetCursor, &area);
    packetCursor = packetState(packetCursor, 0);
    for (slot = 0; slot < CreditPages; ++slot) {
        roll->pages[slot][0].y -= roll->speed;
        roll->pages[slot][1].y -= roll->speed;
        roll->pages[slot][2].y -= roll->speed;
        roll->pages[slot][3].y -= roll->speed;
        if (roll->pages[slot][0].y >= 480)
            continue;
        if (roll->pages[slot][3].y < 0)
            continue;
        resetPacketBlend(0);
        setPacketTexture(0, slot + 205);
        drawQueue.screenSprite(roll->pages[slot]);
    }
}
