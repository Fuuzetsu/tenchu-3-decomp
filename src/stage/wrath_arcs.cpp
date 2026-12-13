#include "wrath.h"

void updateWrathArcs(Wrath *cast, WrathArcs *arcs)
{
    int arc, j;
    Vec4 delta;
    float halfSize = cast->radius * 0.5f;
    for (arc = 0; arc < 10; ++arc) {
        switch (arcs->phase[arc]) {
        case 0:
            if (arcs->delay[arc])
                --arcs->delay[arc];
            else {
                delta.x = (randomUnit() + -0.5f) * 5;
                delta.y = (randomUnit() + -1) * 2;
                delta.z = (randomUnit() + -0.5f) * 5;
                delta.w = 0;
                normalizedVector(&arcs->step[arc], &delta);
                scaleXYZ(&arcs->step[arc], &arcs->step[arc], (halfSize * 0.02f) * ((randomUnit() + 1) * 6));
                addVector(&arcs->point[arc][0], &cast->center, &delta);
                for (j = 1; j < 10; ++j) {
                    addVector(&arcs->point[arc][j], &arcs->point[arc][j - 1], &arcs->step[arc]);
                    delta.x = (randomUnit() + -0.5f) * 6;
                    delta.y = (randomUnit() + -0.5f) * 6;
                    delta.z = (randomUnit() + -0.5f) * 6;
                    delta.w = 0;
                    addVector(&arcs->point[arc][j], &arcs->point[arc][j], &delta);
                }
                for (j = 0; j < 10; ++j)
                    arcs->width[arc][j] = (randomUnit() + 1) * 3;
                arcs->life[arc] = (short)(randomBelow(6) + 2);
                ++arcs->phase[arc];
            }
            break;
        case 1:
            for (j = 0; j < 10; ++j) {
                delta.x = (randomUnit() + -0.5f) * 6;
                delta.y = (randomUnit() + -0.5f) * 6;
                delta.z = (randomUnit() + -0.5f) * 6;
                delta.w = 0;
                addVector(&arcs->point[arc][j], &arcs->point[arc][j], &delta);
            }
            for (j = 1; j < 9; ++j)
                arcs->width[arc][j] = (randomUnit() + 1) * 3;
            if (arcs->life[arc])
                --arcs->life[arc];
            else {
                arcs->delay[arc] = (short)randomBelow(20);
                arcs->phase[arc] = 0;
            }
            break;
        }
    }
    if (!arcs->ready)
        arcs->ready = 1;
}

void updateWrathBolts(Wrath *cast, WrathBolts *bolts)
{
    int arc, j;
    Vec4 delta;
    for (arc = 0; arc < 4; ++arc) {
        switch (bolts->phase[arc]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 20;
            delta.y = 0;
            delta.z = (randomUnit() + -0.5f) * 20;
            delta.w = 0;
            addVector(&bolts->point[arc][0], &cast->center, &delta);
            for (j = 1; j < 12; ++j) {
                delta.x = (randomUnit() + -0.5f) * 20;
                delta.y = (randomUnit() + -1.5f) * 30;
                delta.z = (randomUnit() + -0.5f) * 20;
                delta.w = 0;
                addVector(&bolts->point[arc][j], &bolts->point[arc][j - 1], &delta);
            }
            for (j = 0; j < 11; ++j)
                bolts->width[arc][j] = (randomUnit() + 1) * 4;
            bolts->width[arc][11] = 1;
            bolts->life[arc] = (short)(randomBelow(6) + 10);
            ++bolts->phase[arc];
            break;
        case 1:
            for (j = 0; j < 12; ++j) {
                delta.x = (randomUnit() + -0.5f) * 10;
                delta.y = (randomUnit() + -0.5f) * 10;
                delta.z = (randomUnit() + -0.5f) * 10;
                delta.w = 0;
                addVector(&bolts->point[arc][j], &bolts->point[arc][j], &delta);
            }
            for (j = 0; j < 11; ++j)
                bolts->width[arc][j] += (randomUnit() + -0.5f) * 2;
            if (bolts->life[arc])
                --bolts->life[arc];
            break;
        }
    }
}
