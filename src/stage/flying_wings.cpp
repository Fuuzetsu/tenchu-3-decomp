#include "effect_render.h"
#include "effect_vertices.h"
#include "flying_effects.h"
#include "linkage.h"
#include "screen.h"
#include "stage.h"
#include "view.h"

DATA_SECTION Vec4 mothWings[2][4] = {
    {{-3.5f, 3, 0, 1}, {0, -1, 5, 1}, {0, -1, -5, 1}, {3.5f, 3, 0, 1}},
    {{-4, -2, 0, 1}, {0, 1, 5, 1}, {0, 1, -5, 1}, {4, -2, 0, 1}}
};
DATA_SECTION unsigned short mothUV[8] = {3592, 1016, 3592, 520, 4088, 1016, 3592, 1016};
DATA_SECTION Vec4 batWings[2][4] = {
    {{-14, 12, 0, 1}, {0, -4, 20, 1}, {0, -4, -20, 1}, {14, 12, 0, 1}},
    {{-16, -8, 0, 1}, {0, 4, 20, 1}, {0, 4, -20, 1}, {16, -8, 0, 1}}
};
DATA_SECTION unsigned short batUV[8] = {1544, 8, 2040, 8, 1544, 504, 2040, 504};

#define WINGS mothWings
#define UV mothUV
#define COLOR 0x80606060
#define TEXTURE 1
void drawMoth(void *task)
#include "flying_wings.inl"

#define WINGS batWings
#define UV batUV
#define COLOR 0xc0141414
#define TEXTURE 4
void drawBat(void *task)
#include "flying_wings.inl"
