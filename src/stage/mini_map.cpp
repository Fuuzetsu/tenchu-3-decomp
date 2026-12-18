#include "mini_map.h"
#include "controller.h"
#include "item_manager.h"
#include "pause.h"
#include "packet_api.h"

MiniMap *startMiniMaps()
{
    MiniMap *display;
    int view;
    short split;
    int j;
    if (currentStage <= 9 || currentStage >= 29)
        split = 0;
    else if (currentStage <= 15)
        split = 1;
    else if (currentStage == 16 || currentStage == 28)
        split = 0;
    else if (currentStage == 17)
        split = 0;
    else if (currentStage >= 20 && currentStage <= 25)
        split = 1;
    else
        return 0;

    for (view = 0; view < split + 1; ++view) {
        display = (MiniMap *)createTask(updateMiniMap, 24000, sizeof(MiniMap), "mnMap");
        if (display) {
            display->alternate = drawMiniMap;
            display->group = 17;
            display->open = 0;
            display->slide = 0;
            display->pulse = 60;
            display->area = (float)mapArea(&playerActors[0]->stagePosition);
            display->phase = 0;
            display->layout = currentStage;
            if (currentStage >= 20 && currentStage < 26)
                display->layout -= 10;
            if (currentStage >= 28 && currentStage < 31)
                display->layout -= 10;
            if (!view)
                display->viewport = split;
            else
                display->viewport = 2;
            display->player = (short)view;
            for (j = 0; j < MapMarkerLimit; ++j)
                display->markers[j] = 0;
        }
    }
    return display;
}

void updateMiniMap(void *task)
{
    MiniMap *display = (MiniMap *)task;
    int index, controller;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    if (onlineSessionActive() && !isSessionHost() && display->player == 1)
        controller = 0;
    else
        controller = display->player;
    if (getGameMode() == InMission && playerActors[display->player] && !gameplaySuspended()) {
        if (missionFlags || freezeTasks) {
            display->open = 0;
            display->slide = 0;
            display->phase = 0;
        }
        index = mapArea(&playerActors[display->player]->stagePosition);
        if (index != display->area && currentStage != 3)
            requestCheckpoint();
        display->area = (float)index;

        switch (display->phase) {
        case 0:
            if (!missionFlags && (pressedButtons[controller] & Back)) {
                display->open = 1;
                ++display->phase;
            }
            break;
        case 1:
            if (++display->slide >= 10)
                ++display->phase;
            break;
        case 2:
            if (--display->pulse <= 0)
                display->pulse += 60;
            if (pressedButtons[controller] & Back) {
                display->open = 0;
                ++display->phase;
            }
            for (index = 0; index < MapMarkerLimit; ++index) {
                if (!index)
                    display->markers[index] = nextActiveMarker(0);
                else
                    display->markers[index] = nextActiveMarker(display->markers[index - 1]);
                if (!display->markers[index])
                    break;
            }
            break;
        case 3:
            if (--display->slide <= 0)
                display->phase = 0;
            break;
        }
        drawMiniMap(task);
    }
}

#define MAP_TILE mapTiles[display->layout][index]

void drawMiniMap(void *task)
{
    MiniMap *display = (MiniMap *)task;
    int index, layer = 5, section;
    if (getGameMode() == InMission && playerActors[display->player] && !gameplaySuspended()) {
        if (isSessionConnected()) {
            if (isSessionHost() && display->player == 1) {
                drawMapItems(display);
                return;
            }
            if (!isSessionHost() && !display->player)
                return;
        }
        selectPacketLayer(4, 0);
        if (display->slide) {
            packetCursor = resetPacketBlend(packetCursor);
            packetCursor = packetStatePair(packetCursor, 1, 0);
            packetCursor = clearPacketTexture(packetCursor);
            packetCursor = setPacketTexture(packetCursor, 25);
            packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
            packetCursor = passPacket(packetCursor, display->viewport);
            drawMapBackground(display);
            packetCursor = packetState(packetCursor, 0);
        }
        if (mapTileCounts[display->layout]) {
            for (index = 0; index < mapTileCounts[display->layout]; ++index) {
                if (display->area == MAP_TILE.area) {
                    layer = MAP_TILE.layer;
                    break;
                }
            }
            selectPacketLayer(layer, 0);
            packetCursor = resetPacketBlend(packetCursor);
            packetCursor = clearPacketTexture(packetCursor);
            if (layer == 5)
                packetCursor = setPacketTexture(packetCursor, 26);
            else
                packetCursor = setPacketTexture(packetCursor, 27);
            packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
            packetCursor = passPacket(packetCursor, display->viewport);

            if (display->slide) {
                for (index = 0; index < mapTileCounts[display->layout]; ++index) {
                    if (display->area == MAP_TILE.area) {
                        section = MAP_TILE.underlay;
                        break;
                    }
                }
                for (index = 0; index < mapTileCounts[display->layout]; ++index) {
                    if (section == MAP_TILE.area && MAP_TILE.area != MAP_TILE.underlay)
                        drawMapTile(display, index, 1);
                }
            }
            if (display->slide) {
                for (index = 0; index < mapTileCounts[display->layout]; ++index) {
                    if (!MAP_TILE.area && display->area >= MAP_TILE.underlay)
                        drawMapTile(display, index, 0);
                    if (display->area == MAP_TILE.area)
                        drawMapTile(display, index, 0);
                }
            }
            packetCursor = packetState(packetCursor, 0);
        }
        if (display->slide >= 10) {
            drawMapPlayers(display);
            drawMapItems(display);
            drawMapObjective(display);
        }
    }
}
