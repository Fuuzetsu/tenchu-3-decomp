#pragma once

#include "sprite.h"

enum { ErrorTexture = 264 };

struct DialogBox {
    int frame, duration;
    unsigned depth;
    const SpriteLayout *layout;
};

void openDialog(DialogBox *box, const SpriteLayout *layout, unsigned depth, int frames);
int drawDialog(DialogBox *box);

enum { NoWarning, DiscWarning, ControllerWarning };
void initWarningTexture();
void setWarning(int warning);
void drawWarning();
