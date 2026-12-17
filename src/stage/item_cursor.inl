    int target;
    Vec4 corners[4];
    Matrix4 rotation;
    ItemCursor *highlight = (ItemCursor *)task;
    IntVec4 offset;
    corners[0].x = -28.0f;
    corners[0].y = -10.0f;
    corners[0].z = 0.0f;
    corners[0].w = 1.0f;
    corners[1].x = 28.0f;
    corners[1].y = -10.0f;
    corners[1].z = 0.0f;
    corners[1].w = 1.0f;
    corners[2].x = -28.0f;
    corners[2].y = 30.0f;
    corners[2].z = 0.0f;
    corners[2].w = 1.0f;
    corners[3].x = 28.0f;
    corners[3].y = 30.0f;
    corners[3].z = 0.0f;
    corners[3].w = 1.0f;
    if (highlight->owner->closing) {
        destroyTask((Task *)task);
        return;
    }
    if (!showStageOverlay())
        return;
#if REPLAY_CURSOR
    if (isSessionConnected() &&
        !((!highlight->owner->player && isSessionHost()) || (highlight->owner->player == 1 && !isSessionHost())))
        return;
#else
    highlight->owner->cursorMoving = 0;
#endif
    target = highlight->origin - highlight->owner->bag->lastCursor * 40;
    if (highlight->owner->bag->previous == 127) {
#if REPLAY_CURSOR
        if (!(highlight->owner->cursorMoving & 1))
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
#endif
        highlight->owner->bag->previous = -1;
        highlight->x = target;
        highlight->owner->cursorMoving |= 1;
    }
    // Slide one slot in five frames. Wraps and shortcuts jump directly.
    if (target > highlight->x) {
#if REPLAY_CURSOR
        if (!(highlight->owner->cursorMoving & 1))
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
#endif
        highlight->owner->cursorMoving |= 1;
        if (target - highlight->x > 40) {
            highlight->x = target;
        } else {
            highlight->x += 8;
            if (highlight->x > target)
                highlight->x = target;
        }
    } else if (target < highlight->x) {
#if REPLAY_CURSOR
        if (!(highlight->owner->cursorMoving & 1))
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
#endif
        highlight->owner->cursorMoving |= 1;
        if (highlight->x - target > 40) {
            highlight->x = target;
        } else {
            highlight->x -= 8;
            if (highlight->x < target)
                highlight->x = target;
        }
    }
#if REPLAY_CURSOR
    if (target == highlight->x)
        highlight->owner->cursorMoving = 0;
#endif
    if (highlight->owner->bag->selected == -1)
        return;
#if !REPLAY_CURSOR
    if (isSessionConnected() &&
        !((!highlight->owner->player && isSessionHost()) || (highlight->owner->player == 1 && !isSessionHost())))
        return;
#endif

    applyRotationZ(&rotation, &identity, highlight->angle * 3.1415927f / 180.0f);
    setProjection(&rotation);
    applyProjectionInPlace(&corners[0]);
    applyProjectionInPlace(&corners[1]);
    applyProjectionInPlace(&corners[2]);
    applyProjectionInPlace(&corners[3]);
    if (gameFlags & Timing50Hz)
        highlight->angle += 12.0f;
    else
        highlight->angle += 10.0f;
    if (highlight->angle >= 180.0f)
        highlight->angle = -180.0f;
    else if (highlight->angle <= -180.0f)
        highlight->angle = 180.0f;

    PLACE_CORNER(0);
    PLACE_CORNER(1);
    PLACE_CORNER(2);
    PLACE_CORNER(3);
    highlight->quad.position[0].x <<= 4;
    highlight->quad.position[1].x <<= 4;
    highlight->quad.position[2].x <<= 4;
    highlight->quad.position[3].x <<= 4;
    highlight->quad.position[0].y <<= 4;
    highlight->quad.position[1].y <<= 4;
    highlight->quad.position[2].y <<= 4;
    highlight->quad.position[3].y <<= 4;
    highlight->quad.position[0].z = highlight->quad.position[1].z =
        highlight->quad.position[2].z = highlight->quad.position[3].z = 0xffff00;
    prepareResultQuad(&highlight->quad, 4);
    SUBMIT_CURSOR();
