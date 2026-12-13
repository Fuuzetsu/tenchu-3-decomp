#include "view.h"
#include "wrath.h"

void updateWrathGlow(Wrath *cast, WrathGlow *glow)
{
    short remaining = (short)(cast->life - 30);
    glow->size[0] = cast->radius * 0.968f;
    glow->size[1] = cast->radius * 0.866f;
    glow->size[2] = cast->radius * 0.661f;
    if (remaining > 10)
        glow->alpha = 40;
    else
        glow->alpha = (unsigned char)(remaining * 4);
    if (!glow->phase)
        ++glow->phase;
}

void updateWrathSparks(Wrath *cast, WrathSparks *sparks)
{
    int i;
    for (i = 0; i < 6; ++i) {
        switch (sparks->phase[i]) {
        case 0:
            sparks->velocity[i].x = (randomUnit() + -0.5f) * 10;
            sparks->velocity[i].y = (randomUnit() + -2) * 4;
            sparks->velocity[i].z = (randomUnit() + -0.5f) * 10;
            sparks->velocity[i].w = 0;
            addVector(&sparks->position[i], &cast->center, &sparks->velocity[i]);
            sparks->size[i] = randomUnit() * 1.5f + 0.5f;
            if (cast->life > 50)
                sparks->life[i] = (short)randomBelow(50);
            else
                sparks->life[i] = (short)randomBelow(cast->life);
            sparks->alpha[i] = 0;
            ++sparks->phase[i];
            break;
        case 1:
            sparks->velocity[i].y += 0.2f;
            addVector(&sparks->position[i], &sparks->position[i], &sparks->velocity[i]);
            sparks->alpha[i] = (unsigned char)(sparks->life[i] * 2);
            if (sparks->life[i])
                --sparks->life[i];
            else
                sparks->phase[i] = 0;
            break;
        }
    }
}

void updateWrathRings(Wrath *cast, WrathRings *rings)
{
    int i, edge;
    for (edge = 0; edge < 4; ++edge) {
        rings->angle[0][edge] = wrapAngle(rings->angle[0][edge] + 0.02f);
        rings->angle[1][edge] = wrapAngle(rings->angle[1][edge] + 0.04f);
    }
    for (i = 0; i < 2; ++i) {
        for (edge = 0; edge < 4; ++edge) {
            copyVector(&rings->point[i][edge], &cast->center);
            rings->point[i][edge].x += sine(rings->angle[i][edge]) * 200;
            rings->point[i][edge].z += cosine(rings->angle[i][edge]) * 200;
            rings->point[i][edge].y -= 4;
        }
    }
    if (cast->life > 50)
        rings->alpha = 100;
    else
        rings->alpha = (unsigned char)(cast->life * 2);
    if (!rings->phase)
        ++rings->phase;
}

void updateWrathPlanes(Wrath *cast, WrathPlanes *planes)
{
    int i, edge;
    Matrix4 matrix;
    switch (planes->phase) {
    case 0:
        for (i = 0; i < 4; ++i) {
            planes->spin[i] = (randomUnit() + -0.5f) * 0.1f;
            planes->rotation[i].x = (randomUnit() + -0.5f) * 6.2831855f;
            planes->rotation[i].y = (randomUnit() + -0.5f) * 6.2831855f;
            planes->rotation[i].z = (randomUnit() + -0.5f) * 6.2831855f;
            planes->rotation[i].w = 0;
            planes->radius[i] = randomUnit() * 10;
            for (edge = 0; edge < 4; ++edge)
                copyVector(&planes->point[i][edge], &planes->center);
        }
        planes->alpha = 200;
        ++planes->phase;
        break;
    case 1:
        for (i = 0; i < 4; ++i) {
            for (edge = 0; edge < 4; ++edge)
                planes->angle[i][edge] = wrapAngle(planes->angle[i][edge] + planes->spin[i]);
            planes->radius[i] += 12.5f;
            for (edge = 0; edge < 4; ++edge) {
                zeroVector(&planes->point[i][edge]);
                planes->point[i][edge].x = sine(planes->angle[i][edge]) * planes->radius[i];
                planes->point[i][edge].z = cosine(planes->angle[i][edge]) * planes->radius[i];
                rotateXYZ(&matrix, &identity, &planes->rotation[i]);
                applyMatrix(&planes->point[i][edge], &matrix, &planes->point[i][edge]);
                addVector(&planes->point[i][edge], &planes->center, &planes->point[i][edge]);
            }
        }
        if (planes->alpha >= 8)
            planes->alpha -= 8;
        else
            planes->alpha = 0;
        break;
    }
}
