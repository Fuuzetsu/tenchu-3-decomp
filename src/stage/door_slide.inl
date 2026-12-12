#ifdef STACKED
void slideStackedDoor(DoorManager *manager)
#else
void slideDoor(DoorManager *manager)
#endif
{
    Door *current = &manager->doors[manager->index];
    // The retail test computes this distance but uses the zone for activation.
    float dist = horizontalDistanceSquared(&current->first.position, &PLAYER);
    if (SETTING.area != currentArea && SETTING.otherArea != currentArea)
        goto closing;
    switch (current->type) {
#ifdef STACKED
    case 2:
        OPEN_POSITIVE(slideZ)
        current->second.position.z = SETTING.secondZ + current->slideZ;
        if (current->slideZ >= HALF_TRAVEL)
            current->first.position.z = SETTING.z + (current->slideZ - HALF_TRAVEL);
        break;
    case 3:
        OPEN_POSITIVE(slideZ)
        current->first.position.z = SETTING.z - current->slideZ;
        if (current->slideZ >= HALF_TRAVEL)
            current->second.position.z = SETTING.secondZ - (current->slideZ - HALF_TRAVEL);
        break;
    case 4:
        OPEN_POSITIVE(slideX)
        current->second.position.x = SETTING.secondX + current->slideX;
        if (current->slideX >= HALF_TRAVEL)
            current->first.position.x = SETTING.x + (current->slideX - HALF_TRAVEL);
        break;
    case 5:
        OPEN_POSITIVE(slideX)
        current->first.position.x = SETTING.x - current->slideX;
        if (current->slideX >= HALF_TRAVEL)
            current->second.position.x = SETTING.secondX - (current->slideX - HALF_TRAVEL);
#else
    case 0:
    case 6:
        OPEN_POSITIVE(slideZ)
        break;
    case 8:
        OPEN_NEGATIVE(slideZ)
        break;
    case 1:
    case 7:
        OPEN_POSITIVE(slideX)
        break;
    case 9:
        OPEN_NEGATIVE(slideX)
#endif
    }
    current->geometry->flags |= GroupDisabled;
    current->blockDelay = (int)manager->blockDelay;
    current->closeDelay = (int)manager->closeDelay;
    current->open = 1;
    goto draw;

closing:
    if (current->blockDelay) {
        --current->blockDelay;
        if (!current->blockDelay) {
            setDoorSurface(current->geometry, 4, 0);
            current->geometry->flags &= ~GroupDisabled;
        }
    } else if (current->closeDelay) {
        --current->closeDelay;
        if (!current->closeDelay)
            setDoorSurface(current->geometry, 4, 1);
    } else {
        current->open = 0;
        switch (current->type) {
#ifdef STACKED
        case 2:
            CLOSE_POSITIVE(slideZ)
            current->second.position.z = SETTING.secondZ + current->slideZ;
            if (current->slideZ >= HALF_TRAVEL)
                current->first.position.z = SETTING.z + (current->slideZ - HALF_TRAVEL);
            else
                current->first.position.z = SETTING.z;
            break;
        case 3:
            CLOSE_POSITIVE(slideZ)
            current->first.position.z = SETTING.z - current->slideZ;
            if (current->slideZ >= HALF_TRAVEL)
                current->second.position.z = SETTING.secondZ - (current->slideZ - HALF_TRAVEL);
            else
                current->second.position.z = SETTING.secondZ;
            break;
        case 4:
            CLOSE_POSITIVE(slideX)
            current->second.position.x = SETTING.secondX + current->slideX;
            if (current->slideX >= HALF_TRAVEL)
                current->first.position.x = SETTING.x + (current->slideX - HALF_TRAVEL);
            else
                current->first.position.x = SETTING.x;
            break;
        case 5:
            CLOSE_POSITIVE(slideX)
            current->first.position.x = SETTING.x - current->slideX;
            if (current->slideX >= HALF_TRAVEL)
                current->second.position.x = SETTING.secondX - (current->slideX - HALF_TRAVEL);
            else
                current->second.position.x = SETTING.secondX;
#else
        case 0:
        case 6:
            CLOSE_POSITIVE(slideZ)
            break;
        case 8:
            CLOSE_NEGATIVE(slideZ)
            break;
        case 1:
        case 7:
            CLOSE_POSITIVE(slideX)
            break;
        case 9:
            CLOSE_NEGATIVE(slideX)
#endif
        }
    }

draw:
#ifndef STACKED
    current->first.position.x = SETTING.x + current->slideX;
    current->first.position.z = SETTING.z + current->slideZ;
#endif
    if (!areaIsActive(&current->first.position, 0))
        return;
    advanceModelAnimation(&current->first);
    updateModelBounds(&current->first);
    drawStageModel(&current->first, 0);
#ifndef STACKED
    if (current->type < 6) {
        current->second.position.x = SETTING.secondX + -FLOAT_COMPONENT(current->slideX);
        current->second.position.z = SETTING.secondZ + -FLOAT_COMPONENT(current->slideZ);
#endif
        advanceModelAnimation(&current->second);
        updateModelBounds(&current->second);
        drawStageModel(&current->second, 0);
#ifndef STACKED
    }
#endif
}
