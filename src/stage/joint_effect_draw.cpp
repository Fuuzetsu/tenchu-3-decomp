#include "effect_render.h"
#include "effect_vertices.h"
#include "draw_queue.h"
#include "paired_effect.h"
#include "controller.h"
#include "linkage.h"

extern int effectViewIndex;

#define VIEW_BOUNDS(v) \
    if (onlineSessionActive()) { \
        v[0].x = v[2].x = 0; \
        v[1].x = v[3].x = 640; \
    } else { \
        v[0].x = v[2].x = effectViewIndex * 320.0f; \
        v[1].x = v[3].x = (effectViewIndex + 1) * 320.0f; \
    } \
    v[0].y = v[1].y = 0; \
    v[2].y = v[3].y = 480

#define BACKGROUND_VERTEX(p) \
    appendEffectPosition((p).x, (p).y, (p).z); \
    appendEffectFloat((p).rhw); \
    appendEffectWord((p).color)

#define DRAW_TEXTURED_LAYER(blend, texture) \
    beginEffect(effectViewIndex); \
    appendEffectWord(EFFECT_ADDRESS(drawOrthoTexture<blend>)); \
    appendEffectFloat(0); \
    appendEffectWord(texture); \
    appendEffectWord(TextureFormat); \
    appendEffectWord(sizeof(TextureVertex)); \
    appendEffectMatrix(&world); \
    APPEND_QUAD(v, APPEND_SCREEN_VERTEX); \
    endEffect()

void renderJointOverlay(PlayerJointEffect *mist)
{
    ApiMatrix world;
    ColorVertex background[4];
    TextureVertex v[4];
    int slot;
#include "joint_overlay.inl"
}

// This version of the second view runs directly from the frame loop.
extern "C" void *memset(void *dest, int value, unsigned size);
DATA_SECTION PlayerJointEffect jointPlaybackMist;

void resetJointPlaybackMist()
{
    memset(&jointPlaybackMist, 0, sizeof(jointPlaybackMist));
}

#undef VIEW_BOUNDS
#define VIEW_BOUNDS(v) \
    v[0].x = v[2].x = 0; \
    v[1].x = v[3].x = 640; \
    v[0].y = v[1].y = 0; \
    v[2].y = v[3].y = 480

void updateJointPlaybackMist()
{
    PlayerJointEffect *mist = &jointPlaybackMist;
    ApiMatrix world;
    int slot;
    effectViewIndex = 1;
#define JOINT_MIST_SLOTS 50
#include "joint_mist.inl"
    {
        ColorVertex background[4];
        TextureVertex v[4];
#define FULL_JOINT_VIEW
#include "joint_overlay.inl"
    }
}
