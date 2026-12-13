{
    struct {
        Vec4 previous;
        float x, heading, strength, radiusSquared;
        CollisionBody *body;
        float z;
        Vec4 delta;
    } s;
    s.body = actor;
    if (actor->stateFlags & 12) {
        actor->movement.x = 0;
        actor->movement.z = 0;
        return;
    }
    s.radiusSquared = other->radius * other->radius + s.body->radius * s.body->radius;
    s.strength = distanceSquared(&other->position, &s.body->position) - s.radiusSquared;
    s.strength = squareRoot(absoluteValue(s.strength)) * 0.05f;
    if (actor->flags & AnchorsSet) {
        copyVector(&s.previous, &actor->previousPosition);
        if (actor->flags & 64) {
            s.previous.x -= sine(actor->lighting.rotation.y) * actor->forwardOffset;
            s.previous.z -= cosine(actor->lighting.rotation.y) * actor->forwardOffset;
        }
#ifdef RESIST_CONTACT
        subtractVector(&s.delta, &actor->position, &s.previous);
#else
        // The yielding path ignores the offset it just calculated.
        subtractVector(&s.delta, &actor->position, &actor->previousPosition);
#endif
    } else {
        s.delta.x = actor->movement.x;
        s.delta.z = actor->movement.z;
    }
#ifdef RESIST_CONTACT
    if (s.strength > 2) {
        actor->movement.x -= s.delta.x * 0.6f;
        actor->movement.z -= s.delta.z * 0.6f;
        return;
    }
#endif
    s.heading = headingTo(&s.body->position, &other->position);
    s.x = -sine(s.heading) * s.strength;
    s.z = -cosine(s.heading) * s.strength;
#ifdef RESIST_CONTACT
    actor->movement.x -= 0.0f - s.x + s.delta.x * 0.6f;
    actor->movement.z -= 0.0f - s.z + s.delta.z * 0.6f;
#else
    // Both sides of the threshold have identical arithmetic in this build.
    if (s.strength > 2) {
        actor->movement.x -= s.delta.x * 0.8f - s.x;
        actor->movement.z -= s.delta.z * 0.8f - s.z;
    } else {
        actor->movement.x -= s.delta.x * 0.8f - s.x;
        actor->movement.z -= s.delta.z * 0.8f - s.z;
    }
#endif
}
