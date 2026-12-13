#include "rikimaru_scene.h"
#include "view.h"

extern "C" float sinf(float angle);
extern "C" float cosf(float angle);

void moveRikimaruCamera(void *data)
{
    RikimaruCamera *current = (RikimaruCamera *)data;
    int degrees;
    float radius, height, z, delta, theta;
    if (current->scene->finished) {
        destroyTask(current);
        return;
    }

    switch (current->step) {
    case 0:
        assignVector(&current->eye, &current->start);
        assignVector(&current->destination, &current->end);
        addVector(&current->middle, &current->start, &current->end);
        divideVector(&current->middle, &current->middle, 2);
        current->middle.x = 12;
        current->middle.w = 1;
        // The camera orbits in the YZ plane. The perpendicular bisector
        // and the starting Z determine the center of the arc.
        height = -(current->end.z - current->start.z);
        z = current->end.y - current->start.y;
        theta = height / z;
        current->center.x = -12;
        current->center.y = (current->start.z - current->middle.z) * theta + current->middle.y;
        current->center.z = current->start.z;
        current->center.w = 1;
        radius = current->start.y - current->center.y;
        for (degrees = 90; degrees < 270; ++degrees) {
            theta = degrees * 0.017453292f;
            z = cosf(theta) * radius;
            height = sinf(theta) * radius;
            if (current->end.y > current->center.y + height)
                break;
        }
        for (;; theta -= 0.00000015f) {
            height = sinf(theta) * radius;
            delta = current->center.y + height;
            if (delta >= current->end.y)
                break;
        }
        current->stopAngle = theta * 57.295776f;
        current->coastFrames = (int)((current->stopAngle - 90) / current->speed) - 120;
        current->angle = 90;
        ++current->step;
        break;
    case 1:
        theta = current->angle * 0.017453292f;
        radius = current->start.y - current->center.y;
        z = cosf(theta) * radius + current->center.z;
        height = sinf(theta) * radius + current->center.y;
        current->eye.x = 12;
        current->eye.y = height;
        current->eye.z = z;
        current->eye.w = 1;
        copyVector(&primaryCamera->target, &current->target);
        copyVector(&primaryCamera->eye, &current->eye);
        --current->coastFrames;
        if (current->coastFrames < 0 && current->speed > 0.0001f)
            current->speed -= current->speed / 130;
        current->angle += current->speed;
        if (current->angle >= current->stopAngle)
            ++current->step;
        break;
    }
}
