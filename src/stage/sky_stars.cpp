#include "draw_queue.h"
#include "effect_queue.h"
#include "linkage.h"
#include "sky_render.h"

DATA_SECTION int effectViewIndex = 0;
DATA_SECTION Vec4 skyStars[32] = {
    {-1274, -1338.3f, -765.5f, 7},
    {-1155.5f, -1532.1f, 563.6f, 7},
    {-1704.4f, -449.9f, 944.8f, 5},
    {-673.1f, -1658.1f, -893.2f, 5},
    {1378.1f, -1338.3f, -556.8f, 9},
    {1348, -483.8f, 1395.9f, 10},
    {-757.5f, -1554.3f, -1005.2f, 8},
    {-642.2f, -1854.4f, 385.9f, 7},
    {-422.8f, -684, 1831.2f, 6},
    {-477.4f, -1000, -1665, 8},
    {962.1f, -1089.3f, -1374, 5},
    {-1656.4f, -584.7f, -956.3f, 6},
    {-700.7f, -1118.4f, -1502.7f, 8},
    {848, -1749.2f, -470.1f, 9},
    {-724.8f, -1827.1f, 369.3f, 5},
    {1388.5f, -845.2f, 1165.1f, 5},
    {1241.3f, -1203.6f, 1005.2f, 6},
    {301.2f, -1714.3f, 985.1f, 7},
    {756.7f, -1677.3f, -783.6f, 5},
    {686.7f, -1364, -1291.5f, 5},
    {888.9f, -1696.1f, 577.2f, 5},
    {497.6f, -1696.1f, 935.8f, 5},
    {640.1f, -1841, 448.2f, 7},
    {-95.6f, -813.5f, -1824.6f, 7},
    {-403.2f, -1364, -1406, 7},
    {569.5f, -969.6f, -1653.9f, 10},
    {1097.5f, -716.7f, -1510.6f, 9},
    {1482.7f, -1338.3f, -103.7f, 8},
    {1412.9f, -1364, 378.6f, 5},
    {-936.6f, -517.6f, -1689.6f, 5},
    {777.9f, -1827.1f, 237.8f, 7},
    {60.5f, -1000, 1731, 7}
};

void drawSkyStars(int layer, int viewport)
{
    ApiMatrix view, world, projection;
    TexturedPoint v[4];
    Vec4 eye;
    int i;
    if (viewport < 2)
        effectViewIndex = 0;
    else
        effectViewIndex = 1;
    effectView(effectViewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1.0f;
    v[0].x = v[2].x = 0.0f;
    v[0].y = v[1].y = 0.0f;
    v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;
    v[0].u = v[2].u = 160.5f / 256.0f;
    v[1].u = v[3].u = 191.5f / 256.0f;
    v[0].v = v[1].v = 96.5f / 256.0f;
    v[2].v = v[3].v = 127.5f / 256.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = 0xff408080;
    if (viewport < 2)
        copyVector(&eye, &primaryCamera->eye);
    else
        copyVector(&eye, &secondaryCamera->eye);
    for (i = 0; i < 32; ++i) {
        world.rows[3].x = eye.x + skyStars[i].x;
        world.rows[3].y = -(eye.y + skyStars[i].y);
        world.rows[3].z = eye.z + skyStars[i].z;
        v[1].x = v[3].x = skyStars[i].w * 2.0f;
        v[2].y = v[3].y = skyStars[i].w * 2.0f;
        SetRenderState(AlphaTestEnable, 1);
        SetRenderState(SourceBlend, SourceAlpha);
        SetRenderState(DestinationBlend, BlendOne);
        SetRenderState(CullMode, 0);
        GetTransform(ProjectionSlot, &projection);
        drawQueue.bindBase(2);
        SetVertexShader(WorldTextureFormat);
        SetTransform(WorldSlot, &world);
        SetTransform(ProjectionSlot, &skyProjection[viewport]);
        DrawPrimitiveUP(TriangleStrip, 2, v, sizeof(TexturedPoint));
        SetTransform(ProjectionSlot, &projection);
    }
}
