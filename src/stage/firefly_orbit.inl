// Both moving phases scale the orbit around the 90-unit reference radius.
// Only the bias of the random radius and rise increments is scaled.
radius = 90.0f / cloud->outer;
subtractVector(&offset, &bug->target, &bug->center);
normalizedVector(&offset, &offset);
scaleXYZ(&offset, &offset, 5 * radius);
addVector(&bug->center, &bug->center, &offset);
bug->radius += randomUnit() + -0.5f * radius;
if (bug->radius > cloud->outer)
    bug->radius = cloud->outer;
if (bug->radius < cloud->inner)
    bug->radius = cloud->inner;
if (!bug->scatter) {
    copyVector(&offset, &playerActors[0]->stagePosition);
    offset.y -= 100;
    if (distanceXYZ(&offset, &bug->target) < cloud->outer * 1.25f && (actorState(playerActors[0]) & 0x100))
        bug->scatter = (short)(cloud->outer * 1.15f);
} else {
    if (bug->scatter > 100)
        bug->extraRadius += randomUnit() * (5 * radius) + 10;
    else
        bug->extraRadius -= randomUnit() + 1 * radius;
    if (bug->extraRadius < 0)
        bug->extraRadius = 0;
    --bug->scatter;
}
bug->turn += (randomUnit() + -0.5f) * (0.02f * radius);
if (bug->turn > 0.1f * radius)
    bug->turn -= 0.01f * radius;
if (bug->turn < -0.1f * radius)
    bug->turn += 0.01f * radius;
bug->angle = wrapAngle(bug->angle + bug->turn);
bug->position.x = bug->center.x + (bug->radius + bug->extraRadius) * cosine(bug->angle);
bug->position.z = bug->center.z + (bug->radius + bug->extraRadius) * sine(bug->angle);
bug->rise += randomUnit() + -0.5f * radius;
if (bug->position.y > bug->target.y + 20 * radius)
    bug->rise = -0.5f * radius;
else if (bug->position.y < bug->target.y - 40 * radius)
    bug->rise = 0.5f * radius;
bug->position.y += bug->rise;
