#pragma once

struct WindowLayout {
    int type;
    short x, y, width, height;
    unsigned color;
};

struct MessageWindow;
MessageWindow *openMessageWindow(const WindowLayout *layout, int *ready);
void closeMessageWindow(MessageWindow *window);
