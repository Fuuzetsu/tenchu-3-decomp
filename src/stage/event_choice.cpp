#include "audio.h"
#include "fade.h"
#include "linkage.h"
#include "mission_event.h"
#include "packet_api.h"
#include "screen.h"
#include "stage.h"
#include "stage_props.h"
#include "title.h"

DATA_SECTION int choiceTextLayer = 0;
DATA_SECTION int choiceArrowLayer = 0;
DATA_SECTION unsigned short eventChoice = 0;
DATA_SECTION ChoicePosition choicePositions[2] = {};
DATA_SECTION unsigned short eventImageIndex = 0;
DATA_SECTION unsigned char *eventImages[4] = {};

void drawEventChoices(EventManager *manager)
{
    int i;
    selectPacketLayer(choiceTextLayer, 1);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = packetStatePair(packetCursor, 0, 1);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 133);
    packetCursor = setPacketBlend(packetCursor, PacketAdditive);
    packetCursor = passPacket(packetCursor, 0);
    manager->cursor.flags = EnableBlend;
    for (i = 0; i < 2; ++i) {
        if (i == eventChoice)
            manager->cursor.rgba = 0x80808080;
        else
            manager->cursor.rgba = 0x40808080;
        manager->cursor.uv[0].u = 0;
        manager->cursor.uv[0].v = (short)((i << 6) << 4);
        manager->cursor.uv[1].u = 512 << 4;
        manager->cursor.uv[1].v = (short)(((i << 6) + 63) << 4);
        manager->cursor.corners[0].x = (choicePositions[i].x + 0x6c0) << 4;
        manager->cursor.corners[1].x = (choicePositions[i].x + 0x8c0) << 4;
        manager->cursor.corners[0].y = (choicePositions[i].y + 0x788) << 4;
        manager->cursor.corners[1].y = (choicePositions[i].y + 0x7a8) << 4;
        manager->cursor.corners[0].z = 0xffffff;
        manager->cursor.corners[1].z = 0xffffff;
        prepareSprite(&manager->cursor, 2);
        packetCursor = submitSprite(packetCursor, &manager->cursor);
    }
    manager->cursor.rgba = 0x80808080;
    manager->cursor.uv[0].u = 0;
    manager->cursor.uv[0].v = 128 << 4;
    manager->cursor.uv[1].u = 512 << 4;
    manager->cursor.uv[1].v = 191 << 4;
    manager->cursor.corners[0].x = 0x6e80;
    manager->cursor.corners[1].x = 0x8e80;
    manager->cursor.corners[0].y = 0x8480;
    manager->cursor.corners[1].y = 0x8680;
    manager->cursor.corners[0].z = 0xffffff;
    manager->cursor.corners[1].z = 0xffffff;
    packetCursor = packetStatePair(packetCursor, 1, 1);
    prepareSprite(&manager->cursor, 2);
    packetCursor = submitSprite(packetCursor, &manager->cursor);
    packetCursor = packetState(packetCursor, 1);
}

void updateEventChoice(EventManager *manager)
{
    unsigned accept, keys;
    if (!(missionFlags & SceneChoice))
        return;
    keys = pressedButtons[0] | stickButtons[0];
    accept = ButtonA;
    forceControllerCheck = 1;
    if (keys & Up) {
        if (eventChoice)
            playOnChannel(22, 17);
        eventChoice = 0;
    } else if (keys & Down) {
        if (!eventChoice)
            playOnChannel(22, 17);
        eventChoice = 1;
    }
    drawEventChoices(manager);
    manager->cursor.flags = 0x158;
    manager->cursor.uv[0].u = 0;
    manager->cursor.uv[0].v = 0;
    manager->cursor.uv[1].u = 32 << 4;
    manager->cursor.uv[1].v = 32 << 4;
    manager->cursor.rgba = 0x80808080;
    manager->cursor.corners[0].x = choicePositions[eventChoice].x + 0x6a0;
    manager->cursor.corners[0].y = choicePositions[eventChoice].y + 0x790;
    manager->cursor.corners[1].x = (manager->cursor.corners[0].x + 32) << 4;
    manager->cursor.corners[1].y = (manager->cursor.corners[0].y + 16) << 4;
    manager->cursor.corners[0].x <<= 4;
    manager->cursor.corners[0].y <<= 4;
    manager->cursor.corners[0].z = 0xfffff0;
    manager->cursor.corners[1].z = 0xfffff0;
    selectPacketLayer(choiceArrowLayer, 1);
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 132);
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
    packetCursor = passPacket(packetCursor, 0);
    packetCursor = packetStatePair(packetCursor, 0, 1);
    prepareSprite(&manager->cursor, 2);
    packetCursor = submitSprite(packetCursor, &manager->cursor);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
    if (keys & accept) {
        playOnChannel(39, 17);
        missionFlags &= ~SceneChoice;
        missionFlags |= ChangeCut;
        if (!eventChoice) {
            manager->nextCut = manager->choiceA;
            manager->lastCut = manager->endA;
            eventRoute[stageLayout] |= 1 << currentStage;
        } else {
            manager->nextCut = manager->choiceB;
            manager->lastCut = manager->endB;
            eventRoute[stageLayout] &= ~(1 << currentStage);
        }
        startFade(15, FromHalfBlack);
        forceControllerCheck = 0;
    }
}

void drawEventImage()
{
    float scale;
    TexturedPacket image;
    if (!(missionFlags & ShowSceneImage))
        return;
    // The Xbox build still selects a playback scale before drawing the fixed quad.
    if (gameFlags & Timing50Hz)
        scale = 1.2f;
    else
        scale = 1.0f;
    image.position[0].x = image.position[2].x = 0x6c00;
    image.position[1].x = image.position[3].x = 0x9400;
    image.position[0].y = image.position[1].y = 0x7900;
    image.position[2].y = image.position[3].y = 0x8700;
    image.position[0].z = image.position[1].z = image.position[2].z = image.position[3].z = 0xfffff0;
    prepareResultQuad(&image, 4);
    image.uv[0].u = image.uv[2].u = 0;
    image.uv[1].u = image.uv[3].u = 640 << 4;
    image.uv[0].v = image.uv[1].v = 0;
    image.uv[2].v = image.uv[3].v = 448 << 4;
    image.flags = EnableBlend | FixedUV;
    image.color[0].rgba = 0x80808080;
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = packetStatePair(packetCursor, 0, 1);
    packetCursor = setPacketTexture(packetCursor, *eventImages[eventImageIndex]);
    packetCursor = submitTexturedQuad(packetCursor, &image);
    packetCursor = packetStatePair(packetCursor, 1, 1);
    packetCursor = packetState(packetCursor, 1);
}
