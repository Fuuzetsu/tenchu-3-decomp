#include "stage_traps.h"
#include "actor_events.h"
#include "continue.h"
#include "linkage.h"

struct LaunchedSpikes {
    union {
        struct {
            Vec4 starts[4];
            Vec4 direction;
            float range[4];
            Vec4 ends[4];
        };
        Vec4 points[10];
    };
    float floorY[4];
};

DATA_SECTION LaunchedSpikes launchedSpikes = {
    {{
        {{2920, -770, -2600, 1}, {2920, -770, -2665, 1},
         {2920, -770, -2735, 1}, {2920, -770, -2800, 1}},
        {-1, 0, 0, 0},
        {979, 979, 979, 979},
        {{1882, -770, -2600, 1}, {1882, -770, -2665, 1},
         {1882, -770, -2735, 1}, {1882, -770, -2800, 1}}
    }},
    {-652, -652, -652, -652}
};

void launchSpikeRow(TrapMaster *master)
{
    int i;
    TrapBody *body;
    Vec4 heading;
    switch (master->phase) {
    case 0:
        directionAngles(&heading, &launchedSpikes.direction);
        for (i = 0; i < 4; ++i) {
            body = &master->traps[i];
            body->trail = &master->trails[i];
            body->origin = &launchedSpikes.points[i];
            body->direction = &launchedSpikes.points[4];
            body->model = &master->models[i];
            copyVector(&body->model->rotation, &heading);
            copyVector(&body->model->position, body->origin);
            body->travel = 0;
            body->phase = 0;
            body->timer = 0;
            body->index = (short)i;
            copyVector(&body->position, body->origin);
            body->radius = 10;
            body->floorY = launchedSpikes.floorY[i];
            body->range = launchedSpikes.range[i];
            body->end = &launchedSpikes.points[i + 6];
            initBody(body, body->origin, &body->model->rotation, 15, -20, 10032);
        }
        ++master->phase;
        break;
    case 1:
        if (stageEffectFlags & 0x400) {
            master->next = 0;
            master->timer = 0;
            ++master->phase;
        }
        break;
    case 2:
        if (--master->timer > 0)
            break;
        master->traps[master->next].flags |= TrapLaunch;
        master->timer = 6;
        playActorSound(0xca0, &master->traps[master->next]);
        ++master->next;
        if (master->next >= 4)
            ++master->phase;
        break;
    case 3:
        for (i = 0; i < 4; ++i) {
            body = &master->traps[i];
            if (!(body->flags & TrapReset))
                break;
        }
        if (i == 4) {
            master->timer = 120;
            ++master->phase;
        }
        break;
    case 4:
        if (--master->timer < 0)
            master->phase = 1;
    }
    for (i = 0; i < 4; ++i) {
        body = &master->traps[i];
        fireSpike(body);
    }
}
