#include "controller.h"
#include "cut_quad.h"
#include "effect_surface.h"
#include "screen.h"
#include "screen_capture.h"
#include "spout.h"
#include "weapon_wave.h"

extern int effectViewIndex;

WaveRibbon *createWaveRibbon(EquipmentAttachment *item, const Vec4 *velocity)
{
    WaveRibbon *current = (WaveRibbon *)createTask(updateWaveRibbon, 23000, sizeof(WaveRibbon), "inpuls");
    int i;
    if (current) {
        current->alternate = drawWaveRibbon;
        current->group = 17;
        for (i = 0; i < 8; ++i) {
#define SAMPLE item->trail[(item->trailIndex - 1 - i) & 7]
            copyVector(&current->tip[i], &SAMPLE[1]);
            subtractVector(&current->inner[i], &current->tip[i], &SAMPLE[0]);
            scaleXYZ(&current->inner[i], &current->inner[i], 0.2f);
            addVector(&current->inner[i], &current->inner[i], &SAMPLE[0]);
#undef SAMPLE
        }
        copyVector(&current->velocity, velocity);
        current->timer = 60;
    }
    return current;
}

void updateWaveRibbon(void *data)
{
    WaveRibbon *current = (WaveRibbon *)data;
    int i;
    Vec4 origin;
    Spout *cloud;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 8; ++i) {
        addVector(&current->tip[i], &current->tip[i], &current->velocity);
        addVector(&current->inner[i], &current->inner[i], &current->velocity);
    }
    if (current->timer)
        --current->timer;
    if (current->timer % 2 == 0) {
        copyVector(&origin, &current->inner[7]);
        origin.y = effectFloor(&origin, 0);
        cloud = (Spout *)createSpout(&origin, 30, 0x1d1e20, 0x1d1e20);
        cloud->dim = 1;
    }
    drawWaveRibbon(data);
}

void drawWaveRibbon(void *data)
{
    WaveRibbon *current = (WaveRibbon *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderWaveRibbon(current);
    }
}

#define SAMPLE_EDGE(edge, first, last)                                       \
    cubicSpline(&s.point, s.t, &ribbon->edge[first], &ribbon->edge[segment], \
                &ribbon->edge[segment + 1], &ribbon->edge[last])

void renderWaveRibbon(WaveRibbon *ribbon)
{
    ApiMatrix view, world, projection;
    ApiVector4 point;
    int count, segment;
    struct {
        int half;
        float divisor, views;
        short alpha, unused;
        TexturedPoint vertex;
        Vec4 point;
        float t;
        int index;
    } s;
    effectProjection(effectViewIndex, &projection);
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS((drawCaptureMesh<TriangleStrip, BlendOne>)));
    appendEffectFloat(0);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    count = 0;
    for (segment = 0; segment < 7; ++segment) {
        for (s.index = 0; s.index < 4; ++s.index) {
#define RIBBON_SUBDIVISIONS 2
#include "ribbon_sample.inl"
            point.x = s.vertex.x = FLOAT_COMPONENT(s.point.x);
            point.y = s.vertex.y = -s.point.y;
            point.z = s.vertex.z = FLOAT_COMPONENT(s.point.z);
            point.w = 1;
            s.alpha = (short)(truncateFloat(80.0f - (segment * 16 + s.index) * 80.0f / 128) * 2);
            if (s.index % 2)
                s.alpha = 0;
#define RIBBON_HALF s.half
#define CURRENT_SAMPLE
#define POINT_ASSIGNED
#include "ribbon_project.inl"
#undef POINT_ASSIGNED
#undef CURRENT_SAMPLE
#undef RIBBON_HALF
            s.vertex.color = (unsigned(s.alpha * 2) << 24) | 0xc0c0ff;
            APPEND_WORLD_VERTEX(s.vertex);
            ++count;
        }
    }
    appendEffectWord(count);
    endEffect();
}
