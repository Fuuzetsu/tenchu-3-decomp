    for (j = 0; j < 60; ++j) {
        switch (mist->phase[j]) {
        case 0:
            jointPosition(&mist->origin, mist->model, 10);
            axis.x = -sine(mist->model->rotation.y) * 8;
            axis.y = 0;
            axis.z = -cosine(mist->model->rotation.y) * 8;
            axis.w = 0;
            addVector(&mist->position[j], &mist->origin, &axis);
            mist->velocity[j].x = -0.5f + randomUnit();
            mist->velocity[j].y = -0.7f + randomUnit();
            mist->velocity[j].z = -0.5f + randomUnit();
            mist->velocity[j].w = 0;
            scaleXYZ(&mist->velocity[j], &mist->velocity[j], Spread);
            addVector(&mist->velocity[j], &mist->velocity[j], &axis);
            mist->angle[j] = (-0.5f + randomUnit()) * 6.2831855f;
            mist->spin[j] = (-0.5f + randomUnit()) * 0.05f;
            mist->timer[j] = (short)randomBelow(Lifetime);
            mist->size[j] = randomUnit() * 5 + 2;
            mist->tile[j] = (short)randomBelow(4);
            if (j < 30)
                mist->alpha[j] = (unsigned char)(120 - (Lifetime - mist->timer[j]) * 2);
            else
                mist->alpha[j] = (unsigned char)(60 - (Lifetime - mist->timer[j]));
            ++mist->phase[j];
            break;
        case 1:
            mist->velocity[j].y -= 0.05f;
            addVector(&mist->position[j], &mist->position[j], &mist->velocity[j]);
            mist->angle[j] = wrapAngle(mist->angle[j] + mist->spin[j]);
            if (mist->timer[j])
                --mist->timer[j];
            mist->size[j] += Growth;
            if (!(mist->timer[j] % 5))
                ++mist->tile[j];
            if (mist->tile[j] > 3)
                mist->tile[j] = 0;
            if (j < 30 && mist->alpha[j] >= 2)
                mist->alpha[j] -= 2;
            else if (mist->alpha[j] >= 1)
                mist->alpha[j] -= 1;
            if (mist->life < Lifetime && mist->alpha[j] >= 1)
                mist->alpha[j] -= 1;
            if (!mist->timer[j] && mist->life > Lifetime)
                mist->phase[j] = 0;
            break;
        }
    }
