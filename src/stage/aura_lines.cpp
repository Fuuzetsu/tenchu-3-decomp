#include "enemy_aura.h"
#include "effect_render.h"
#include "draw_packets.h"

extern int effectViewIndex;

#define BEGIN_LINES()                                                         \
    effectView(effectViewIndex, &view);                                        \
    apiIdentity(&world);                                                       \
    beginEffect(effectViewIndex);                                              \
    appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));       \
    appendEffectFloat(0);                                                      \
    appendEffectWord(WorldColorFormat);                                        \
    appendEffectWord(sizeof(ScreenPoint));                                     \
    appendEffectMatrix(&world)

#define LINE_COLOR(a)                                                         \
    ((unsigned(a) << 24) | ((emitter->color & 0xff0000) >> 16) |               \
     (emitter->color & 0xff00) | ((emitter->color & 0xff) << 16))

#define SET_ENDPOINT(n, p)                                                    \
    linePoints[n].x = FLOAT_COMPONENT((p).x);                                  \
    linePoints[n].y = -(p).y;                                                  \
    linePoints[n].z = FLOAT_COMPONENT((p).z)

#define WRITE_ENDPOINT(n)                                                     \
    appendEffectPosition(linePoints[n].x, linePoints[n].y, linePoints[n].z);    \
    appendEffectWord(linePoints[n].color)

void renderAuraArcs(Aura *emitter, AuraArcs *arcs)
{
    ApiMatrix world, view;
    int bolt, written, segment;
    ScreenPoint linePoints[2];
    BEGIN_LINES();
    for (bolt = 0, written = 0; bolt < 3; ++bolt) {
        if (!arcs->phase[bolt])
            continue;
        for (segment = 0; segment < 7; ++segment) {
            SET_ENDPOINT(0, arcs->points[bolt][segment]);
            SET_ENDPOINT(1, arcs->points[bolt][segment+1]);
            linePoints[0].color = LINE_COLOR(arcs->alpha[bolt][segment]);
            linePoints[1].color = LINE_COLOR(arcs->alpha[bolt][segment+1]);
            WRITE_ENDPOINT(0);
            WRITE_ENDPOINT(1);
            ++written;
        }
    }
    appendEffectWord(written);
    endEffect();
}

void renderAuraBurst(Aura *emitter, AuraBurst *burst)
{
    ApiMatrix world, view;
    int i, total;
    ScreenPoint linePoints[2];
    BEGIN_LINES();
    for (i = 0, total = 0; i < 8; ++i) {
        if (!burst->life[i])
            continue;
        SET_ENDPOINT(0, burst->segment[i][0]);
        SET_ENDPOINT(1, burst->segment[i][1]);
        linePoints[0].color = linePoints[1].color = LINE_COLOR(burst->alpha[i]);
        WRITE_ENDPOINT(0);
        WRITE_ENDPOINT(1);
        ++total;
    }
    appendEffectWord(total);
    endEffect();
}
