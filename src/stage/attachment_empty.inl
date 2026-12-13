    ActorAttachment *current = (ActorAttachment *)data;
    int active = 0;
    int k;
    Vec4 midpoint;
    copyVector(&current->previousEndpoints[0], &current->endpoints[0]);
    copyVector(&current->previousEndpoints[1], &current->endpoints[1]);
    switch (current->phase) {
    case 0:
        for (k = 0; k < 4; ++k) {
            current->lighting.viewSlots[k] = 0;
            current->lighting.channels[k] = 0;
            current->lighting.channelParts[k] = 0;
        }
        current->lighting.highlighted = 0;
        current->lighting.joints = 0;
        current->lighting.submittedFrame = 0;
        current->lighting.requestedFrame = 0;
        ++current->phase;
        break;
    case 1:
        ++current->phase;
        break;
    case 2:
        if (enemyShutdown) {
            ++current->phase;
            return;
        }
        break;
    case 3:
        destroyTask(current);
        return;
    }
    if ((current->parentModel->renderFlags & 0xf0000) == 0x60000)
        active = 1;
    else
        current->owner->shape = 0;
    if (current->parentModel->renderFlags & 0x400000)
        active = 1;
#ifndef REMOTE_ATTACHMENT
    if (active && (current->parentModel->renderFlags & 0x400000))
        updateAttackSegment(current);
#endif
    if (current->parentModel->renderFlags & 0x800000) {
        addDisplacement(&midpoint, &current->owner->source->segmentStart, &current->owner->source->segmentEnd);
        scaleXYZInPlace(&midpoint, 0.5f);
        createGEffect(truncateFloat(current->owner->source->damage) << 2, &midpoint,
                      &contactLight, &bodyContactColor);
        current->parentModel->renderFlags &= ~0x800000;
    }
