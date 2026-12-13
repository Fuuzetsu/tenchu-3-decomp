#include "firefly_group.h"
#include "stage.h"

void updateGroupFirefly(void *data)
{
    GroupFirefly *bug = (GroupFirefly *)data;
    Vec4 offset;
    float radius;
    FireflyGroup *cloud = bug->group;
    if ((stageSignals & EndStage) || bug->stop) {
        bug->group = 0;
        --cloud->active;
        return;
    }
    switch (bug->phase) {
    case 0:
        radius = randomUnit() * cloud->outer;
        offset.x = (randomUnit() + -0.5f) * 2;
        offset.y = (randomUnit() + -0.5f) * 2;
        offset.z = (randomUnit() + -0.5f) * 2;
        normalizeXYZ(&offset);
        bug->start.x = offset.x * radius + cloud->center.x;
        bug->start.y = offset.y * radius + cloud->center.y;
        bug->start.z = offset.z * radius + cloud->center.z;
        copyVector(&bug->target, &bug->start);
        copyVector(&bug->center, &bug->start);
        bug->angle = randomUnit() * 2 * 3.1415927f;
        bug->turn = 0;
        bug->rise = 0;
        bug->radius = randomUnit() * cloud->outer;
        bug->extraRadius = 0;
        bug->position.x = bug->target.x + cosine(bug->angle) * bug->radius;
        bug->position.y = bug->target.y;
        bug->position.z = bug->target.z + sine(bug->angle) * bug->radius;
        bug->position.w = 1;
        bug->scatter = 0;
        bug->brightness = 0;
        ++cloud->active;
        if (radius < cloud->inner)
            bug->phase = 3;
        else
            ++bug->phase;
        break;
    case 1:
#include "firefly_orbit.inl"
        ++bug->brightness;
        drawGroupFirefly(data);
        if (bug->brightness >= 30) {
            bug->brightness = 90;
            ++bug->phase;
        }
        break;
    case 2:
#include "firefly_orbit.inl"
        if (--bug->brightness < 0) {
            bug->brightness = 0;
            bug->stop = 1;
        }
        drawGroupFirefly(data);
        break;
    // Fireflies seeded inside the inner radius pulse in place.
    case 3:
        ++bug->brightness;
        drawGroupFirefly(data);
        if (bug->brightness >= 30) {
            bug->brightness = 90;
            ++bug->phase;
        }
        break;
    case 4:
        if (--bug->brightness < 0) {
            bug->brightness = 0;
            bug->stop = 1;
        }
        drawGroupFirefly(data);
    }
}
