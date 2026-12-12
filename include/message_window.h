#pragma once

#include "sprite.h"
#include "task.h"

struct WindowLayout {
    int type;
    short x, y, width, height;
    int depth;
};

struct MessageWindow : Task {
    int *ready;
    int closing, unknown28, step;
    short centerX, centerY, left, top, right, bottom;
    float unknown3c, unknown40;
    short unknown44;
    signed char showText, unknown47;
    int type, unknown4c;
    SpriteLayout tiles[9];
};

enum MessageKind { PausePrompt, ExitPrompt };

template <MessageKind Kind>
MessageWindow *openMessageWindow(const WindowLayout *layout, int *ready);
void closeMessageWindow(MessageWindow *window);
int messageWindowCount();
extern int pauseSelection;
