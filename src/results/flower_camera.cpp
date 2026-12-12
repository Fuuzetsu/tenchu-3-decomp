#include "ayame_scene.h"
#include "view.h"

FlowerCamera *startFlowerCamera(AyameScene *scene)
{
    FlowerCamera *shot = (FlowerCamera *)createTask(moveFlowerCamera, 8, sizeof(FlowerCamera), "cam2");
    shot->step = 0;
    shot->scene = scene;
    shot->target.x = 0.0f;
    shot->target.y = -1015.0f;
    shot->target.z = 1.0f;
    shot->target.w = 1.0f;
    shot->eye.x = 0.0f;
    shot->eye.y = -815.0f;
    shot->eye.z = 0.0f;
    shot->eye.w = 1.0f;
    copyVector(&shot->start, &shot->eye);
    copyVector(&primaryCamera->target, &shot->start);
    copyVector(&primaryCamera->eye, &shot->eye);
    return shot;
}

void moveFlowerCamera(void *task)
{
    FlowerCamera *work = (FlowerCamera *)task;
    AyameScene *parent = work->scene;
    float angle;
    if (parent->finished) {
        destroyTask(work);
        return;
    }

    switch (work->step) {
    case 0:
        parent->flowers[1] = createFlower(parent, 0, 0);
        parent->flowers[2] = createFlower(parent, 1, 5);
        parent->flowers[3] = createFlower(parent, 2, 7);
        parent->flowers[4] = createFlower(parent, 3, 8);
        parent->flowers[5] = createFlower(parent, 4, 9);
        work->delay = 3;
        work->angle = 0.0f;
        ++work->step;
    case 1:
        --work->delay;
        if (work->delay > 0)
            break;
        parent->flags |= ReleaseFlowers;
        work->step = 10;
    case 10:
        work->angle += 1.8f;
        angle = wrapAngle(work->angle * 0.017453292f);
        if (work->angle >= 90.0f)
            work->step = 20;
        work->eye.y = sine(angle) * 295.0f + work->start.y;
        copyVector(&primaryCamera->target, &work->target);
        copyVector(&primaryCamera->eye, &work->eye);
        break;
    case 20:
        if (!(parent->flags & SwitchToSurface))
            break;
        work->target.x = 0.0f;
        work->target.y = 0.0f;
        work->target.z = 0.0f;
        work->target.w = 1.0f;
        work->eye.x = 0.0f;
        work->eye.y = -600.0f;
        work->eye.z = 1.0f;
        work->eye.w = 1.0f;
        copyVector(&primaryCamera->target, &work->target);
        copyVector(&primaryCamera->eye, &work->eye);
        ++work->step;
    }
}
