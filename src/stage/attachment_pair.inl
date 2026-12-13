    ActorAttachment *current = (ActorAttachment *)data;
    int active = 0;
    WeaponPreset *profile = &weaponPresets[current->id];
    switch (current->phase) {
    case 0:
#ifndef REMOTE_ATTACHMENT
        initSharedModel(&current->lighting, &profile->offset, 0, &legacyEquipment[current->id], 0);
        initBaseMotion(&current->lighting, 0);
#endif
        setOrigin(&current->lighting.position);
        zeroVector(&current->lighting.rotation);
        current->lighting.nearest[1] = 1;
        current->lighting.nearest[2] = 2;
        current->lighting.nearest[3] = 30;
        current->lighting.viewDetail[1] = 128;
        current->lighting.viewDetail[0] = 128;
#ifdef REMOTE_ATTACHMENT
        current->alternate = emptyTask;
#else
        current->alternate = redrawPairedAttachment;
#endif
    case 1:
        if (current->parentModel) {
            attachModel(&current->lighting, current->parentModel, (unsigned short)current->mode, 1);
            ++current->phase;
        }
    case 2:
        if (enemyShutdown) {
            current->alternate = 0;
            ++current->phase;
            return;
        }
        break;
    case 3:
#ifndef REMOTE_ATTACHMENT
        releaseLegacyModel(&current->lighting);
#endif
        destroyTask(current);
        return;
    }
    if (!(current->parentModel->renderFlags & 0x80000000) && (current->parentModel->flags & 0x300)) {
        current->lighting.ambientIndex = current->parentModel->ambientIndex;
        current->lighting.nearestPair = current->parentModel->nearestPair;
#ifndef REMOTE_ATTACHMENT
        if ((current->parentModel->submittedFrame == renderFrame) != 0) {
            advanceModelAnimation(&current->lighting);
            setProjection(&current->lighting.transform);
            drawModel(&current->lighting, 0x1002);
        }
#endif
    }
