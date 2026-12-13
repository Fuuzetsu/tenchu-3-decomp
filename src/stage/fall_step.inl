// Positive Y points down. Only the upward speed is limited here.
actor->dropSpeed += actor->dropAcceleration;
if (actor->dropSpeed < -(gameFlags & Timing50Hz ? 35.0f : 45.0f))
    actor->dropSpeed = -(gameFlags & Timing50Hz ? 35.0f : 45.0f);
actor->movement.y += gameFlags & Timing50Hz ? actor->dropSpeed * 6 / 5 : actor->dropSpeed;
if (actor->movement.y >= 0)
    actor->flags |= 0x40000;
if (actor->stickSpeed > 0)
    addActorMovement(actor, actor->stickHeading, 3.6f);
