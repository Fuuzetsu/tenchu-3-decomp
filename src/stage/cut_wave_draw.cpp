#include "cut_quad.h"
#include "cut_wave.h"
#include "linkage.h"
#include "view.h"

extern int effectViewIndex;

DATA_SECTION Vec4 waveTriangle[3] = {
    {0, 0, 3, 1}, {-2.6f, 0, -1.5f, 1}, {2.6f, 0, -1.5f, 1}
};

void renderWaveColumns(CutWave *wave, WaveColumns *columns, int screen)
#include "rising_columns_draw.inl"

void renderWaveChips(CutWave *wave, WaveChips *chips)
{
    ApiMatrix world, camera;
    ApiVector4 test;
    effectView(effectViewIndex, &camera);
    apiIdentity(&world);
    for (int i = 0; i < 32; ++i) {
        if (!chips->phase[i])
            continue;
        if (!chips->timer[i])
            continue;
        int corner;
        Vec4 offset;
        Matrix4 worldMatrix;
        ScreenPoint points[3];
        for (corner = 0; corner < 3; ++corner) {
            offset.x = waveTriangle[corner].x + (randomUnit() + -0.5f) * 2;
            offset.y = waveTriangle[corner].y + (randomUnit() + -0.5f) * 2;
            offset.z = waveTriangle[corner].z + (randomUnit() + -0.5f) * 2;
            offset.w = FLOAT_COMPONENT(waveTriangle[corner].w);
            rotateXYZ(&worldMatrix, &identity, &chips->rotation[i]);
            translateMatrix(&worldMatrix, &worldMatrix, &chips->position[i]);
            applyMatrix(&offset, &worldMatrix, &offset);
            points[corner].x = FLOAT_COMPONENT(offset.x);
            points[corner].y = -offset.y;
            points[corner].z = FLOAT_COMPONENT(offset.z);
        }
        points[0].color = (unsigned(chips->alpha[i] * 2) << 24) | 0x101010;
        points[1].color = points[2].color = unsigned(chips->alpha[i] * 2) << 24;
        test.x = (points[0].x + points[1].x + points[2].x) / 3;
        test.y = (points[0].y + points[1].y + points[2].y) / 3;
        test.z = (points[0].z + points[1].z + points[2].z) / 3;
        test.w = 1;
        apiTransform4(&test, &test, &world);
        apiTransform4(&test, &test, &camera);
        beginEffect(effectViewIndex);
        appendEffectWord(EFFECT_ADDRESS((drawSolidFace<TriangleList, InverseSourceAlpha>)));
        appendEffectFloat(test.z);
        appendEffectWord(WorldColorFormat);
        appendEffectWord(sizeof(ScreenPoint));
        appendEffectMatrix(&world);
        APPEND_SOLID_VERTEX(points[0]);
        APPEND_SOLID_VERTEX(points[1]);
        APPEND_SOLID_VERTEX(points[2]);
        endEffect();
    }
}
