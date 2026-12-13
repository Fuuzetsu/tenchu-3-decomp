#include "effect_render.h"
#include "effect_vertices.h"
#include "waterfall.h"

void renderFallStream(FallStream *fall, int layer)
{
    ApiMatrix world, view;
    ApiVector4 point;
    float wave[2];
    effectView(0, &view);
    apiIdentity(&world);
    wave[0] = sine(wrapAngle(fall->wave[0] / fall->period * 6.2831855f)) * 5;
    wave[1] = sine(wrapAngle(fall->wave[1] / fall->period * 6.2831855f)) * 5;
    if (layer) {
        wave[0] += 5;
        wave[1] += 5;
    }
    for (int i = 0; i < fall->rows - 1; ++i) {
        for (int j = 0; j < 4; ++j) {
            Vec4 corners[4];
            copyVector(&corners[0], &fall->path[i]);
            copyVector(&corners[1], &fall->path[i]);
            copyVector(&corners[2], &fall->path[i + 1]);
            copyVector(&corners[3], &fall->path[i + 1]);
            switch (j) {
            case 0:
                corners[0].x -= fall->width[i];
                corners[1].x -= fall->width[i] * 0.5f;
                corners[2].x -= fall->width[i + 1];
                corners[3].x -= fall->width[i + 1] * 0.5f;
                break;
            case 1:
                corners[0].x -= fall->width[i] * 0.5f;
                corners[2].x -= fall->width[i + 1] * 0.5f;
                break;
            case 2:
                corners[1].x += fall->width[i] * 0.5f;
                corners[3].x += fall->width[i + 1] * 0.5f;
                break;
            case 3:
                corners[0].x += fall->width[i] * 0.5f;
                corners[1].x += fall->width[i];
                corners[2].x += fall->width[i + 1] * 0.5f;
                corners[3].x += fall->width[i + 1];
            }
            // Alternating the winding keeps the two wave heights continuous.
            if ((i % 2 && j % 2) || (!(i % 2) && !(j % 2))) {
                Vec4 swap;
                copyVector(&swap, &corners[0]);
                copyVector(&corners[0], &corners[1]);
                copyVector(&corners[1], &swap);
                copyVector(&swap, &corners[2]);
                copyVector(&corners[2], &corners[3]);
                copyVector(&corners[3], &swap);
            }
            corners[0].y += wave[0];
            corners[1].y += wave[1];
            corners[2].y += wave[1];
            corners[3].y += wave[0];
            if (layer) {
                corners[0].x -= 30;
                corners[1].x -= 30;
                corners[2].x -= 30;
                corners[3].x -= 30;
            }
            int k;
            TexturedPoint v[4];
            int clipped[4];
            for (k = 0; k < 4; ++k) {
                v[k].x = corners[k].x;
                v[k].y = -corners[k].y;
                v[k].z = corners[k].z;
                point.x = FLOAT_COMPONENT(v[k].x);
                point.y = FLOAT_COMPONENT(v[k].y);
                point.z = FLOAT_COMPONENT(v[k].z);
                point.w = 1;
                apiTransform4(&point, &point, &world);
                apiTransform4(&point, &point, &view);
                clipped[k] = rejectEffect(0, point);
            }
            if ((i % 2 && j % 2) || (!(i % 2) && !(j % 2))) {
                v[0].u = (j + 1) * 0.078125f;
                v[1].u = j * 0.078125f;
                v[2].u = (j + 1) * 0.078125f;
                v[3].u = j * 0.078125f;
            } else {
                v[0].u = j * 0.078125f;
                v[1].u = (j + 1) * 0.078125f;
                v[2].u = j * 0.078125f;
                v[3].u = (j + 1) * 0.078125f;
            }
            v[0].v = fall->scroll[layer] / 256 + (i % 20) * 0.05f;
            v[1].v = fall->scroll[layer] / 256 + (i % 20) * 0.05f;
            v[2].v = fall->scroll[layer] / 256 + (i % 20 + 1) * 0.05f;
            v[3].v = fall->scroll[layer] / 256 + (i % 20 + 1) * 0.05f;
            v[0].color = v[1].color = v[2].color = v[3].color = 0x40666678;
            if (clipped[0] && clipped[1] && clipped[2] && clipped[3])
                continue;
            beginEffect(0);
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
            appendEffectFloat(point.z);
            appendEffectWord(235);
            appendEffectWord(WorldTextureFormat);
            appendEffectWord(sizeof(TexturedPoint));
            appendEffectMatrix(&world);
            APPEND_QUAD(v, APPEND_WORLD_VERTEX);
            endEffect();
        }
    }
}
