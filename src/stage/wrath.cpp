#include "linkage.h"
#include "screen.h"
#include "send_effect.h"
#include "wrath.h"

DATA_SECTION short wrathCount = 0;

Task *createWrathOfHeaven(ModelLighting *model, short mode, int option)
{
    Wrath *cast;
    int group, j;
    if ((gameFlags & SplitScreen) && wrathCount >= 2)
        return 0;
    ++wrathCount;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 40;
        event.option = effectModelId(model);
        event.value[3] = mode;
        recordEffect(&event, 1);
    }
    cast = (Wrath *)createTask(updateWrath, 23000, sizeof(Wrath), "WoHvn");
    if (cast) {
        cast->alternate = drawWrath;
        cast->group = 3;
        copyVector(&cast->center, &model->position);
        cast->radius = 0;
        // Both modes use the same light and duration in this build.
        if (!mode) {
            cast->color = 0x805050;
            cast->life = 50;
        } else {
            cast->color = 0x805050;
            cast->life = 50;
        }
        cast->glow.phase = 0;
        for (group = 0; group < 10; ++group) {
            cast->arcs.delay[group] = 0;
            cast->arcs.phase[group] = 0;
        }
        cast->arcs.ready = 0;
        for (group = 0; group < 4; ++group)
            cast->bolts.phase[group] = 0;
        for (group = 0; group < 6; ++group)
            cast->sparks.phase[group] = 0;
        for (j = 0; j < 4; ++j) {
            cast->rings.angle[0][j] = wrapAngle(j * 3.1415927f / 2);
            cast->rings.angle[1][j] = wrapAngle(j * 3.1415927f / 2);
        }
        cast->rings.phase = 0;
        copyVector(&cast->planes.center, &cast->center);
        cast->planes.center.y -= 50;
        for (group = 0; group < 4; ++group) {
            for (j = 0; j < 4; ++j)
                cast->planes.angle[group][j] = wrapAngle(j * 3.1415927f / 2);
        }
        cast->planes.phase = 0;
        createWrathSmoke(&cast->center);
    }
    return cast;
}

void updateWrath(void *task)
{
    Wrath *cast = (Wrath *)task;
    Vec4 glow;
    if ((stageSignals & EndStage) || !cast->life) {
        if (wrathCount)
            --wrathCount;
        destroyTask((Task *)task);
        return;
    }
    if (cast->life) {
        glow.x = (cast->color & 255) / 128.0f;
        glow.y = ((cast->color >> 8) & 255) / 128.0f;
        glow.z = ((cast->color >> 16) & 255) / 128.0f;
        glow.w = 1;
        addDynamicLight(&cast->center, &glow, 500, 1, 0);
    }
    if (cast->radius < 200)
        cast->radius += 20;
    if (cast->life)
        --cast->life;
    if (cast->life >= 30) {
        updateWrathGlow(cast, &cast->glow);
        updateWrathArcs(cast, &cast->arcs);
        updateWrathBolts(cast, &cast->bolts);
    }
    updateWrathSparks(cast, &cast->sparks);
    updateWrathRings(cast, &cast->rings);
    updateWrathPlanes(cast, &cast->planes);
    drawWrath(task);
}

void drawWrath(void *task)
{
    Wrath *cast = (Wrath *)task;
    if (cast->life >= 30) {
        drawWrathGlow(cast, &cast->glow);
        drawWrathArcs(cast, &cast->arcs);
        drawWrathBolts(cast, &cast->bolts);
    }
    drawWrathSparks(cast, &cast->sparks);
    drawWrathRings(cast, &cast->rings);
    drawWrathPlanes(cast, &cast->planes);
}
