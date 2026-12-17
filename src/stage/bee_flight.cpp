#include "bees.h"
#include "screen.h"

#define BEE_TURN (gameFlags & Timing50Hz ? 0.12566371f : 0.10471976f)
#define BEE_SPEED (gameFlags & Timing50Hz ? 8.4f : 7.0f)
#define BEE_CLIMB (gameFlags & Timing50Hz ? 4.2f : 3.5f)

// Move the center toward the target, then weave on both sides of that path.
int steerBee(Bee *bee, const Vec4 *point)
{
    float deltaY, angle;
    int done = 0;
    Vec4 delta;
    float side;
    switch (bee->flightPhase) {
    case 0:
        bee->angle = 0;
        bee->riseAngle = 0;
        bee->radiusY = randomUnit() * 30 + 8;
        ++bee->flightPhase;
    case 1:
        bee->turnStep = 0.10471976f;
        bee->remaining = 6.2831855f / bee->turnStep;
        bee->radiusXZ = randomUnit() * 50 + 10;
        bee->riseStep = 0.12217305f;
        if (randomBelow(100) < 50)
            bee->riseStep = -bee->riseStep;
        ++bee->flightPhase;
    case 2:
        angle = headingXZ(point->x - bee->center.x, point->z - bee->center.z);
        angle = wrapAngle(angle - bee->model.rotation.y - 3.1415927f);
        if (angle > BEE_TURN)
            angle = BEE_TURN;
        else if (-BEE_TURN > angle)
            angle = -BEE_TURN;
        bee->model.rotation.y = wrapAngle(bee->model.rotation.y + angle);
        bee->rotation.y = bee->model.rotation.y;
        bee->center.x -= sine(bee->model.rotation.y) * BEE_SPEED;
        bee->center.z -= cosine(bee->model.rotation.y) * BEE_SPEED;
        deltaY = point->y - bee->center.y;
        if (-BEE_CLIMB > deltaY)
            deltaY = -BEE_CLIMB;
        else if (deltaY > BEE_CLIMB)
            deltaY = BEE_CLIMB;
        bee->center.y += deltaY;

        angle = wrapAngle(bee->model.rotation.y + 1.5707964f);
        side = sine(bee->angle) * bee->radiusXZ;
        if (bee->index < 3)
            bee->angle = wrapAngle(bee->angle + bee->turnStep);
        else
            bee->angle = wrapAngle(bee->angle - bee->turnStep);
        delta.x = sine(angle) * side;
        delta.z = cosine(angle) * side;
        delta.y = sine(bee->riseAngle) * bee->radiusY;
        bee->riseAngle = wrapAngle(bee->riseAngle + bee->riseStep);
        // Retail leaves delta.w unwritten here. drawBee sets the model w before rendering.
        addDisplacement(&bee->model.position, &bee->center, &delta);
        copyVector(&bee->position, &bee->model.position);
        bee->remaining -= 1;
        if (0 > bee->remaining) {
            bee->flightPhase = 1;
            done = 1;
        }
    }
    return done;
}

int circleHive(Bee *bee)
{
    int done = 0;
    switch (bee->flightPhase) {
    case 0:
        bee->turnStep = 0.13962634f;
        bee->angle = randomBelow(100) < 50 ? bee->turnStep : -bee->turnStep;
        bee->radiusXZ = randomUnit() * 4 + BEE_SPEED;
        bee->radiusY = randomUnit() * 1.0f * 2;
        if (bee->model.position.y > bee->hive->model.position.y)
            bee->radiusY = -bee->radiusY;
        ++bee->flightPhase;
    case 1:
        bee->remaining = 6.2831855f / bee->turnStep;
        bee->remaining *= randomUnit() * 2;
        ++bee->flightPhase;
    case 2:
        bee->model.rotation.y = wrapAngle(bee->model.rotation.y + bee->angle);
        bee->rotation.y = bee->model.rotation.y;
        bee->model.position.x -= sine(bee->model.rotation.y) * bee->radiusXZ;
        bee->model.position.z -= cosine(bee->model.rotation.y) * bee->radiusXZ;
        bee->model.position.y += bee->radiusY;
        copyVector(&bee->center, &bee->model.position);
        copyVector(&bee->position, &bee->model.position);
        bee->remaining -= 1;
        if (0 > bee->remaining) {
            bee->flightPhase = 1;
            done = 1;
        }
    }
    return done;
}

int loopBee(Bee *bee)
{
    Vec4 displacement;
    float heading;
    int result = 0;
    float side;
    switch (bee->flightPhase) {
    case 0:
        bee->rotation.y = bee->model.rotation.y;
        bee->turnStep = 0.19634955f;
        bee->angle = bee->turnStep;
        if (randomBelow(100) < 50)
            bee->angle = -bee->angle;
        bee->riseStep = bee->turnStep * 0.5f;
        ++bee->flightPhase;
    case 1:
        bee->remaining = 12.566371f / bee->riseStep;
        bee->radiusXZ = randomUnit() * 30 + 30;
        bee->radiusY = randomUnit() * 50 + 30;
        ++bee->flightPhase;
    case 2:
        side = sine(bee->angle) * bee->radiusXZ;
        bee->angle = wrapAngle(bee->angle + bee->turnStep);
        displacement.x = sine(bee->rotation.y) * side;
        displacement.z = cosine(bee->rotation.y) * side;
        displacement.y = side * 0.5f;
        displacement.w = 0;
        side = sine(bee->riseStep) * bee->radiusY;
        bee->riseStep = wrapAngle(bee->turnStep * 0.5f + bee->riseStep);
        heading = wrapAngle(bee->rotation.y + 1.5707964f);
        displacement.x += sine(heading) * side;
        displacement.z += cosine(heading) * side;
        bee->model.rotation.y = headingXZ(bee->model.position.x - (displacement.x + bee->center.x),
                                          bee->model.position.z - (displacement.z + bee->center.z));
        addDisplacement(&bee->model.position, &bee->center, &displacement);
        bee->remaining -= 1;
        if (0 > bee->remaining) {
            bee->flightPhase = 1;
            result = 1;
        }
    }
    return result;
}
