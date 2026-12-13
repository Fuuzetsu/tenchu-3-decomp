            if (current->life[i] % 5 == 0)
                ++current->tile[i];
            if (current->tile[i] > 3)
                current->tile[i] = 0;
            if (current->alpha[i] >= 1)
                current->alpha[i] -= 1;
            if (current->timer < 10 && current->alpha[i] >= 1)
                current->alpha[i] -= 1;
            if (!current->life[i] && current->timer > 10)
                current->phase[i] = 0;
