#include "crystal.h"
#include "cut_quad.h"
#include "stage.h"
#include "view.h"

void renderGlisten(Glisten *effect)
{
    ApiMatrix world, view;
    ApiVector4 point(0, 0, 0, 1);
    TexturedPoint v[4];
    if (!effect->phase)
        return;
#define GLINT(field) effect->field
#define GROUND_GLINT
#define SKIP_GLINT return
#include "crystal_quads.inl"
}

void renderCrystals(Crystals *effect)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    v[0].v = v[1].v = 64.5f / 256;
    v[2].v = v[3].v = 95.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color = 0x349676bc;
    for (int i = 0; i < 30; ++i) {
        if (distanceSquared(&effect->center[i], &primaryCamera->eye) > 9000000)
            continue;
        if (!positionIsActive(&effect->center[i]))
            continue;
        for (int j = 0; j < 1; ++j) {
            if (!effect->phase[i][j])
                continue;
            point = ApiVector4(0, 0, 0, 1);
#define GLINT(field) effect->field[i][j]
#define SKIP_GLINT continue
#include "crystal_quads.inl"
        }
    }
}
