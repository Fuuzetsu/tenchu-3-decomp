            switch (current->phase[j][i]) {
            case 0:
                copyVector(&current->position[j][i], &SITES[j]);
                if (!MOTION[j].x)
                    current->position[j][i].x += (randomUnit() + -0.5f) * WIDTHS[j];
                if (!MOTION[j].z)
                    current->position[j][i].z += (randomUnit() + -0.5f) * WIDTHS[j];
                current->position[j][i].y += (randomUnit() + -0.5f) * HEIGHTS[j];
                current->size[j][i] = randomUnit() * 40 + 100;
#ifdef WIND_TILES
                current->tile[j][i] = (short)randomBelow(4);
#endif
                current->timer[j][i] = (short)randomBelow(30);
                current->alpha[j][i] = 32;
                ++current->phase[j][i];
                break;
            case 1:
                addVector(&current->position[j][i], &current->position[j][i], &MOTION[j]);
                if (current->timer[j][i])
                    --current->timer[j][i];
                else
                    current->phase[j][i] = 0;
            }
#undef SITES
#undef MOTION
#undef HEIGHTS
#undef WIDTHS
#undef WIND_TILES
