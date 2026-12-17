#include "linkage.h"
#include "message_window.h"
#include "packet_api.h"
#include "stage.h"

extern "C" void *memcpy(void *dest, const void *src, unsigned size);

DATA_SECTION int activeMessageWindows = 0;

DATA_SECTION SpriteLayout pauseQuestions[2] = {
    {64, 350, 0x04ffffff, 0, 192, 512, 32, 14, 0x80808080, EnableBlend},
    {64, 350, 0x04ffffff, 0, 224, 512, 32, 14, 0x80808080, EnableBlend}
};
DATA_SECTION SpriteLayout pauseButtonArt =
    {192, 382, 0x04ffffff, 256, 64, 256, 32, 14, 0x80808080, EnableBlend};
DATA_SECTION SpriteLayout stage28Question =
    {64, 350, 0x04ffffff, 0, 32, 512, 32, 49, 0x80808080, EnableBlend};
DATA_SECTION SpriteLayout messageTile =
    {0, 0, 0x04ffffff, 0, 0, 16, 16, 264, 0x80808080, EnableBlend};
DATA_SECTION SpriteLayout exitQuestion =
    {64, 216, 0x04ffffff, 0, 0, 512, 48, 115, 0x80808080, EnableBlend};

int messageWindowCount()
{
    return activeMessageWindows;
}

void closeMessageWindow(MessageWindow *window)
{
    MessageWindow *popup = window;
    popup->closing = 1;
}

template <MessageKind Kind> void updateMessageWindow(void *task);
template <MessageKind Kind> void drawMessageWindow(void *task);

template <MessageKind Kind>
MessageWindow *openMessageWindow(const WindowLayout *bounds, int *ready)
{
    MessageWindow *popup;
    int i;
    SpriteLayout *layout;
    short width, yOffset;
    if (activeMessageWindows)
        return 0;
    popup = (MessageWindow *)createTask(updateMessageWindow<Kind>, 0x7fbb, sizeof(MessageWindow), "PopUp");
    if (popup) {
        popup->ready = ready;
        popup->closing = 0;
        popup->unknown28 = 0;
        popup->step = 0;
        popup->type = bounds->type;
        popup->left = bounds->x;
        popup->top = bounds->y;
        popup->right = bounds->x + bounds->width - 16;
        popup->bottom = bounds->y + bounds->height - 16;
        switch (popup->type) {
        case 0:
        default:
            width = popup->right - popup->left;
            width /= 16;
            width = width >> 1;
            yOffset = popup->bottom - popup->top;
            yOffset /= 16;
            yOffset = yOffset >> 1;
            popup->centerX = popup->left + (width << 4);
            popup->centerY = popup->top + (yOffset << 4);
        }
        popup->unknown40 = 0.0f;
        popup->unknown3c = 0.0f;
        popup->unknown44 = 0;
        popup->showText = 0;
        popup->unknown47 = 0;
        popup->alternate = updateMessageWindow<Kind>;

        for (i = 0; i < 9; ++i) {
            memcpy(&popup->tiles[i], &messageTile, sizeof(SpriteLayout));
            layout = &popup->tiles[i];
            layout->u = (i % 3) << 4;
            layout->v = ((i / 3) << 4) + 64;
            layout->depth = bounds->depth;
        }
        layout = &popup->tiles[0];
        layout->x = popup->centerX;
        layout->y = popup->centerY;
        layout = &popup->tiles[2];
        layout->x = popup->centerX + 16;
        layout->y = popup->centerY;
        layout = &popup->tiles[6];
        layout->x = popup->centerX;
        layout->y = popup->centerY + 16;
        layout = &popup->tiles[8];
        layout->x = popup->centerX + 16;
        layout->y = popup->centerY + 16;
        layout = &popup->tiles[1];
        layout->x = popup->tiles[0].x + 16;
        layout->y = popup->tiles[0].y;
        layout = &popup->tiles[3];
        layout->x = popup->tiles[0].x;
        layout->y = popup->tiles[0].y + 16;
        layout = &popup->tiles[4];
        layout->x = popup->tiles[0].x + 16;
        layout->y = popup->tiles[0].y + 16;
        layout = &popup->tiles[5];
        layout->x = popup->tiles[2].x;
        layout->y = popup->tiles[2].y + 16;
        layout = &popup->tiles[7];
        layout->x = popup->tiles[6].x;
        layout->y = popup->tiles[6].y + 16;
        ++activeMessageWindows;
    }
    return popup;
}

template <MessageKind Kind>
void updateMessageWindow(void *task)
{
    MessageWindow *popup = (MessageWindow *)task;
    SpriteLayout *sprite;
    if (getGameMode() == 12) {
        destroyTask(popup);
        return;
    }
    switch (popup->step) {
    case 0:
        ++popup->step;
    case 1:
        sprite = &popup->tiles[0];
        sprite->x -= 32;
        if (sprite->x < popup->left)
            sprite->x = popup->left;
        sprite->y -= 32;
        if (sprite->y < popup->top)
            sprite->y = popup->top;
        sprite = &popup->tiles[2];
        sprite->x += 32;
        if (sprite->x > popup->right)
            sprite->x = popup->right;
        sprite->y -= 32;
        if (sprite->y < popup->top)
            sprite->y = popup->top;
        sprite = &popup->tiles[6];
        sprite->x -= 32;
        if (sprite->x < popup->left)
            sprite->x = popup->left;
        sprite->y += 32;
        if (sprite->y > popup->bottom)
            sprite->y = popup->bottom;
        sprite = &popup->tiles[8];
        sprite->x += 32;
        if (sprite->x > popup->right)
            sprite->x = popup->right;
        sprite->y += 32;
        if (sprite->y > popup->bottom)
            sprite->y = popup->bottom;
        sprite = &popup->tiles[1];
        sprite->x = popup->tiles[0].x + 16;
        sprite->y = popup->tiles[0].y;
        sprite->width = popup->tiles[2].x - sprite->x;
        sprite = &popup->tiles[3];
        sprite->x = popup->tiles[0].x;
        sprite->y = popup->tiles[0].y + 16;
        sprite->height = popup->tiles[6].y - sprite->y;
        sprite = &popup->tiles[4];
        sprite->x = popup->tiles[0].x + 16;
        sprite->y = popup->tiles[0].y + 16;
        sprite->width = popup->tiles[2].x - sprite->x;
        sprite->height = popup->tiles[6].y - sprite->y;
        sprite = &popup->tiles[5];
        sprite->x = popup->tiles[2].x;
        sprite->y = popup->tiles[2].y + 16;
        sprite->height = popup->tiles[8].y - sprite->y;
        sprite = &popup->tiles[7];
        sprite->x = popup->tiles[6].x + 16;
        sprite->y = popup->tiles[6].y;
        sprite->width = popup->tiles[8].x - sprite->x;
        switch (popup->type) {
        case 0:
        default:
            if (popup->tiles[0].x == popup->left) {
                *popup->ready = 1;
                popup->showText = 1;
                ++popup->step;
            }
        }
        break;
    case 2:
        if (popup->closing) {
            popup->showText = 0;
            ++popup->step;
        }
        break;
    case 3:
        // The final acknowledgement is guarded by a constant true test.
        if (1) {
            *popup->ready = 1;
            destroyTask(popup);
            --activeMessageWindows;
        }
        break;
    default:
        return;
    }
    drawMessageWindow<Kind>(popup);
}

#define DRAW_WINDOW_FRAME()                                                     \
    MessageWindow *popup = (MessageWindow *)task;                               \
    SpritePacket second, border;                                                \
    int slot;                                                                   \
    SpritePacket *out;                                                          \
    SpriteLayout *block;                                                        \
    packetCursor = resetPacketBlend(packetCursor);                              \
    for (slot = 0; slot < 9; ++slot) {                                          \
        block = &popup->tiles[slot];                                            \
        out = &border;                                                          \
        buildSprite(out, block);                                                \
        out->uv[1].u = ((block->u + 16) << 4) - 8;                              \
        out->uv[1].v = ((block->v + 16) << 4) - 8;                              \
        packetCursor = setPacketTexture(packetCursor, out->texture);             \
        packetCursor = submitSprite(packetCursor, out);                          \
    }
#define SUBMIT_CAPTION()                                                        \
    out = &second;                                                              \
    packetCursor = setPacketTexture(packetCursor, out->texture);                 \
    packetCursor = submitSprite(packetCursor, out)

template <>
void drawMessageWindow<PausePrompt>(void *task)
{
    DRAW_WINDOW_FRAME();
    if (popup->showText) {
        if (currentStage == 28 && pauseSelection == 1)
            buildSprite(&second, &stage28Question);
        else
            buildSprite(&second, &pauseQuestions[pauseSelection]);
        SUBMIT_CAPTION();
        buildSprite(&second, &pauseButtonArt);
        SUBMIT_CAPTION();
    }
    packetCursor = packetState(packetCursor, 0);
}

template <>
void drawMessageWindow<ExitPrompt>(void *task)
{
    DRAW_WINDOW_FRAME();
    if (popup->showText) {
        buildSprite(&second, &exitQuestion);
        SUBMIT_CAPTION();
    }
    packetCursor = packetState(packetCursor, 0);
}

template MessageWindow *openMessageWindow<PausePrompt>(const WindowLayout *, int *);
template MessageWindow *openMessageWindow<ExitPrompt>(const WindowLayout *, int *);
