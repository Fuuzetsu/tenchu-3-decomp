#include "hud_frames.h"
#include "audio.h"
#include "controller.h"
#include "fade.h"
#include "screen.h"

#define START_ICONS(display) \
    (display)->texture = 3; \
    (display)->sprite.corners[0].x = -16; \
    (display)->sprite.corners[1].x = 16; \
    (display)->sprite.corners[0].y = -16; \
    (display)->sprite.corners[1].y = 16; \
    (display)->sprite.flags = 0x118; \
    (display)->sprite.flags |= EnableBlend; \
    (display)->sprite.corners[0].z = 0xfffffe; \
    (display)->sprite.rgba = 0x80808080; \
    (display)->bag = (display)->owner->bag; \
    (display)->shrinkingItem = -1

#define DRAW_ICONS(display) \
    if (screenFadeAlpha < 128 && !(displayFlags & 0x40000)) { \
        drawCarriedItems(display); \
        drawExtraItems(display); \
    }

enum CursorMove { Stay, MoveRight, MoveLeft, JumpToItem };

void updateItemDisplay(void *task)
{
    int limit, move, slot, action, click;
    ItemDisplay *icons = (ItemDisplay *)task;
    short quick;
    unsigned mask;
    move = Stay;
    mask = 0;
    action = 0;
    click = 0;
    if (icons->owner->closing) {
        destroyTask((Task *)task);
        return;
    }
    if (missionFlags & 1)
        return;
    if (gameplaySuspended())
        return;
    if (hideOverlay == 1)
        return;

    switch (icons->phase) {
    case 0:
        repeatInterval[icons->player] = 15;
        icons->inputDelay = 0;
        START_ICONS(icons);
        ++icons->phase;
        break;
    }
    updatePickupNotice(icons);
    if ((playerActors[icons->player]->stateFlags & 0xf0) || (controlLocks & 1)) {
        if (onlineSessionActive() && icons->player == 1) {
            advanceExtraItems(icons);
            recordLoadout(task);
            return;
        }
        DRAW_ICONS(icons);
        return;
    }

    // Wait for a fresh Black button press once the cursor has stopped.
    if (!icons->inputDelay && (icons->owner->cursorMoving & 1)) {
        icons->inputDelay = 15;
    } else if (icons->inputDelay) {
        --icons->inputDelay;
        if (!(icons->owner->cursorMoving & 1) && (playerActors[icons->player]->pressedButtons & BlackButton)) {
            action = playerActors[icons->player]->pressedButtons;
            icons->inputDelay = 0;
        }
    } else {
        action = playerActors[icons->player]->buttons;
    }

    mask = repeatButtons[icons->player] & (Up | Down | Left | Right);
    if (mask == Right) {
        move = MoveRight;
    } else if (mask == Left || (action & BlackButton)) {
        move = MoveLeft;
    } else if (mask == Down) {
        move = JumpToItem;
        quick = (short)loadouts[icons->player].quickItem;
        for (slot = 0; slot < icons->bag->size; ++slot) {
            if (icons->bag->slots[slot].item == quick)
                break;
        }
        if (slot != icons->bag->size) {
            click = 1;
            icons->bag->lastCursor = (signed char)slot;
            icons->bag->selected = (signed char)slot;
            icons->bag->previous = 127;
        }
    } else if (mask == Up) {
        click = 1;
        icons->bag->lastCursor = 0;
        icons->bag->selected = 0;
        icons->bag->previous = 127;
    }
    if (move)
        icons->inputDelay = 0;
    if (icons->bag->size <= MaxCarriedTypes)
        limit = icons->bag->size;
    else
        limit = MaxCarriedTypes;

    if (!(icons->bag->deferredUse & ItemShrinkMask)) {
        if (icons->bag->selected == -1) {
            if (move) {
                click = 1;
                if (icons->bag->previous >= icons->bag->size) {
                    icons->bag->lastCursor = (signed char)(limit - 1);
                    icons->bag->selected = icons->bag->lastCursor;
                } else {
                    icons->bag->lastCursor = icons->bag->previous;
                    icons->bag->selected = icons->bag->lastCursor;
                }
                icons->bag->previous = 127;
            }
        } else {
            if (move == MoveLeft) {
                if (!(action & BlackButton) || icons->bag->size != 1)
                    click = 1;
                if (icons->bag->size <= MaxCarriedTypes) {
                    if (++icons->bag->lastCursor >= limit)
                        icons->bag->lastCursor = 0;
                } else if (icons->bag->lastCursor >= MaxCarriedTypes - 1) {
                    if (++icons->bag->cursor >= icons->bag->size)
                        icons->bag->cursor = 0;
                } else {
                    ++icons->bag->lastCursor;
                }
            } else if (move == MoveRight) {
                click = 1;
                if (icons->bag->size <= MaxCarriedTypes) {
                    if (--icons->bag->lastCursor < 0)
                        icons->bag->lastCursor = (signed char)(limit - 1);
                } else if (icons->bag->lastCursor <= 0) {
                    icons->bag->lastCursor = 0;
                    if (--icons->bag->cursor < 0)
                        icons->bag->cursor = icons->bag->size - 1;
                } else {
                    --icons->bag->lastCursor;
                }
            }
            icons->bag->selected = icons->bag->cursor + icons->bag->lastCursor;
        }
        if (icons->bag->selected >= icons->bag->size)
            icons->bag->selected -= icons->bag->size;
    } else if (icons->bag->deferredUse & StartItemShrink) {
        icons->bag->deferredUse &= ~ItemShrinkMask;
        icons->bag->deferredUse |= WaitForItemShrink;
        icons->shrink = 24;
        icons->shrinkingItem = icons->bag->deferredUse & DeferredItemMask;
    } else if (!icons->shrink) {
        icons->bag->deferredUse &= ~ItemShrinkMask;
        consumeItem((icons->bag->deferredUse & DeferredItemMask) + ItemCodeBase, icons->bag);
        icons->shrinkingItem = -1;
    }

    if (onlineSessionActive()) {
        if (icons->player == 1) {
            advanceExtraItems(icons);
            recordLoadout(task);
            return;
        }
        if (click)
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
    } else if (click) {
        playChannelEffect(22, 1, 0x3fff, 0x3fff);
    }
    DRAW_ICONS(icons);
}

void replayItemDisplay(void *task)
{
    ItemDisplay *display = (ItemDisplay *)task;
    int flash, slot;
    if (display->owner->closing) {
        destroyTask((Task *)task);
        return;
    }
    if (missionFlags & 1)
        return;
    if (gameplaySuspended())
        return;
    if (hideOverlay == 1)
        return;

    switch (display->phase) {
    case 0:
        repeatInterval[display->player] = 15;
        START_ICONS(display);
        for (slot = 0; slot < MaxCarriedTypes; ++slot)
            display->bag->slots[slot].radius = 16;
        ++display->phase;
        break;
    }
    if (isSessionConnected() &&
        !((!display->owner->player && isSessionHost()) || (display->owner->player == 1 && !isSessionHost())))
        return;
    flash = 0;
    playLoadout(task, &flash);
    if (flash)
        drawRecordedPickup(display);
    if (screenFadeAlpha < 128) {
        drawRecordedItems(display);
        drawRecordedExtra(display);
    }
}
