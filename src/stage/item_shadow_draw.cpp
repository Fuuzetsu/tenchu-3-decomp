#include "item_manager.h"
#include "cut_quad.h"
#include "screen.h"

void drawItemShadows(void *data)
{
    ItemShadowQueue *queue = (ItemShadowQueue *)data;
    ApiMatrix world, view;
    ApiVector4 point;
    Vec4 offsets[4] = {
        {-5, -6, -5, 0}, {5, -6, -5, 0},
        {-5, -6,  5, 0}, {5, -6,  5, 0}
    };
    int numScreens;
    TexturedPoint v[4];
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        itemShadows = 0;
        return;
    }
    numScreens = gameFlags & SplitScreen ? 2 : 1;
    apiIdentity(&world);
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = 128.5f / 256;
    v[0].v = 32.5f / 256;
    v[1].u = 143.5f / 256;
    v[1].v = 32.5f / 256;
    v[2].u = 128.5f / 256;
    v[2].v = 47.5f / 256;
    v[3].u = 143.5f / 256;
    v[3].v = 47.5f / 256;
    v[0].color = v[1].color = v[2].color = v[3].color = 0xff000000;
    for (int screen = 0; screen < numScreens; ++screen) {
        effectView(screen, &view);
        for (int i = 0; i < queue->count; ++i) {
            ItemShadow *shadow = queue->entries[i];
            for (int j = 0; j < 4; ++j) {
                Vec4 position;
                addDisplacement(&position, &shadow->center, &offsets[j]);
                v[j].x = FLOAT_COMPONENT(position.x);
                v[j].y = -position.y;
                v[j].z = FLOAT_COMPONENT(position.z);
            }
            // The original uses the sum for both rows, alternating by column.
            v[0].y += shadow->riseX + shadow->riseZ;
            v[1].y += -(shadow->riseX + shadow->riseZ);
            v[2].y += shadow->riseX + shadow->riseZ;
            v[3].y += -(shadow->riseX + shadow->riseZ);
            point.x = (v[0].x + v[1].x + v[2].x + v[3].x) / 4;
            point.y = (v[0].y + v[1].y + v[2].y + v[3].y) / 4;
            point.z = (v[0].z + v[1].z + v[2].z + v[3].z) / 4;
            point.w = 1;
            QUEUE_EFFECT_QUAD(screen, world, view, point, v, drawTextureQuad<InverseSourceAlpha>, 2, continue);
        }
    }
    queue->count = 0;
}
