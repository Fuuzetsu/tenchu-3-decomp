#include "mini_map.h"
#include "controller.h"
#include "item_manager.h"
#include "session_frames.h"
#include "stage_resources.h"

void drawMapPlayers(MiniMap *display)
{
    int opponent, screenX, screenY;
    if (mapCoordinates(&screenX, &screenY, (int)display->area,
                       &playerActors[display->player]->stagePosition, display->viewport))
        drawMapPlayer(display, screenX, screenY, display->player);

    if (display->viewport) {
        if (!display->player)
            opponent = 1;
        else
            opponent = 0;
        if (actorEffectLevel(playerActors[opponent]) == 2)
            return;
        if (playerActors[opponent]->stateFlags & StateWallCamouflage)
            return;
        if (mapCoordinates(&screenX, &screenY, (int)display->area,
                           &playerActors[opponent]->stagePosition, display->viewport))
            drawMapPlayer(display, screenX, screenY, opponent);
    }
}

void drawMapItems(MiniMap *display)
{
    WorldItem *item;
    int k, px, pointY;
    if (isSessionConnected() && display->player == 1) {
        if (isSessionHost()) {
            sessionMarkers.count = 0;
        } else {
            for (k = 0; k < sessionMarkers.count; ++k)
                drawMapItem(display, sessionMarkers.points[k].x, sessionMarkers.points[k].y, k);
            return;
        }
    }

    for (k = 0; k < MapMarkerLimit; ++k) {
        item = display->markers[k];
        if (!item)
            break;
        switch (currentStage) {
        case 3:
            if (playerActors[0]->stagePosition.x < 12000.0f && item->lighting.position.x < 12000.0f)
                break;
            // The eastern rooms use a separate projection.
        case 2: case 7: case 15: case 17: case 25:
            if (display->area != mapArea(&item->lighting.position))
                continue;
            break;
        case 29:
            if (!stageLayout && item->category == ItemCodeBase + ItemId::DoorKey && stageEventIndex)
                continue;
        }
        if (mapCoordinates(&px, &pointY, (int)display->area, &item->lighting.position, display->viewport)) {
            if (isSessionConnected() && isSessionHost() && display->player == 1) {
                // The game assumes at most six visible items for the guest.
                sessionMarkers.points[sessionMarkers.count].x = (short)px;
                sessionMarkers.points[sessionMarkers.count].y = (short)pointY;
                ++sessionMarkers.count;
                continue;
            }
            drawMapItem(display, px, pointY, k);
        }
    }
}
