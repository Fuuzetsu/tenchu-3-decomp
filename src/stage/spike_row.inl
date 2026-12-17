#ifndef START_DELAY
#define START_DELAY 0
#define SLOT 0
#define PHASE phase
#define TIMER timer
#endif
#define INSIDE(X0, X1, Z0, Z1, Y0, Y1) \
    (playerActors[0]->stagePosition.x > (X0) && (X1) > playerActors[0]->stagePosition.x && \
     playerActors[0]->stagePosition.z > (Z0) && (Z1) > playerActors[0]->stagePosition.z && \
     playerActors[0]->stagePosition.y > (Y0) && (Y1) > playerActors[0]->stagePosition.y)

void ROW_FUNCTION(TrapMaster *master)
{
    int i;
    TrapBody *body;
    Vec4 heading;
    switch (master->PHASE) {
    case 0:
        directionAngles(&heading, &ROW.vectors[COUNT]);
        for (i = 0; i < COUNT; ++i) {
            body = &master->traps[i + SLOT];
            body->origin = &ROW.vectors[i];
            body->direction = &ROW.vectors[COUNT];
            body->model = &master->models[i + SLOT];
            copyVector(&body->model->rotation, &heading);
#ifdef VERTICAL_ROW
            copyVector(&body->model->position, body->origin);
#endif
            body->travel = 0;
            body->phase = 0;
            body->timer = 0;
            body->index = (short)i;
            body->range = ROW.range[i];
            body->floorY = ROW.floorY[i];
            body->end = 0;
            initBody(body, body->origin, &body->model->rotation, 15, -20, 10032);
        }
        ++master->PHASE;
    case 1:
        if (TRIGGER) {
            master->TIMER = START_DELAY;
            ++master->PHASE;
        }
        break;
#if START_DELAY
    case 2:
        if (--master->TIMER < 0)
            ++master->PHASE;
        break;
#define FIRE_PHASE 3
#else
#define FIRE_PHASE 2
#endif
    case FIRE_PHASE:
        for (i = 0; i < COUNT; ++i)
            master->traps[i + SLOT].flags |= TrapLaunch;
        playActorSound(0xca0, &master->traps[1 + SLOT]);
        ++master->PHASE;
        break;
    case FIRE_PHASE + 1:
        for (i = 0; i < COUNT; ++i) {
            body = &master->traps[i + SLOT];
            if (!(body->flags & TrapReset))
                break;
        }
        if (i == COUNT) {
            master->TIMER = RESET_DELAY;
            ++master->PHASE;
        }
        break;
    case FIRE_PHASE + 2:
        if (--master->TIMER < 0)
            master->PHASE = 1;
    }
    for (i = 0; i < COUNT; ++i) {
        body = &master->traps[i + SLOT];
        extendSpike(body);
    }
}

#undef ROW_FUNCTION
#undef ROW
#undef COUNT
#undef TRIGGER
#undef RESET_DELAY
#undef START_DELAY
#undef FIRE_PHASE
#undef PHASE
#undef TIMER
#undef SLOT
#undef INSIDE
