#include "audio.h"
#include "character.h"
#include "draw_queue.h"
#include "effect_queue.h"
#include "input.h"
#include "inventory.h"
#include "item_selection.h"
#include "model_motion.h"
#include "packet_api.h"
#include "results.h"
#include "stage_control.h"
#include "stage_resources.h"
#include "../results/reward_sprites.h"

extern SpritePacket *spriteBuffer;

void updateItemSelection(void *data)
{
    SpritePacket *icon;
    int itemCode, cell;
    unsigned short hero;
    unsigned press, buttons;
    Loadout *chosen;
    ItemSlot *carried;
    Stock *quantities;
    ItemMenuEntry *grid;
    ItemSelection *current = (ItemSelection *)data;
    grid = itemMenu[stageLayout];
    quantities = &inventoryStorage.openingStock[1];
    carried = loadouts[0].slots;
    chosen = &loadouts[0];
    buttons = menuButtons[0];
    press = pressedButtons[0];
    hero = stageLayout;

    if (inputCodes & EnableItems) {
        for (cell = 0; cell < 32; ++cell) {
            itemCode = grid[cell].id;
            if (itemCode >= 0)
                quantities[itemCode].flags |= StockUnlocked;
        }
        inputCodes &= ~EnableItems;
    }
    if (inputCodes & Restock) {
        current->funds += 100000;
        if (current->funds > 99999999)
            current->funds = 99999999;
        for (cell = 0; cell < 32; ++cell) {
            itemCode = grid[cell].id;
            if (itemCode >= 0 && (quantities[itemCode].flags & StockUnlocked)) {
                quantities[itemCode].count += 10;
                if (quantities[itemCode].count > itemLimits[itemCode].stockLimit)
                    quantities[itemCode].count = itemLimits[itemCode].stockLimit;
            }
        }
        inputCodes &= ~Restock;
    }
    if ((inputCodes & ItemMenuOption) && hero != Tesshu) {
        icon = &current->labels[1];
        icon->corners[0].x = icon->corners[1].x = (999 + 1728) << 4;
        icon->corners[0].y = icon->corners[1].y = (999 + 1936) << 4;
        current->remaining = -1;
    }
    switch (current->phase) {
    case 0:
        primaryCamera->eye.x = 1.40545f;
        primaryCamera->eye.y = -307.16119f;
        primaryCamera->eye.z = -510.24179f;
        primaryCamera->eye.w = 1;
        primaryCamera->target.x = -4.9113102f;
        primaryCamera->target.y = -89.272667f;
        primaryCamera->target.z = 218.89528f;
        primaryCamera->target.w = 1;
        ++current->phase;
        // Fall through.
    case 1:
        buildSprite(&current->labels[2], &itemLabels[2]);
        prepareSprite(&current->labels[2], 2);
        buildSprite(&current->labels[3], &itemLabels[3]);
        prepareSprite(&current->labels[3], 2);
        current->messageTime = 0;
        current->message = 0;
        ++current->phase;
        // Fall through.
    case 2:
#define MOVE_CURSOR(button, link)                                      \
        if ((buttons & button) && grid[current->cursor].link >= 0) {    \
            current->cursor = grid[current->cursor].link;               \
            current->messageTime = 0;                                  \
            playChannelEffect(22, 1, 0x3fff, 0x3fff);                  \
        }
        MOVE_CURSOR(Up, up)
        MOVE_CURSOR(Down, down)
        MOVE_CURSOR(Left, left)
        MOVE_CURSOR(Right, right)
#undef MOVE_CURSOR

        itemCode = grid[current->cursor].id;
        if ((press & confirmButton) && (quantities[itemCode].flags & StockUnlocked)
            && quantities[itemCode].count) {
            if (current->remaining) {
                for (cell = 0; cell < chosen->size; ++cell) {
                    if (carried[cell].item == itemCode)
                        break;
                }
                // The menu uses only six slots, including the permanent first item.
                if (cell < 6) {
                    signed char limit = inputCodes & ItemMenuOption ? itemLimits[itemCode].stockLimit
                                                                   : itemLimits[itemCode].carryLimit;
                    if (carried[cell].count < limit) {
                        if (hero != Tesshu || current->funds >= itemLimits[itemCode].price) {
                            ++carried[cell].count;
                            --quantities[itemCode].count;
                            if (!(inputCodes & ItemMenuOption))
                                --current->remaining;
                            current->funds -= itemLimits[itemCode].price;
                            current->messageTime = 0;
                            current->message = 0;
                            playChannelEffect(21, 2, 0x3fff, 0x3fff);
                            if (cell == chosen->size) {
                                ++chosen->size;
                                carried[cell].item = itemCode;
                            }
                        } else {
                            current->message = TooExpensive;
                        }
                    } else {
                        current->message = StackFull;
                    }
                } else {
                    current->message = NoFreeSlot;
                }
            } else {
                current->message = AllowanceUsed;
            }
            if (current->message) {
                current->messageTime = 240;
                playChannelEffect(20, 2, 0x3fff, 0x3fff);
            }
        }
        if ((press & cancelButton) && (quantities[itemCode].flags & StockUnlocked)
            && current->remaining < 15) {
            for (cell = 0; cell < chosen->size; ++cell) {
                if (carried[cell].item == itemCode) {
                    --carried[cell].count;
                    ++quantities[itemCode].count;
                    if (!(inputCodes & ItemMenuOption))
                        ++current->remaining;
                    current->funds += itemLimits[itemCode].price;
                    current->messageTime = 0;
                    playChannelEffect(52, 2, 0x3fff, 0x3fff);
                    if (!carried[cell].count) {
                        for (; cell < chosen->size; ++cell) {
                            carried[cell].item = carried[cell + 1].item;
                            carried[cell].count = carried[cell + 1].count;
                        }
                        --chosen->size;
                    }
                    break;
                }
            }
        }
        if (press & Start) {
            playChannelEffect(39, 3, 0x3fff, 0x3fff);
            current->phase = 2;
            current->update = leaveItemRoom;
        }
        break;
    }

    {
        float targetX = itemCells[current->cursor].targetX;
        if (absoluteValue(primaryCamera->target.x - targetX) > 1.1f) {
            float step;
            if (targetX > primaryCamera->target.x)
                step = 2;
            else
                step = -2;
            primaryCamera->target.x += step;
        } else {
            primaryCamera->target.x = targetX;
        }
    }
    loadStageLighting(33);
    resetAreaDraws();
    submitModelNode(&current->room, 0);
    advanceModelAnimation(&current->tree);
    drawModel(&current->tree, 2);
    for (cell = 0; cell < 32; ++cell) {
        if (quantities[grid[cell].id].flags & StockUnlocked) {
            ModelLighting *display = &current->models[cell];
            LegacyModel *instance;
            if (cell == current->cursor) {
                display->lightScale.x = 224;
                display->lightScale.y = 224;
                display->lightScale.z = 224;
                display->lightScale.w = 128;
            } else {
                display->lightScale.x = 128;
                display->lightScale.y = 128;
                display->lightScale.z = 128;
                display->lightScale.w = 128;
            }
            instance = display->legacy;
            if (cell == current->cursor) {
                if (instance) {
                    for (int m = 0; m < instance->materialCount; ++m) {
                        instance->materials[m].diffuse.z = 0.875f;
                        instance->materials[m].diffuse.y = 0.875f;
                        instance->materials[m].diffuse.x = 0.875f;
                        instance->materials[m].ambient.z = 0.4375f;
                        instance->materials[m].ambient.y = 0.4375f;
                        instance->materials[m].ambient.x = 0.4375f;
                    }
                }
            } else {
                if (instance) {
                    for (int m = 0; m < instance->materialCount; ++m) {
                        instance->materials[m].diffuse.z = 0.5f;
                        instance->materials[m].diffuse.y = 0.5f;
                        instance->materials[m].diffuse.x = 0.5f;
                        instance->materials[m].ambient.z = 0.25f;
                        instance->materials[m].ambient.y = 0.25f;
                        instance->materials[m].ambient.x = 0.25f;
                    }
                }
            }
            advanceModelAnimation(display);
            drawModel(display, 2);
        }
    }
    packetCursor = setPacketBlend(packetCursor, PacketTranslucent);
#include "item_overlay.inl"
}
