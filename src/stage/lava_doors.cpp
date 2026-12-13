#include "cut_quad.h"
#include "lava.h"
#include "linkage.h"
#include "stage.h"

DATA_SECTION Vec4 lavaDoorCenters[10] = {
    {1350, -1900, -2000, 1},
    {2100, -1900, -1700, 1},
    {1550, -1900, -2200, 1},
    {2250, -1900, -3100, 1},
    {2550, -1900, -3400, 1},
    {1700, -1400, -4050, 1},
    {3720, -1400, -4250, 1},
    {1050, -3900, -3595, 1},
    {650, -3900, -3595, 1},
    {550, -3900, -3000, 1}
};

LavaDoors *startLavaDoors()
{
    float radius = 90;
    LavaDoors *current = (LavaDoors *)createTask(drawLavaDoors, 20000, sizeof(LavaDoors), "7door");
    int door, j;
    if (current) {
        current->alternate = drawLavaDoors;
        current->group = 17;
        for (door = 0; door < 10; ++door) {
            for (j = 0; j < 4; ++j) {
                copyVector(&current->corners[door][j], &lavaDoorCenters[door]);
                switch (j) {
                case 0:
                    current->corners[door][j].x -= radius;
                    current->corners[door][j].z -= radius;
                    break;
                case 1:
                    current->corners[door][j].x += radius;
                    current->corners[door][j].z -= radius;
                    break;
                case 2:
                    current->corners[door][j].x -= radius;
                    current->corners[door][j].z += radius;
                    break;
                case 3:
                    current->corners[door][j].x += radius;
                    current->corners[door][j].z += radius;
                    break;
                }
                current->corners[door][j].y += 147;
            }
        }
    }
    return current;
}

void drawLavaDoors(void *data)
{
    LavaDoors *current = (LavaDoors *)data;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    renderLavaDoors(current, 0);
    renderLavaDoors(current, 1);
}

void renderLavaDoors(LavaDoors *effect, int shadow)
{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiIdentity(&world);
    v[0].u = 0;
    v[0].v = 0.125f;
    v[1].u = 0.5f;
    v[1].v = 0.125f;
    v[2].u = 0;
    v[2].v = 0.625f;
    v[3].u = 0.5f;
    v[3].v = 0.625f;
    if (shadow)
        v[0].color = v[1].color = v[2].color = v[3].color = 0x80808080;
    else
        v[0].color = v[1].color = v[2].color = v[3].color = 0xbc5f554b;
    for (int i = 0; i < 10; ++i) {
        if (!positionIsActive(&lavaDoorCenters[i]))
            continue;
        int j, clipped[4];
        for (j = 0; j < 4; ++j) {
            v[j].x = effect->corners[i][j].x;
            v[j].y = -effect->corners[i][j].y;
            v[j].z = effect->corners[i][j].z;
            if (shadow) {
                v[j].y -= 1;
                v[j].x -= 2;
            }
            point.x = FLOAT_COMPONENT(v[j].x);
            point.y = FLOAT_COMPONENT(v[j].y);
            point.z = FLOAT_COMPONENT(v[j].z);
            point.w = 1;
            apiTransform4(&point, &point, &world);
            apiTransform4(&point, &point, &view);
            clipped[j] = rejectEffect(0, point);
        }
        if (clipped[0] && clipped[1] && clipped[2] && clipped[3])
            continue;
        beginEffect(0);
        if (shadow)
            appendEffectWord(EFFECT_ADDRESS(subtractTextureQuad));
        else
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(point.z);
        appendEffectWord(4);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
