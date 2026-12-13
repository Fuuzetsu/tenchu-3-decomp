#include "audio.h"
#include "fade.h"
#include "packet_api.h"
#include "texture_cache.h"
#include "tutorial.h"

extern SpritePacket *spriteBuffer;

void runTutorial(void *data)
{
    TutorialMenu *current = (TutorialMenu *)data;
    int i;
    SpritePacket *part;
    signed char limit;
    switch (current->phase) {
    case 0:
        if (sharedMenuButtons & Up) {
            --current->category;
            if (current->category < 0)
                current->category = 3;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        if (sharedMenuButtons & Down) {
            ++current->category;
            if (current->category > 3)
                current->category = 0;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        for (i = 0; i < 4; ++i) {
            part = &current->art.categories[i + 2];
            part->rgba = (part->rgba & 0xffffff) | (i == current->category ? 0x80000000 : 0x30000000);
        }
        limit = lessonCounts[current->category] - 1;
        for (i = 0; i <= limit; ++i) {
            buildSprite(&current->art.lessons[i], &tutorialLessons[current->category][i]);
            prepareSprite(&current->art.lessons[i], 2);
        }
        if (sharedPressed & confirmButton) {
            if (current->category == 3) {
                playChannelEffect(39, 1, 0x3fff, 0x3fff);
                current->focus = 2;
                selectPrimaryController();
                current->phase = 100;
                break;
            }
            for (i = 0; i < 4; ++i) {
                part = &current->art.categories[i + 2];
                part->rgba = (part->rgba & 0xff000000) | 0x404040;
            }
            for (i = 0; i <= limit; ++i) {
                part = &current->art.lessons[i];
                part->rgba = (part->rgba & 0xff000000) | 0x808080;
            }
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            current->focus = 1;
            current->lesson = 0;
            ++current->phase;
            break;
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (ButtonB | Back))) {
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            current->phase = 100;
            currentStage = 0;
        }
        break;
    case 1:
        limit = lessonCounts[current->category] - 1;
        if (sharedMenuButtons & Up) {
            --current->lesson;
            if (current->lesson < 0)
                current->lesson = limit;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        if (sharedMenuButtons & Down) {
            ++current->lesson;
            if (current->lesson > limit)
                current->lesson = 0;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        for (i = 0; i <= limit; ++i) {
            part = &current->art.lessons[i];
            part->rgba = (part->rgba & 0xffffff) | 0x30000000;
        }
        if (sharedPressed & confirmButton) {
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            current->phase = 0;
            current->update = showTutorialClip;
            break;
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (ButtonB | Back))) {
            for (i = 0; i < 4; ++i) {
                part = &current->art.categories[i + 2];
                part->rgba = (part->rgba & 0xff000000) | 0x808080;
            }
            for (i = 0; i <= limit; ++i) {
                part = &current->art.lessons[i];
                part->rgba = (part->rgba & 0xff000000) | 0x404040;
            }
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            current->focus = 0;
            --current->phase;
            break;
        }
        current->art.lessons[current->lesson].rgba += 0x50000000;
        break;
    case 100:
        if (!fadeMusic(1100))
            break;
        startFade(30, ToBlack);
        ++current->phase;
        // Fall through.
    case 101:
        if (fadeComplete()) {
            textureCache.releaseGroup("tutorial_E.con");
            if (current->focus == 2)
                *current->result = 2;
            else
                *current->result = 1;
            destroyTask(current);
            return;
        }
        break;
    }

    part = &current->art.categories[0];
    part->corners[0].y = (((current->category * 53 + 63) >> 1) + 1936) << 4;
    part->corners[1].y = part->corners[0].y + part->height;
    part = &current->art.categories[6];
    if (current->focus == 1) {
        part->corners[0].y = (((current->lesson * 33 + 46) >> 1) + 1936) << 4;
        part->corners[1].y = part->corners[0].y + part->height;
        part->rgba = 0x80808080;
        current->art.categories[0].rgba = 0x80404040;
    } else {
        part->rgba = 0x808080;
        current->art.categories[0].rgba = 0x80808080;
    }

    part = spriteBuffer;
    uploadResultPage(current->art.pages[1], 0);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    for (i = 0; i < 7; ++i) {
        *part = current->art.categories[i];
        packetCursor = setPacketTexture(packetCursor, part->texture);
        prepareSprite(part, 2);
        packetCursor = submitSprite(packetCursor, part);
    }
    packetCursor = packetState(packetCursor, 0);
    uploadResultPage(current->art.pages[2], 0);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    for (i = 0; i < lessonCounts[current->category]; ++i) {
        packetCursor = setPacketTexture(packetCursor, current->art.lessons[i].texture);
        packetCursor = submitSprite(packetCursor, &current->art.lessons[i]);
    }
    packetCursor = packetState(packetCursor, 0);
    part = spriteBuffer;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 7);
    for (i = 7; i < 9; ++i) {
        *part = current->art.categories[i];
        prepareSprite(part, 2);
        packetCursor = submitSprite(packetCursor, part);
    }
    packetCursor = packetState(packetCursor, 0);
}
