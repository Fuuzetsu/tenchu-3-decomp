#include "portal.h"

void updatePortalTrails(Portal *portal, PortalTrails *trails)
{
    int i, j;
    Vec4 drift;
    for (i = 0; i < 4; ++i) {
        switch (trails->phase[i]) {
        case 0:
            trails->velocity[i].x = (randomUnit() + -0.5f) * 8;
            trails->velocity[i].y = (randomUnit() + -0.5f) * 8;
            trails->velocity[i].z = (randomUnit() + -0.5f) * 8;
            trails->velocity[i].w = 0;
            drift.x = (randomUnit() + -0.5f) * 160;
            drift.y = (randomUnit() + -0.5f) * 160;
            drift.z = (randomUnit() + -0.5f) * 160;
            drift.w = 0;
            addVector(&trails->point[i][0], &portal->position, &drift);
            for (j = 1; j < 18; ++j) {
                addVector(&trails->point[i][j], &trails->point[i][j - 1], &trails->velocity[i]);
                drift.x = (randomUnit() + -0.5f) * 6;
                drift.y = (randomUnit() + -0.5f) * 6;
                drift.z = (randomUnit() + -0.5f) * 6;
                drift.w = 0;
                addVector(&trails->point[i][j], &trails->point[i][j], &drift);
            }
            for (j = 0; j < 18; ++j)
                trails->width[i][j] = 0.2f;
            trails->timer[i] = (short)(randomBelow(6) + 6);
            ++trails->phase[i];
            break;
        case 1:
            for (j = 17; j > 0; --j)
                copyVector(&trails->point[i][j], &trails->point[i][j - 1]);
            drift.x = (randomUnit() + -0.5f) * 6;
            drift.y = (randomUnit() + -0.5f) * 6;
            drift.z = (randomUnit() + -0.5f) * 6;
            drift.w = 0;
            addVector(&trails->point[i][0], &trails->point[i][0], &trails->velocity[i]);
            addVector(&trails->point[i][0], &trails->point[i][0], &drift);
            for (j = 1; j < 17; ++j)
                trails->width[i][j] = randomUnit() + 0.5f;
            if (trails->timer[i])
                --trails->timer[i];
            else
                trails->phase[i] = 0;
        }
    }
}

void drawPortalTrails(Portal *portal, PortalTrails *trails)
{
    renderPortalLines(portal, trails);
    renderPortalGlow(portal, trails);
}
