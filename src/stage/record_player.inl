if (jointPlayback) {
    current = jointPlayer(SLOT);
    if (!current)
        current = playerActors[SLOT];
} else {
    current = playerActors[SLOT];
}
if (current) {
#define FRAME playerFrames[SLOT][recordingFrame]
#define CHANGE playerAnimationChanges[SLOT]
    if (current->animations != current->type->animations)
        CHANGE.alternate = 1;
    else
        CHANGE.alternate = 0;
    FRAME.x = (short)current->lighting.position.x;
    FRAME.y = (short)current->lighting.position.y;
    FRAME.z = (short)current->lighting.position.z;
    FRAME.pitch = (short)(current->lighting.rotation.x * 1000);
    FRAME.heading = (short)(current->lighting.rotation.y * 1000);
    FRAME.health = (short)current->health;
    FRAME.previousHealth = (short)current->previousHealth;
    FRAME.change = CHANGE;
    if (current->attachment) {
        mesh = current->attachment->lighting.legacy;
        if (mesh) {
            FRAME.attachment = (short)legacyFileIndex(mesh);
            if (!(current->lighting.renderFlags & 0x80000000)) {
                if (FRAME.attachment == 88 || FRAME.attachment == 89) {
                    FRAME.attachment |= 0x8000;
                } else {
                    if (!(current->lighting.renderFlags & 0x100000))
                        FRAME.attachment |= 0x8000;
                }
            }
        } else {
            FRAME.attachment = 0;
        }
    }
    if (current->lighting.motionFlags & HoldFinalFrame)
        FRAME.change.actorIndex |= 0x80;
    else
        FRAME.change.actorIndex &= ~0x80;
    CHANGE.animation = 0xff;
    CHANGE.source = 4;
    CHANGE.actorIndex = 0;
#undef CHANGE
#undef FRAME
}
