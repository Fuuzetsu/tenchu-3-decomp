        if (current->flags & 2) {
            subtractPosition(&current->velocity, &current->target, &current->model.position);
            range = length(&current->velocity);
            normalizeXYZ(&current->velocity);
            scaleXYZInPlace(&current->velocity, itemPower(current->owner) * 20);
            current->velocity.y -= range * 0.001f + randomUnit() * 2;
        } else {
            setTranslation(&current->model.transform, &current->velocity);
            current->velocity.z = -20;
            setBoundsTransform(&current->model.transform);
            applyBoundsTransform(&current->velocity);
            scaleXYZInPlace(&current->velocity, itemPower(current->owner));
            current->velocity.y -= randomUnit() * 2.5f;
        }
        current->phase = 0;
        directionAngles(&current->model.rotation, &current->velocity);
