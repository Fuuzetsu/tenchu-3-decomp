#include "effect_render.h"
#include "effect_vertices.h"
#include "portal.h"
#include "screen_capture.h"

#define PORTAL_RGB(c) ((c & 0xff) << 16) | (c & 0xff00) | ((c & 0xff0000) >> 16)

void renderPortalRings(Portal *portal, PortalRings *rings, int set)
{
    ApiMatrix projection, view, world;
    ApiVector4 point;
    effectProjection(0, &projection);
    effectView(0, &view);
    apiIdentity(&world);
    for (int i = 8; i >= 0; --i) {
        for (int j = 0; j < 6; ++j) {
            TexturedPoint v[4];
            float depth;
            v[0].x = FLOAT_COMPONENT(portal->center[set].x);
            v[0].y = -portal->center[set].y;
            v[0].z = FLOAT_COMPONENT(portal->center[set].z);
            v[1].x = FLOAT_COMPONENT(rings->vertices[i][j].x);
            v[1].y = -rings->vertices[i][j].y;
            v[1].z = FLOAT_COMPONENT(rings->vertices[i][j].z);
            v[2].x = FLOAT_COMPONENT(rings->vertices[i][(j + 1) % 6].x);
            v[2].y = -rings->vertices[i][(j + 1) % 6].y;
            v[2].z = FLOAT_COMPONENT(rings->vertices[i][(j + 1) % 6].z);
            point.x = (v[0].x + v[1].x + v[2].x) / 3;
            point.y = (v[0].y + v[1].y + v[2].y) / 3;
            point.z = (v[0].z + v[1].z + v[2].z) / 3;
            point.w = 1;
            apiTransform4(&point, &point, &world);
            apiTransform4(&point, &point, &view);
            depth = FLOAT_COMPONENT(point.z);
            if (rejectEffect(0, point))
                continue;
            beginEffect(0);
            if (i < 3) {
                for (int k = 0; k < 3; ++k) {
                    point.x = FLOAT_COMPONENT(v[k].x);
                    point.y = FLOAT_COMPONENT(v[k].y);
                    point.z = FLOAT_COMPONENT(v[k].z);
                    point.w = 1;
                    apiTransform4(&point, &point, &world);
                    apiTransform4(&point, &point, &view);
                    apiTransform4(&point, &point, &projection);
                    if (point.w != 0) {
                        point.x /= point.w;
                        point.y /= point.w;
                    }
                    point.x = captureWidth / 4 * point.x + captureWidth / 4;
                    point.y = -(captureHeight / 2) * point.y + captureHeight / 2;
                    v[k].u = randomBelow(20) - 10 + point.x;
                    v[k].v = randomBelow(20) - 10 + point.y;
                    if (v[k].u < 0)
                        v[k].u = 0;
                    else if (v[k].u > captureWidth)
                        v[k].u = FLOAT_COMPONENT(captureWidth);
                    if (v[k].v < 0)
                        v[k].v = 0;
                    else if (v[k].v > captureHeight)
                        v[k].v = FLOAT_COMPONENT(captureHeight);
                }
                v[0].color = v[1].color = v[2].color = v[3].color =
                    (unsigned(rings->alpha[i] + 20) << 24) | 0xffffff;
                appendEffectWord(EFFECT_ADDRESS((drawCaptureMesh<TriangleFan, InverseSourceAlpha>)));
                appendEffectFloat(depth);
            } else if (i < 6) {
                v[0].u = 240.0f / 256;
                v[1].u = 224.5f / 256;
                v[2].u = 255.5f / 256;
                v[0].v = 127.5f / 256;
                v[1].v = v[2].v = 64.5f / 256;
                v[0].color = v[1].color = v[2].color = v[3].color =
                    (unsigned(rings->alpha[i] >> 3) << 24) | PORTAL_RGB(portal->color);
                appendEffectWord(EFFECT_ADDRESS((drawTextureMesh<TriangleFan, BlendOne>)));
                appendEffectFloat(depth);
                appendEffectWord(2);
            } else {
                v[0].u = 176.0f / 256;
                v[1].u = 170.5f / 256;
                v[2].u = 181.5f / 256;
                v[0].v = 80.5f / 256;
                v[1].v = v[2].v = 64.5f / 256;
                v[0].color = v[1].color = v[2].color = v[3].color = PORTAL_RGB(portal->color);
                appendEffectWord(EFFECT_ADDRESS((drawTextureMesh<TriangleFan, BlendOne>)));
                appendEffectFloat(depth);
                appendEffectWord(2);
            }
            appendEffectWord(WorldTextureFormat);
            appendEffectWord(sizeof(TexturedPoint));
            appendEffectMatrix(&world);
            APPEND_WORLD_VERTEX(v[0]);
            APPEND_WORLD_VERTEX(v[1]);
            APPEND_WORLD_VERTEX(v[2]);
            appendEffectWord(3);
            endEffect();
        }
    }
}
