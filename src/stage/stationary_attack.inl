// Thunder and quake bodies stop colliding on the first hit. The
// original impact path still copies a point before unregistering.
#ifdef QUAKE_PULSE
void updateQuakePulse(void *data)
#else
void updateThunderStrike(void *data)
#endif
{
    AttackPulse *body = (AttackPulse *)data;
    CollisionResult result;
    if ((stageSignals & EndStage) || body->phase >= 4) {
        unregisterActor(body);
        destroyTask((Task *)data);
        return;
    }
    switch (body->phase) {
    case 0:
        body->timer = 0;
        ++body->phase;
    case 1:
#ifdef QUAKE_PULSE
        if (++body->timer < (gameFlags & Timing50Hz ? 25 : 30))
#else
        if (++body->timer < (gameFlags & Timing50Hz ? 8 : 10))
#endif
            break;
        ++body->phase;
    case 2:
        unregisterActor(body);
    case 3:
        ++body->phase;
        return;
    }
    if (body->hit) {
        copyVector(&result.point, &body->position);
    } else {
        return;
    }
    result.point.w = 1;
    unregisterActor(body);
    body->phase = 3;
}
