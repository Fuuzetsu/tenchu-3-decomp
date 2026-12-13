    if (distanceXYZ(&current->center, &primaryCamera->eye) < 3000) {
        for (i = 0; i < 3; ++i) {
            switch (current->phase[i]) {
            case 0:
                copyVector(&current->position[i], &current->center);
                current->position[i].x = current->center.x + (randomUnit() + -0.5f) * 100;
                current->position[i].z = current->center.z + (randomUnit() + -0.5f) * 100;
                current->corners[i][0].y = current->corners[i][1].y =
                    current->corners[i][2].y = current->corners[i][3].y = current->position[i].y;
                current->timer[i] = (short)(randomBelow(20) + 20);
                current->alpha[i] = (unsigned char)(current->timer[i] * brightness);
                current->size[i] = radius - (float)current->timer[i] * growth;
                ++current->phase[i];
                break;
            case 1:
                if (current->timer[i])
                    --current->timer[i];
                else
                    current->phase[i] = 0;
                if (current->alpha[i] >= 2)
                    current->alpha[i] -= 2;
                current->size[i] += growth;
            }
            current->corners[i][0].x = current->position[i].x - current->size[i];
            current->corners[i][0].z = current->position[i].z - current->size[i];
            current->corners[i][1].x = current->position[i].x + current->size[i];
            current->corners[i][1].z = current->position[i].z - current->size[i];
            current->corners[i][2].x = current->position[i].x - current->size[i];
            current->corners[i][2].z = current->position[i].z + current->size[i];
            current->corners[i][3].x = current->position[i].x + current->size[i];
            current->corners[i][3].z = current->position[i].z + current->size[i];
        }
        DRAW_RINGS(data);
    }
#undef DRAW_RINGS
