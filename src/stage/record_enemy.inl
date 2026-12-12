// Coordinates and health lose their fractions. Rotations keep
// thousandths of a radian. There is no attachment write when
// the actor lacks an attachment task entirely.
record = &enemyFrames[INDEX][recordingFrame];
record->x = (short)SUBJECT->lighting.position.x;
record->y = (short)SUBJECT->lighting.position.y;
record->z = (short)SUBJECT->lighting.position.z;
record->pitch = (short)(SUBJECT->lighting.rotation.x * 1000.0f);
record->heading = (short)(SUBJECT->lighting.rotation.y * 1000.0f);
record->health = (short)SUBJECT->health;
record->previousHealth = (short)SUBJECT->previousHealth;
if (SUBJECT->attachment) {
    mesh = SUBJECT->attachment->lighting.legacy;
    if (mesh) {
        record->attachment = (short)legacyFileIndex(mesh);
        if (!(SUBJECT->lighting.renderFlags & 0x80000000)) {
            if (record->attachment == 88 || record->attachment == 89) {
                record->attachment |= 0x8000;
            } else {
                if (!(SUBJECT->lighting.renderFlags & 0x100000))
                    record->attachment |= 0x8000;
            }
        }
    } else {
        record->attachment = 0;
    }
}
record->change = actorAnimationChanges[INDEX];
if (SUBJECT->lighting.motionFlags & HoldFinalFrame)
    record->change.actorIndex |= 0x80;
else
    record->change.actorIndex &= ~0x80;
actorAnimationChanges[INDEX].animation = 0xff;
actorAnimationChanges[INDEX].source = 4;
actorAnimationChanges[INDEX].actorIndex = 0;
