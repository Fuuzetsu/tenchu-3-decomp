    for (i = 0; i < 3; ++i) {
        switch (current->phase[i]) {
        case 0:
            copyVector(&current->position[i], &current->center);
            current->position[i].x = current->center.x + (randomUnit() + -0.5f) * 100;
            current->position[i].z = current->center.z + (randomUnit() + -0.5f) * 100;
            current->tile[i] = (short)randomBelow(4);
            current->alpha[i] = 30;
            current->size[i] = radius;
            ++current->phase[i];
            break;
        case 1:
            // All three slots advance the same counter.
            ++current->frame;
            if (current->frame >= 100)
                current->frame = 0;
            if (!(current->frame % 5)) {
                ++current->tile[i];
                if (current->tile[i] > 3)
                    current->tile[i] = 0;
            }
        }
        current->corners[i][0].x = current->position[i].x - current->size[i];
        current->corners[i][0].z = current->position[i].z;
        current->corners[i][1].x = current->position[i].x;
        current->corners[i][1].z = current->position[i].z - current->size[i];
        current->corners[i][2].x = current->position[i].x;
        current->corners[i][2].z = current->position[i].z + current->size[i];
        current->corners[i][3].x = current->position[i].x + current->size[i];
        current->corners[i][3].z = current->position[i].z;
    }
