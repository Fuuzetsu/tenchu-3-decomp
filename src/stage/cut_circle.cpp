#include "cut_circle.h"
#include "cut_quad.h"
#include "replay_effects.h"
#include "stage_props.h"

Task *createGroundCircle(const Vec4 *position, float radius, float wallHeight)
{
    GroundCircle *circle;
    if (stageLayout != 1)
        return 0;
    circle = (GroundCircle *)createTask(updateGroundCircle, 23000, sizeof(GroundCircle), "GCircle");
    if (circle) {
        circle->alternate = drawGroundCircle;
        circle->group = 17;
        copyVector(&circle->position, position);
        circle->radius = radius;
        circle->wallHeight = wallHeight;
        circle->rim.phase = 0;
    }
    return circle;
}

void updateGroundCircle(void *task)
{
    GroundCircle *circle = (GroundCircle *)task;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    if (currentStage == 7 && stageEventIndex < 3)
        return;
    stepCircleRim(circle, &circle->rim);
    drawGroundCircle(task);
}

void drawGroundCircle(void *task)
{
    GroundCircle *circle = (GroundCircle *)task;
    if (currentStage == 7 && stageEventIndex < 3)
        return;
    drawCircleRim(circle, &circle->rim);
}

void stepCircleRim(GroundCircle *circle, CircleRim *rim)
{
    int i;
    switch (rim->phase) {
    case 0:
        for (i = 0; i < 16; ++i)
            rim->height[i] = sine(wrapAngle((i - rim->timer / 2) / 3.1415927f)) * 20 - circle->wallHeight;
        rim->alpha = 80;
        rim->timer = 0;
        ++rim->phase;
        break;
    case 1:
        for (i = 0; i < 16; ++i)
            rim->height[i] = sine(wrapAngle((i - rim->timer / 2) / 3.1415927f)) * 20 - circle->wallHeight;
        if (rim->timer)
            --rim->timer;
        else
            rim->timer = 120;
    }
}

void drawCircleRim(GroundCircle *circle, CircleRim *rim)
{
    renderCircleRim(circle, rim);
}

void renderCircleRim(GroundCircle *circle, CircleRim *rim)
{
    ApiMatrix world, camera;
    ApiVector4 origin;
    TexturedPoint points[4];
    int j;
    effectView(0, &camera);
    apiIdentity(&world);
    world.rows[3].x = FLOAT_COMPONENT(circle->position.x);
    world.rows[3].y = -circle->position.y;
    world.rows[3].z = FLOAT_COMPONENT(circle->position.z);
    points[0].u = points[2].u = 192.5f / 256;
    points[1].u = points[3].u = 223.5f / 256;
    points[0].v = points[1].v = 128.5f / 256;
    points[2].v = points[3].v = 63.5f / 256;
    points[0].color = points[1].color = (unsigned(rim->alpha) << 24) | 0x404060;
    points[2].color = points[3].color = 0x404060;
    for (j = 0; j < 16; ++j) {
        for (int corner = 0; corner < 4; ++corner) {
            int sample = (corner % 2 + j) % 16;
            Vec4 position;
            if (!(corner / 2)) {
                position.x = sine(wrapAngle(sample * 6.2831855f / 16)) * circle->radius;
                position.z = cosine(wrapAngle(sample * 6.2831855f / 16)) * circle->radius;
                position.y = 0;
            } else {
                position.x = sine(wrapAngle(sample * 6.2831855f / 16)) * circle->radius;
                position.z = cosine(wrapAngle(sample * 6.2831855f / 16)) * circle->radius;
                position.y = FLOAT_COMPONENT(rim->height[sample]);
            }
            points[corner].x = FLOAT_COMPONENT(position.x);
            points[corner].y = -position.y;
            points[corner].z = FLOAT_COMPONENT(position.z);
        }
        origin.x = (points[0].x + points[1].x + points[2].x + points[3].x) / 4;
        origin.y = (points[0].y + points[1].y + points[2].y + points[3].y) / 4;
        origin.z = (points[0].z + points[1].z + points[2].z + points[3].z) / 4;
        origin.w = 1;
        SUBMIT_CUT_QUAD(world, camera, origin, points, BlendOne, 2);
    }
}

Task *startGroundCircle()
{
    Vec4 origin;
    float radius, wallHeight;
    Task *circle;
    origin.x = 3100;
    origin.y = -345;
    origin.z = -5550;
    origin.w = 1;
    radius = 250;
    wallHeight = 100;
    circle = createGroundCircle(&origin, radius, wallHeight);
    return circle;
}

void scatterFireBursts(const Vec4 *position)
{
    int i;
    Vec4 offset;
    for (i = 0; i < 3; ++i) {
        copyVector(&offset, position);
        offset.x += (-0.5f + randomUnit()) * 100;
        offset.y += (-0.5f + randomUnit()) * 100;
        offset.z += (-0.5f + randomUnit()) * 100;
        createFireBurst(&offset);
    }
}
