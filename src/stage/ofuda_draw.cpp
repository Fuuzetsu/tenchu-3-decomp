#include "effect_render.h"
#include "effect_vertices.h"
#include "ofuda.h"
#include "screen.h"

extern int effectViewIndex;

void drawOfudaEnd(void *task)
{
    FallingOfuda *ofuda = (FallingOfuda *)task;
    int numScreens = 1, screen;
    if (!ofuda->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderOfudaEnd(ofuda);
        if (ofuda->life < 30)
            renderOfudaSmoke(ofuda, &ofuda->smoke, screen);
    }
}

void renderOfudaEnd(FallingOfuda *ofuda)
{
    ApiMatrix world, view;
    ApiVector4 center(0, 0, 0, 1);
    TexturedPoint corners[4];
    int corner;
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    for (corner = 0; corner < 4; ++corner) {
        corners[corner].x = ofuda->corners[corner].x;
        corners[corner].y = -ofuda->corners[corner].y;
        corners[corner].z = ofuda->corners[corner].z;
        center.x += ofuda->corners[corner].x;
        center.y += -ofuda->corners[corner].y;
        center.z += ofuda->corners[corner].z;
    }
    center /= 4;
    center.w = 1;
    corners[0].u = 0.126f;
    corners[0].v = 0.376f;
    corners[1].u = 0.249f;
    corners[1].v = 0.376f;
    corners[2].u = 0.126f;
    corners[2].v = 0.749f;
    corners[3].u = 0.249f;
    corners[3].v = 0.749f;
    corners[0].color = corners[1].color = corners[2].color = corners[3].color =
        (unsigned(ofuda->alpha) << 24) | 0x808080;
    apiTransform4(&center, &center, &world);
    apiTransform4(&center, &center, &view);
    if (rejectEffect(effectViewIndex, center))
        return;
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    appendEffectFloat(center.z);
    appendEffectWord(2);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    APPEND_QUAD(corners, APPEND_WORLD_VERTEX);
    endEffect();
}

void renderOfudaSmoke(FallingOfuda *ofuda, OfudaSmoke *smoke, int screen)
{
    ApiMatrix world, view;
    ApiVector4 center;
    TexturedPoint v[4];
    int i;
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
    for (i = 0; i < 32; ++i) {
        if (!smoke->phase[i])
            continue;
        if (!smoke->life[i])
            continue;
        center = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(smoke->position[i].x);
        world.rows[3].y = -smoke->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(smoke->position[i].z);
        v[0].x = -cosine(smoke->angle[i]) * smoke->size[i];
        v[0].y = -sine(smoke->angle[i]) * smoke->size[i];
        v[1].x = sine(smoke->angle[i]) * smoke->size[i];
        v[1].y = -cosine(smoke->angle[i]) * smoke->size[i];
        v[2].x = -sine(smoke->angle[i]) * smoke->size[i];
        v[2].y = cosine(smoke->angle[i]) * smoke->size[i];
        v[3].x = cosine(smoke->angle[i]) * smoke->size[i];
        v[3].y = sine(smoke->angle[i]) * smoke->size[i];
        v[0].u = v[2].u = (smoke->tile[i] * 32.0f + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        if (i < 16)
            v[0].color = unsigned(smoke->alpha[i]) << 24;
        else if (ofuda->mode == 0)
            v[0].color = (unsigned(smoke->alpha[i]) << 24) | 0x101040;
        else if (ofuda->mode == 1)
            v[0].color = (unsigned(smoke->alpha[i]) << 24) | 0x401010;
        else if (ofuda->mode == 2)
            v[0].color = (unsigned(smoke->alpha[i]) << 24) | 0x104010;
        else
            v[0].color = (unsigned(smoke->alpha[i]) << 24) | 0x965aeb;
        v[1].color = v[2].color = v[3].color = v[0].color;
        apiTransform4(&center, &center, &world);
        apiTransform4(&center, &center, &view);
        if (rejectEffect(screen, center))
            continue;
        beginEffect(screen);
        if (i < 16)
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
        else
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(center.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
