#include "hud_frames.h"
#include "body_list.h"
#include "controller.h"
#include "screen.h"
#include "stealth_gauge.h"

#define LOCAL_DISPLAY(display) \
    ((!(display)->player && isSessionHost()) || ((display)->player == 1 && !isSessionHost()))

#define PLACE_CURSOR(left, top) \
    highlight->x = left;        \
    highlight->y = top;         \
    highlight->origin = left

void startItemDisplay(int player, void *task)
{
    ItemDisplay *display;
    ItemCursor *highlight;
    ((StageHud *)task)->bag = &((Actor *)playerBodies[player])->bag;
    if (onlineSessionActive() && !isSessionHost())
        display = (ItemDisplay *)createTask(replayItemDisplay, 33, sizeof(ItemDisplay), "SEL");
    else
        display = (ItemDisplay *)createTask(updateItemDisplay, 33, sizeof(ItemDisplay), "SEL");

    if (display) {
        display->state = 0;
        display->phase = 0;
        display->player = player;
        display->owner = (StageHud *)task;
        if (isSessionConnected()) {
            if (LOCAL_DISPLAY(display)) {
                display->x = 592;
                display->y = 196;
                if (onlineSessionActive() && !isSessionHost())
                    display->alternate = replayItemDisplay;
                else
                    display->alternate = redrawItemDisplay;
            }
        } else {
            if (!(gameFlags & SplitScreen)) {
                display->x = 592;
                display->y = 196;
            } else if (!player) {
                display->x = 288;
                display->y = 26;
            } else {
                display->x = 592;
                display->y = 26;
            }
            display->alternate = redrawItemDisplay;
        }
    }

    if (onlineSessionActive() && !isSessionHost())
        highlight = (ItemCursor *)createTask(replayItemCursor, 32, sizeof(ItemCursor), "ITEM_CUR");
    else
        highlight = (ItemCursor *)createTask(updateItemCursor, 32, sizeof(ItemCursor), "ITEM_CUR");
    if (!highlight)
        return;

    highlight->owner = (StageHud *)task;
    if (isSessionConnected()) {
        if (LOCAL_DISPLAY(display)) {
            PLACE_CURSOR(592, 196);
            if (onlineSessionActive() && !isSessionHost())
                highlight->alternate = replayItemCursor;
            else
                highlight->alternate = redrawItemCursor;
        }
    } else {
        if (!(gameFlags & SplitScreen)) {
            PLACE_CURSOR(592, 196);
        } else if (!player) {
            PLACE_CURSOR(288, 26);
        } else {
            PLACE_CURSOR(592, 26);
        }
        highlight->alternate = redrawItemCursor;
    }
    highlight->quad.flags = 0x158;
    highlight->quad.uv[0].u = 0x400;
    highlight->quad.uv[0].v = 0x400;
    highlight->quad.uv[1].u = 0x700;
    highlight->quad.uv[1].v = 0x400;
    highlight->quad.uv[2].u = 0x400;
    highlight->quad.uv[2].v = 0x600;
    highlight->quad.uv[3].u = 0x700;
    highlight->quad.uv[3].v = 0x600;
    highlight->quad.position[0].z = highlight->quad.position[1].z =
        highlight->quad.position[2].z = highlight->quad.position[3].z = 0xfffffe;
    highlight->quad.color[0].rgba = highlight->quad.color[1].rgba =
        highlight->quad.color[2].rgba = highlight->quad.color[3].rgba = 0x80808080;
    highlight->angle = 0.0f;
}

void redrawItemDisplay(void *task)
{
    ItemDisplay *display = (ItemDisplay *)task;
    if (showStageOverlay())
        drawCarriedItems(display);
}
