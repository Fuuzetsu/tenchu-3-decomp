#include "stage_traps.h"
#include "item_actions.h"
#include "linkage.h"

DATA_SECTION Vec4 blastSites[4] = {
    {1990, -3750, -4100, 80}, {1990, -3750, -4300, 90},
    {1990, -3750, -4500, 80}, {1830, -3750, -4200, 130}
};

void launchItemVolley(TrapMaster *master)
{
    switch (master->phase) {
    case 0:
        master->timer = 30;
        ++master->phase;
        break;
    case 1:
        if (--master->timer < 0) {
            createTrapCannon(&itemCannons[0], &itemCannonTarget, 10011, 1, 0);
            master->timer = 30;
            ++master->phase;
        }
        break;
    case 2:
        if (--master->timer < 0) {
            createTrapCannon(&itemCannons[3], &itemCannonTarget, 10011, 1, 0);
            master->timer = 90;
            ++master->phase;
        }
        break;
    case 3:
        if (--master->timer < 0) {
            createTrapCannon(&itemCannons[1], &itemCannonTarget, 10009, 1, 0);
            master->timer = 90;
            ++master->phase;
        }
        break;
    case 4:
        if (--master->timer < 0) {
            createTrapCannon(&itemCannons[2], &itemCannonTarget, 10009, 1, 0);
            master->timer = 360;
            ++master->phase;
        }
        break;
    case 5:
        if (--master->timer < 0)
            master->phase = 0;
    }
}

void placeBlastTraps(TrapMaster *master)
{
    int i;
    TrapBody *trap;
    switch (master->phase) {
    case 0:
        for (i = 0; i < 4; ++i) {
            trap = &master->traps[i];
            assignVector(&trap->position, &blastSites[i]);
            trap->position.w = 1;
            zeroVector(&trap->rotation);
            trap->radius = blastSites[i].w;
            trap->model = &master->models[i];
            trap->phase = 0;
        }
        ++master->phase;
    }
    for (i = 0; i < 4; ++i)
        updateBlastTrap(&master->traps[i]);
}

void updateBlastTrap(TrapBody *trap)
{
    float angle, spread;
    switch (trap->phase) {
    case 0:
        initBody(trap, &trap->position, &trap->rotation, trap->radius, -20, 13002);
        trap->bodyType = 0;
        trap->shape = 2;
        trap->flags9a = 0;
        trap->flags9b = 0;
        trap->impactTime = 400;
        trap->damageFlags = 0xc00003;
        trap->damage = 50;
        trap->timer = 0;
        ++trap->phase;
        break;
    case 1:
        registerTrap(trap);
        ++trap->phase;
    case 2:
        assignActorSerial(trap);
        ++trap->phase;
    case 3:
        if (trap->flags & TrapDetonated) {
            startItemExplosion(trap, &trap->position);
            trap->flags &= ~TrapDetonated;
            trap->bursts = (short)(randomBelow(3) + 1);
            ++trap->phase;
            break;
        }
        break;
    case 4:
        trap->timer = (short)(randomBelow(30) + 10);
        ++trap->phase;
    case 5:
        if (--trap->timer < 0) {
            spread = randomUnit() * trap->radius;
            angle = randomUnit() * 2 * 3.1415927f - 3.1415927f;
            copyVector(&trap->model->position, &trap->position);
            trap->model->position.x += sine(angle) * spread;
            trap->model->position.z += cosine(angle) * spread;
            startItemExplosion(trap, &trap->model->position);
            --trap->bursts;
            trap->phase = trap->bursts > 0 ? 4 : 6;
        }
        break;
    case 6:
        if (--trap->timer < 0)
            trap->phase = 2;
    }
}
