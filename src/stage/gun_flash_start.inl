            current->life[i] = (short)randomBelow(10);
            current->radius[i] = randomUnit() * 5 + 20;
            current->tile[i] = (short)randomBelow(4);
            current->alpha[i] = (unsigned char)(100 - (10 - current->life[i]));
            ++current->phase[i];
