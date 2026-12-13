#include "effect_render.h"
#include "effect_surface.h"
#include "effect_vertices.h"
#include "spotlight.h"

// All five samples are transformed, including when a corner is visible.
// The center is also the depth key.
#define TEST_SPOT_POINT(first) \
    point.w = 1; \
    apiTransform4(&point, &point, &world); \
    apiTransform4(&point, &point, &view); \
    outside[first] = rejectEffect(0, point)

#define TEST_SPOT_CORNER(first) \
    point.x = FLOAT_COMPONENT(vertices[first].x); \
    point.y = FLOAT_COMPONENT(vertices[first].y); \
    point.z = FLOAT_COMPONENT(vertices[first].z); \
    TEST_SPOT_POINT(first)

#define AVERAGE_AXIS(axis) \
    ((vertices[0].axis + vertices[1].axis + vertices[2].axis + vertices[3].axis) / 4)

#define CLIP_SPOT_FACE() \
    int outside[5]; \
    TEST_SPOT_CORNER(0); \
    TEST_SPOT_CORNER(1); \
    TEST_SPOT_CORNER(2); \
    TEST_SPOT_CORNER(3); \
    point.x = AVERAGE_AXIS(x); \
    point.y = AVERAGE_AXIS(y); \
    point.z = AVERAGE_AXIS(z); \
    TEST_SPOT_POINT(4); \
    if (outside[0] && outside[1] && outside[2] && outside[3] && outside[4]) \
        continue

void renderSpotCone(Spotlight *light, SpotCone *cone)
{
    ScreenPoint vertices[4];
    vertices[0].color = vertices[1].color = toARGB(((light->color >> 1) & 0xff000000) | (light->color & 0xffffff));
    vertices[2].color = vertices[3].color = toARGB(light->color & 0xffffff);
    ApiMatrix view, world;
    effectView(0, &view);
    apiIdentity(&world);
    for (int i = 0; i < 6; ++i) {
        int first = i % 6;
        int second = (i + 1) % 6;
        vertices[0].setPosition(cone->nearEdge[first].x, -cone->nearEdge[first].y, cone->nearEdge[first].z);
        vertices[1].setPosition(cone->nearEdge[second].x, -cone->nearEdge[second].y, cone->nearEdge[second].z);
        vertices[2].setPosition(cone->farEdge[first].x, -cone->farEdge[first].y, cone->farEdge[first].z);
        vertices[3].setPosition(cone->farEdge[second].x, -cone->farEdge[second].y, cone->farEdge[second].z);
        ApiVector4 point(0, 0, 0, 1);
        CLIP_SPOT_FACE();
        beginEffect(0);
        appendEffectWord(EFFECT_ADDRESS((drawSolidFace<TriangleStrip, BlendOne>)));
        appendEffectFloat(point.z);
        appendEffectWord(WorldColorFormat);
        appendEffectWord(sizeof(ScreenPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(vertices, APPEND_SOLID_VERTEX);
        endEffect();
    }
}

#define SPIRAL_LAYER
void renderSpotSpiral(Spotlight *light, SpotSpiral *layer)
#include "spotlight_sprites.inl"
#undef SPIRAL_LAYER

void renderSpotRings(Spotlight *light, SpotRings *layer)
#include "spotlight_sprites.inl"
