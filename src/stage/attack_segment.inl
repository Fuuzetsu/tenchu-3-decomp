    struct {
        Vec4 end, oldStart, start, low, currentLow, oldEnd;
        Vec4 minimum, maximum;
        Vec4 *points;
        int endJoint;
        float radius;
        int mask;
        float reach;
        int startJoint;
    } s;
    item->owner->shape = 1;
    s.reach = 1;
    s.mask = item->parentModel->renderFlags & 0xf0000;
#ifndef TWIN_SEGMENT
    if (s.mask == 0x80000) {
        s.mask = renderFrame & 1 ? 0x20000 : 0xa0000;
        item->parentModel->renderFlags |= 0x1000000;
    }
    if ((item->id == 0 || item->id == 3) && (s.mask == 0x10000 || s.mask == 0x90000))
        s.mask = 0x70000;
#endif
    switch (s.mask) {
    default:
        copyVector(&item->endpoints[0], &((EquipmentAttachment *)item)->trail[item->trailIndex][0]);
        copyVector(&item->endpoints[1], &((EquipmentAttachment *)item)->trail[item->trailIndex][1]);
        s.startJoint = s.endJoint = 0;
        break;
#ifndef TWIN_SEGMENT
    case 0x20000:
        s.startJoint = 15;
        s.endJoint = 4;
        s.reach = 1.5f;
        break;
    case 0xa0000:
        s.startJoint = 19;
        s.endJoint = 6;
        s.reach = 1.5f;
        break;
    case 0x30000:
        s.startJoint = 13;
        s.endJoint = 14;
        s.reach = 1.8f;
        break;
    case 0xb0000:
        s.startJoint = 17;
        s.endJoint = 18;
        s.reach = 1.8f;
        break;
    case 0x40000:
        s.startJoint = 23;
        s.endJoint = 24;
        s.reach = 1.2f;
        break;
    case 0xc0000:
        s.startJoint = 28;
        s.endJoint = 29;
        s.reach = 1.2f;
        break;
    case 0x50000:
        s.startJoint = 9;
        s.endJoint = 11;
        s.reach = 1.5f;
        break;
    case 0x60000:
        item->owner->shape = 2;
        s.startJoint = 20;
        s.endJoint = 11;
        break;
#endif
    case 0x70000:
        copyVector(&item->endpoints[0], &item->owner->position);
        copyVector(&item->endpoints[1], &item->endpoints[0]);
        s.radius = FLOAT_COMPONENT(item->owner->radius);
        item->endpoints[0].x -= s.radius;
        item->endpoints[0].y += item->owner->height;
        item->endpoints[0].z -= s.radius;
        item->endpoints[1].x += s.radius;
        item->endpoints[1].z += s.radius;
        s.startJoint = s.endJoint = 0;
    }
    if (s.startJoint) {
        jointPosition(&item->endpoints[0], item->parentModel, s.startJoint);
        jointPosition(&item->endpoints[1], item->parentModel, s.endJoint);
        extendSegment(&item->endpoints[1], &item->endpoints[1], &item->endpoints[0], s.reach);
    }
    if (item->parentModel->renderFlags & 0x1000000) {
        switch (item->id) {
#ifdef TWIN_SEGMENT
        case 34: case 35:
#else
        PAIRED_MODELS:
#endif
            if (!item->children[1])
                break;
        default:
            item->parentModel->renderFlags &= ~0x1000000;
        }
        copyVector(&item->previousEndpoints[0], &item->endpoints[0]);
        copyVector(&item->previousEndpoints[1], &item->endpoints[1]);
    }

    // Enclose both segments, including movement since the previous frame.
    s.points = item->sweep;
    memcpy(&s.start, &s.points[0], sizeof(Vec4));
    memcpy(&s.end, &s.points[1], sizeof(Vec4));
    memcpy(&s.oldStart, &s.points[2], sizeof(Vec4));
    memcpy(&s.oldEnd, &s.points[3], sizeof(Vec4));
    EXTREME(LOWER_COMPONENT, s.currentLow, s.start, s.end);
    EXTREME(UPPER_COMPONENT, s.start, s.start, s.end);
    EXTREME(LOWER_COMPONENT, s.low, s.oldStart, s.oldEnd);
    EXTREME(UPPER_COMPONENT, s.oldStart, s.oldStart, s.oldEnd);
    EXTREME(LOWER_COMPONENT, s.low, s.currentLow, s.low);
    EXTREME(UPPER_COMPONENT, s.start, s.start, s.oldStart);
    memcpy(&s.minimum, &s.low, sizeof(Vec4));
    memcpy(&s.maximum, &s.start, sizeof(Vec4));

#ifdef TWIN_SEGMENT
    if (s.mask == 0x10000) {
        if (PRIMARY_BINDING)
            setBodySegment(item->owner, &s.minimum, &s.maximum);
    } else if (s.mask == 0x90000) {
        if (item->mode == 6 || item->mode == 7)
            setBodySegment(item->owner, &s.minimum, &s.maximum);
    } else if (s.mask == 0xa0000) {
#else
    switch (item->id) {
    PAIRED_MODELS:
#endif
        if (PRIMARY_BINDING) {
            if (renderFrame & 1)
                setBodySegment(item->owner, &s.minimum, &s.maximum);
        } else {
            if (!(renderFrame & 1))
                setBodySegment(item->owner, &s.minimum, &s.maximum);
        }
#ifdef TWIN_SEGMENT
    } else {
#else
        break;
    default:
#endif
        setBodySegment(item->owner, &s.minimum, &s.maximum);
    }
    if (item->owner->damage <= 0.0f) {
        item->owner->damage = 5.0f;
        item->owner->damageFlags = 0;
    }
