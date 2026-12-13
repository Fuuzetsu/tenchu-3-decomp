    struct {
        int index;
        Vec4 midpoint;
        WeaponPreset *profile;
        int visible;
        Vec4 rotation;
        int i, active;
        EquipmentAttachment *item;
    } s;
    s.item = (EquipmentAttachment *)data;
    s.active = 0;
    s.visible = 0;
    if (demoFlags & 1)
        return;
    s.profile = &weaponPresets[s.item->id];
    copyVector(&s.item->previousEndpoints[0], &s.item->endpoints[0]);
    copyVector(&s.item->previousEndpoints[1], &s.item->endpoints[1]);
    switch (s.item->phase) {
    case 0:
        copyVector(&s.rotation, &s.item->lighting.rotation);
#ifndef REMOTE_ATTACHMENT
        initSharedModel(&s.item->lighting, &s.profile->offset, 0, &legacyEquipment[s.item->id], 0);
#endif
        copyVector(&s.item->lighting.rotation, &s.rotation);
#ifndef REMOTE_ATTACHMENT
        initBaseMotion(&s.item->lighting, 0);
#endif
        setOrigin(&s.item->lighting.position);
        s.item->intensity = 0.0f;
        s.item->lighting.nearest[1] = 1;
        s.item->lighting.nearest[2] = 2;
        s.item->lighting.nearest[3] = 30;
        s.item->lighting.viewDetail[1] = 128;
        s.item->lighting.viewDetail[0] = 128;
        for (s.i = 0; s.i < 8; ++s.i) {
            copyVector(&s.item->trail[s.i][0], &weaponPresets[s.item->id].start);
            copyVector(&s.item->trail[s.i][1], &weaponPresets[s.item->id].end);
        }
#ifdef REMOTE_ATTACHMENT
        s.item->alternate = emptyTask;
#else
        s.item->alternate = redrawModelAttachment;
#endif
    case 1:
        if (s.item->parentModel) {
            attachModel(&s.item->lighting, s.item->parentModel, (unsigned short)s.item->mode, 0);
            ++s.item->phase;
        }
        break;
    case 2:
        if (enemyShutdown) {
            s.item->alternate = 0;
            ++s.item->phase;
            return;
        }
        break;
    case 3:
#ifndef REMOTE_ATTACHMENT
        releaseLegacyModel(&s.item->lighting);
#endif
        destroyTask(s.item);
        return;
    case 100:
        s.item->alternate = 0;
        ++s.item->phase;
        return;
    case 101:
        s.item->phase = 0;
        releaseLegacyModel(&s.item->lighting);
        return;
    }
    if ((s.item->parentModel->renderFlags & 0xf0000) == 0x60000)
        s.active = 1;
    else
        s.item->owner->shape = 0;
    s.visible = !(s.item->parentModel->renderFlags & 0x100000);
    s.visible |= s.profile->flags & 0x80000000;
#ifndef REMOTE_ATTACHMENT
    advanceModelAnimation(&s.item->lighting);
    setProjection(&s.item->lighting.transform);
#endif
    applyProjection(&s.item->trail[s.item->trailIndex][0], &s.profile->start);
    applyProjection(&s.item->trail[s.item->trailIndex][1], &s.profile->end);
    if (s.visible) {
        s.item->lighting.ambientIndex = s.item->parentModel->ambientIndex;
        s.item->lighting.nearestPair = s.item->parentModel->nearestPair;
        if ((s.item->parentModel->flags & 0x300)
#ifndef REMOTE_ATTACHMENT
            && !(s.item->parentModel->renderFlags & 0x80000000)
            && (s.item->parentModel->requestedFrame == renderFrame) != 0
#endif
        ) {
#ifndef REMOTE_ATTACHMENT
            drawModel(&s.item->lighting, 0x1002);
#endif
            s.active = 1;
        }
    }
    if (s.item->id == 30 || s.item->id == 32)
        s.active = 1;
    if (s.active) {
        if (s.item->parentModel->renderFlags & 0x200000) {
            s.item->intensity = 220.0f;
            if (renderFrame & 1)
                ++s.item->trailFrame;
        } else
            s.item->intensity *= 0.85f;
        if (s.item->intensity != 0.0f) {
            switch (s.item->id) {
            case 4: case 5: case 6: case 7:
                updateShortTrail(s.item);
                break;
            case 15: case 34: case 35:
                if (s.item->children[0])
                    updateShortTrail(s.item);
                else
                    updateAttachmentTrail(s.item);
                break;
            default:
                updateAttachmentTrail(s.item);
            }
        } else
            s.item->trailFrame = 0;
        switch (regionalEffectMode) {
        case 0: case 1: case 2:
            updateAttachmentBlood(s.item);
        }
#ifndef REMOTE_ATTACHMENT
        if (s.item->parentModel->renderFlags & 0x400000) {
            if (s.item->id == 34 || s.item->id == 35)
                updateTwinSegment(s.item);
            else
                updateAttackSegment(s.item);
        }
#endif
    }
    ++s.item->trailIndex;
    s.item->trailIndex &= 7;
    if (s.item->parentModel->renderFlags & 0x800000) {
        // This uses the new index, before its oldest sample is overwritten.
        if (s.visible) {
            s.index = s.item->trailIndex & 7;
            addDisplacement(&s.midpoint, &s.item->trail[s.index][0], &s.item->trail[s.index][1]);
            scaleXYZInPlace(&s.midpoint, 0.5f);
            createGEffect(truncateFloat(s.item->owner->source->damage) << 2, &s.midpoint,
                          &contactLight, &trailContactColor);
        } else {
            addDisplacement(&s.midpoint, &s.item->owner->source->segmentStart,
                            &s.item->owner->source->segmentEnd);
            scaleXYZInPlace(&s.midpoint, 0.5f);
            createGEffect(truncateFloat(s.item->owner->source->damage) << 2, &s.midpoint,
                          &contactLight, &bodyContactColor);
        }
        s.item->parentModel->renderFlags &= ~0x800000;
    }
    if (s.item->parentModel->renderFlags & 0x8000000) {
        createTuba(s.item);
        s.item->parentModel->renderFlags &= ~0x8000000;
    }
