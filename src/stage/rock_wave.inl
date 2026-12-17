// BS00 sends rocks in a straight line. BS16 starts three waves
// with a shrinking turn per update and a shorter travel limit.
// The curving version stores its heading in direction.y and the
// amount to add on each update in direction.x.
#ifdef CURVING_ROCKS
void updateCurvingRocks(void *data)
#else
void updateRockWave(void *data)
#endif
{
    AttackPulse *body = (AttackPulse *)data;
    AttackPulse *child = 0;
#ifdef CURVING_ROCKS
    Vec4 heading = {0, 0, 0, 1};
#endif
    Vec4 move;
    if ((stageSignals & EndStage) || body->phase >= 2) {
        destroyTask((Task *)data);
        return;
    }
    switch (body->phase) {
    case 0:
        body->timer = 0;
        body->speed = gameFlags & Timing50Hz ? 12.0f : 10.0f;
#ifdef CURVING_ROCKS
        body->direction.x = 0.08726647f;
#endif
        ++body->phase;
    case 1:
#ifdef CURVING_ROCKS
        heading.x = -sine(body->direction.y);
        heading.z = -cosine(body->direction.y);
        scaleXYZ(&move, &heading, body->speed);
        body->direction.y += wrapAngle(body->direction.x);
        body->direction.x *= 0.98f;
#else
        scaleXYZ(&move, &body->direction, body->speed);
#endif
        if (!(++body->timer % 12)) {
            child = (AttackPulse *)createTask(updateRockStrike, 9300, sizeof(AttackPulse), "T_ERB");
            initBody(child, &body->position, &body->rotation, body->radius, body->height, body->category);
            initAttackBody(child, body->owner, 20, 50, -200, 0x800082, 2);
            assignActorSerial(child);
            registerActor(child);
            child->phase = 0;
            child->distance = 0;
            child->hit = 0;
            child->timer = 0;
            child->triggered = 0;
            createRock(&body->position);
        }
#ifdef CURVING_ROCKS
        if (body->distance < 800)
#else
        if (body->distance < 2000)
#endif
            break;
        ++body->phase;
    case 2:
        return;
    }
    addPosition(&body->position, &move);
    body->distance += body->speed;
}
