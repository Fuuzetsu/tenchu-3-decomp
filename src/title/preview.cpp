#include "audio.h"
#include "fade.h"
#include "mission_preview.h"
#include "packet_api.h"
#include "screen.h"
#include "settings.h"
#include "stage_resources.h"
#include "title.h"

extern SpritePacket *spriteBuffer;

MissionPreview *openMissionPreview(unsigned *result, int stage)
{
    MissionPreview *window = (MissionPreview *)createTask(runMissionPreview, 4096, sizeof(MissionPreview), "Narra");
    window->phase = 0;
    window->result = result;
    return window;
}

void runMissionPreview(void *data)
{
    MissionPreview *window = (MissionPreview *)data;
    PreviewAudio *audio = &previewAudio[stageLayout][missionNumber];
    short lineLength = previewTiming[textLanguage == 6 ? English : textLanguage][stageLayout][missionNumber].pixels;
    short dimension, duration;
    int i, finish, offset;
    SpritePacket *sheet;
    TexturedPacket *bgPacket;
    switch (window->phase) {
    case 0:
        gameFlags |= 0x1000000;
        window->phase = 100;
        // Fall through.
    case 100:
        if (!loadLoopingMusic(audio->music))
            return;
        for (i = 0; i < 5; ++i) {
            sheet = &window->sprites[i];
            buildSprite(sheet, &(releaseLanguage == Japanese ? japanesePreview : localizedPreview)[i]);
            prepareSprite(sheet, 2);
        }
        dimension = releaseLanguage == Japanese ? 640 : 448;
        window->sheets = (lineLength + dimension - 1) / dimension + 1;
        window->nearScroll = 0;
        window->farScroll = 0.5f;
        loadSceneSounds(0, currentStage, stageLayout);
        duration = previewTiming[voiceLanguage == 6 ? English : voiceLanguage][stageLayout][missionNumber].frames;
        window->duration = gameFlags & Timing50Hz ? (short)(duration * 50 / 60) + 1 : duration;
        window->frame = 0;
        window->phase = 1;
        // Fall through.
    case 1:
        if (!sceneSoundsReady())
            return;
        ++window->phase;
        // Fall through.
    case 2:
        if (!playMusic(audio->music))
            return;
        startFade(100, FromBlack);
        ++window->phase;
        gameFlags &= ~0x1800000;
        return;
    case 3:
        if (fadeComplete()) {
            if (audio->narration)
                playOnChannel(audio->narration, 1);
            ++window->phase;
        } else {
            break;
        }
        // Fall through.
    case 4:
        // The first sheet stays in place. Leave 64 pixels of travel after
        // the voice ends so the trailing edge can clear the viewport.
        if (releaseLanguage == Japanese) {
            offset = (((lineLength + 576) * window->frame) << 4) / window->duration + 1;
            ++window->frame;
            finish = (lineLength + 640) << 4;
            for (i = 1; i < window->sheets; ++i) {
                sheet = &window->sprites[i];
                buildSprite(sheet, &japanesePreview[i]);
                sheet->corners[0].x += offset;
                sheet->corners[1].x = sheet->corners[0].x + sheet->width;
                prepareSprite(sheet, 2);
            }
        } else {
            offset = (((lineLength + 384) / 2 * window->frame) << 4) / window->duration + 1;
            ++window->frame;
            finish = ((lineLength + 448) / 2) << 4;
            for (i = 1; i < window->sheets; ++i) {
                sheet = &window->sprites[i];
                buildSprite(sheet, &localizedPreview[i]);
                sheet->corners[0].y -= offset;
                sheet->corners[1].y = sheet->corners[0].y + sheet->height;
                prepareSprite(sheet, 2);
            }
        }
        if (offset > finish || (pressedButtons[0] & Start)) {
            startFade(10, ToBlack);
            window->volume = 0x3fff;
            window->phase = 10;
        }
        break;
    case 10:
        if (!fadeMusic(550))
            break;
        ++window->phase;
        gameFlags |= 0x1000000;
        // Fall through.
    case 11:
        if (fadeComplete()) {
            switch (musicState()) {
            case MusicFading:
                return;
            case MusicPlaying:
            case MusicStopped:
                closeMusic();
                return;
            }
            stopChannel(1);
            closeSceneSounds();
            *window->result = 1;
            destroyTask(window);
            return;
        }
        break;
    }
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = setPacketTexture(packetCursor, 43);
    packetCursor = passPacket(packetCursor, 0);
    bgPacket = (TexturedPacket *)spriteBuffer;
    bgPacket->position[0].x = bgPacket->position[2].x = 1728 << 4;
    bgPacket->position[1].x = bgPacket->position[3].x = (1728 + 640) << 4;
    bgPacket->position[0].y = bgPacket->position[1].y = 1936 << 4;
    bgPacket->position[2].y = bgPacket->position[3].y = (1936 + 256) << 4;
    bgPacket->position[0].z = bgPacket->position[1].z = bgPacket->position[2].z = bgPacket->position[3].z = 0xfff000;
    bgPacket->st[0].s = bgPacket->st[2].s = window->nearScroll;
    bgPacket->st[1].s = bgPacket->st[3].s = window->nearScroll + .3f;
    bgPacket->st[0].t = bgPacket->st[1].t = 0;
    bgPacket->st[2].t = bgPacket->st[3].t = 1.2f;
    bgPacket->color[0].q = bgPacket->color[1].q = bgPacket->color[2].q = bgPacket->color[3].q = 1;
    bgPacket->color[0].rgba = bgPacket->color[1].rgba = bgPacket->color[2].rgba = bgPacket->color[3].rgba = 0x0c808080;
    bgPacket->flags = SmoothShading | EnableBlend;
    prepareResultQuad(bgPacket, 4);
    packetCursor = submitShadedQuad(packetCursor, bgPacket);
    bgPacket->st[0].s = bgPacket->st[2].s = window->farScroll;
    bgPacket->st[1].s = bgPacket->st[3].s = window->farScroll + .3f;
    packetCursor = submitShadedQuad(packetCursor, bgPacket);
    window->nearScroll -= .0072f;
    window->farScroll -= .00288f;
    if (window->nearScroll <= 0)
        window->nearScroll += 1;
    if (window->farScroll <= 0)
        window->farScroll += 1;
    for (i = 0; i < window->sheets; ++i) {
        sheet = &window->sprites[i];
        packetCursor = clearPacketTexture(packetCursor);
        packetCursor = setPacketTexture(packetCursor, sheet->texture);
        packetCursor = submitSprite(packetCursor, sheet);
    }
    packetCursor = packetState(packetCursor, 0);
}
