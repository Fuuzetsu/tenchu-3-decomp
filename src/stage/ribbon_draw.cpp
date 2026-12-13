#include "attachment.h"
#include "controller.h"
#include "effect_render.h"
#include "effect_vertices.h"
#include "screen.h"
#include "screen_capture.h"

extern int effectViewIndex;

#define SAMPLE_EDGE(edge, first, last)                                       \
    cubicSpline(&s.point, s.t, &ribbon->edge[first], &ribbon->edge[segment], \
                &ribbon->edge[segment + 1], &ribbon->edge[last])

void drawSolidRibbon(AttachmentRibbon *ribbon, EquipmentAttachment *item)
{
    ApiMatrix view, world;
    int segment;
    struct {
        ScreenPoint vertex;
        short alpha, unused;
        Vec4 point;
        float t;
        int index;
    } s;
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    world.rows[3].w = 1;
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS(drawSolidStrip));
    appendEffectFloat(0.0f);
    appendEffectWord(WorldColorFormat);
    appendEffectWord(sizeof(ScreenPoint));
    appendEffectMatrix(&world);
    for (segment = 0; segment < 7; ++segment) {
        for (s.index = 0; s.index < ribbon->subdivisions * 2; ++s.index) {
#include "ribbon_sample.inl"
            if (s.index % 2)
                s.alpha = 0;
            else
                s.alpha = (short)(26.0f - (segment * 16 + s.index) * 26.0f / 128);
            s.vertex.x = FLOAT_COMPONENT(s.point.x);
            s.vertex.y = -s.point.y;
            s.vertex.z = FLOAT_COMPONENT(s.point.z);
            s.vertex.color = (s.alpha << 24) | 0x707080;
            APPEND_SOLID_VERTEX(s.vertex);
        }
    }
    appendEffectWord(s.index * segment);
    endEffect();
}

void drawCaptureRibbon(AttachmentRibbon *ribbon, EquipmentAttachment *item)
{
    ApiMatrix projection, view, world;
    ApiVector4 point;
    effectProjection(effectViewIndex, &projection);
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    world.rows[3].w = 1;
    beginEffect(effectViewIndex);
    switch (item->id) {
    case 35:
        appendEffectWord(EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, InverseSourceAlpha>)));
        break;
    default:
        appendEffectWord(EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, BlendOne>)));
    }
    appendEffectFloat(0.0f);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    {
        int segment;
        struct {
            float divisor, views;
            TexturedPoint vertex;
            Vec4 point;
            float t;
            int index;
        } s;
        int half;
        float lastV[2], lastU[2];
        for (segment = 0; segment < 7; ++segment) {
            for (s.index = 0; s.index < ribbon->subdivisions * 2; ++s.index) {
#include "ribbon_sample.inl"
                s.vertex.x = FLOAT_COMPONENT(s.point.x);
                s.vertex.y = -s.point.y;
                s.vertex.z = FLOAT_COMPONENT(s.point.z);
                if (gameFlags & SplitScreen)
                    s.views = 2.0f;
                else
                    s.views = 1.0f;
                s.divisor = FLOAT_COMPONENT(s.views);
                half = effectViewIndex;
                if (onlineSessionActive()) {
                    s.divisor = 1.0f;
                    half = 0;
                }
                point.x = s.vertex.x = FLOAT_COMPONENT(s.point.x);
                point.y = s.vertex.y = -s.point.y;
                point.z = s.vertex.z = FLOAT_COMPONENT(s.point.z);
                point.w = 1;
                apiTransform4(&point, &point, &world);
                apiTransform4(&point, &point, &view);
                apiTransform4(&point, &point, &projection);
                if (point.w != 0.0f) {
                    point.x /= point.w;
                    point.y /= point.w;
                }
                point.x = captureWidth / 4.0f * point.x + captureWidth / 4.0f + half * (captureWidth / 2.0f);
                point.y = -(captureHeight / 2.0f) * point.y + captureHeight / 2.0f;
                // Each edge samples the preceding vertex's screen position.
                if (segment == 0 && s.index < 2) {
                    s.vertex.u = point.x * 2.0f / s.divisor;
                    s.vertex.v = FLOAT_COMPONENT(point.y);
                    lastU[s.index] = FLOAT_COMPONENT(s.vertex.u);
                    lastV[s.index] = FLOAT_COMPONENT(s.vertex.v);
                } else {
                    s.vertex.u = FLOAT_COMPONENT(lastU[s.index % 2]);
                    s.vertex.v = FLOAT_COMPONENT(lastV[s.index % 2]);
                    lastU[s.index % 2] = point.x * 2.0f / s.divisor;
                    lastV[s.index % 2] = FLOAT_COMPONENT(point.y);
                }
                switch (item->id) {
                case 4: case 6: s.vertex.color = 0xff5060b0; break;
                case 7: s.vertex.color = 0xd84e9450; break;
                case 35: s.vertex.color = 0x80404040; break;
                default: s.vertex.color = 0xff808080;
                }
                APPEND_WORLD_VERTEX(s.vertex);
            }
        }
        appendEffectWord(s.index * segment);
    }
    endEffect();
}
