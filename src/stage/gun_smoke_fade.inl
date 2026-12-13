            if (current->life[i])
                --current->life[i];
            current->radius[i] += 2;
            if (current->life[i] % 10 == 0)
                ++current->tile[i];
            if (current->tile[i] > 3)
                current->tile[i] = 0;
