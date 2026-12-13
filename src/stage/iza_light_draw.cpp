#include "cut_quad.h"
#include "iza_light.h"
#include "screen.h"

extern int effectViewIndex;

void drawIzaTrail(IzaLight *effect, IzaTrail *trail)
{
    int numScreens = 1, screen;
    if (!trail->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen)
        renderIzaTrail(effect, trail, screen);
}

void renderIzaTrail(IzaLight *effect, IzaTrail *trail, int screen)
{
    ApiMatrix billboard, viewMatrix;
    ApiVector4 test;
    TexturedPoint face[4];
    int slot;
    effectView(screen, &viewMatrix);
    apiInverse(&billboard, 0, &viewMatrix);
    billboard.rows[3].w = 1;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].u = face[2].u = 224.5f / 256;
    face[1].u = face[3].u = 256.5f / 256;
    face[0].v = face[1].v = 64.5f / 256;
    face[2].v = face[3].v = 95.5f / 256;
    for (slot = 0; slot < 20; ++slot) {
        Vec4 position;
        scaleXYZ(&position, &effect->span, trail->fraction[slot]);
        addVector(&position, &effect->start, &position);
        billboard.rows[3].x = FLOAT_COMPONENT(position.x);
        billboard.rows[3].y = -position.y;
        billboard.rows[3].z = FLOAT_COMPONENT(position.z);
        face[0].x = -8;
        face[0].y = -8;
        face[1].x = 8;
        face[1].y = -8;
        face[2].x = -8;
        face[2].y = 8;
        face[3].x = 8;
        face[3].y = 8;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(trail->alpha) << 24) | 0x802020;
        test = ApiVector4(0, 0, 0, 1);
        QUEUE_EFFECT_QUAD(screen, billboard, viewMatrix, test, face, drawTextureQuad<BlendOne>, 6, continue);
    }
}

void drawIzaArcs(IzaLight *effect, IzaArcs *bolt)
{
    int numScreens = 1, screen;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderIzaLines(effect, bolt);
        renderIzaPoints(effect, bolt, screen);
    }
}

void renderIzaLines(IzaLight *effect, IzaArcs *bolt)
{
    ApiMatrix base;
    int arc, k, lineCount;
    apiIdentity(&base);
    for (arc = 0; arc < 3; ++arc) {
        if (!bolt->phase[arc])
            continue;
        if (!bolt->life[arc])
            continue;
        beginEffect(effectViewIndex);
        appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
        appendEffectFloat(0);
        appendEffectWord(WorldColorFormat);
        appendEffectWord(sizeof(ScreenPoint));
        appendEffectMatrix(&base);
        for (k = 0, lineCount = 0; k < 7; ++k) {
            ScreenPoint line[2];
            line[0].x = FLOAT_COMPONENT(bolt->point[arc][k].x);
            line[1].x = FLOAT_COMPONENT(bolt->point[arc][k + 1].x);
            line[0].y = -bolt->point[arc][k].y;
            line[1].y = -bolt->point[arc][k + 1].y;
            line[0].z = FLOAT_COMPONENT(bolt->point[arc][k].z);
            line[1].z = FLOAT_COMPONENT(bolt->point[arc][k + 1].z);
            unsigned char fade[2];
            fade[0] = (unsigned char)((8 - k) * 14);
            fade[1] = (unsigned char)((8 - k - 1) * 14);
            line[0].color = (unsigned(fade[0]) << 24) | 0x802020;
            line[1].color = (unsigned(fade[1]) << 24) | 0x802020;
            APPEND_SOLID_VERTEX(line[0]);
            APPEND_SOLID_VERTEX(line[1]);
            ++lineCount;
        }
        appendEffectWord(lineCount);
        endEffect();
    }
}

void renderIzaPoints(IzaLight *effect, IzaArcs *bolt, int screen)
{
    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    int slot;
    effectView(screen, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    face[0].u = face[2].u = 224.5f / 256;
    face[1].u = face[3].u = 255.5f / 256;
    face[0].v = face[1].v = 64.5f / 256;
    face[2].v = face[3].v = 95.5f / 256;
    face[0].color = face[1].color = face[2].color = face[3].color = 0x04802020;
    for (slot = 0; slot < 3; ++slot) {
        if (!bolt->phase[slot])
            continue;
        if (!bolt->life[slot])
            continue;
#include "arc_points.inl"
    }
}
