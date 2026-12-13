{
#ifdef ROCK_COLUMNS
    enum { fieldRadius = 100, sizeRange = 10, growth = 1 };
#define LAUNCH_FACTOR 0.05f
#define BRAKING 0.3f
#else
    enum { fieldRadius = 200, sizeRange = 20, growth = 2 };
#define LAUNCH_FACTOR 0.07f
#define BRAKING 0.6f
#endif
    int i;
    Vec4 offset;
    float angle, range;
    for (i = 0; i < int(sizeof(columns->phase) / sizeof(short)); ++i) {
        switch (columns->phase[i]) {
        case 0:
            range = randomUnit() * fieldRadius;
            angle = (randomUnit() + -0.5f) * 6.2831855f;
            offset.x = sine(angle) * range;
            offset.y = 50;
            offset.z = cosine(angle) * range;
            offset.w = 0;
            addVector(&columns->position[i], &offset, &effect->center);
            copyVector(&columns->base[i], &columns->position[i]);
            zeroVector(&columns->velocity[i]);
            columns->velocity[i].y = -(2 * fieldRadius - range) * LAUNCH_FACTOR;
            columns->tile[i] = (short)randomBelow(4);
            columns->size[i] = randomUnit() * sizeRange + sizeRange * 3;
            columns->timer[i] = (short)randomBelow(50);
            ++columns->phase[i];
            break;
        case 1:
            if (columns->velocity[i].y < -BRAKING)
                columns->velocity[i].y += BRAKING;
            addVector(&columns->position[i], &columns->position[i], &columns->velocity[i]);
            columns->position[i].y -= growth * 2;
            columns->size[i] += growth;
            columns->alpha[i] = (unsigned char)(columns->timer[i] * 2);
            if (columns->timer[i])
                --columns->timer[i];
            else if (effect->life > 50)
                columns->phase[i] = 0;
        }
    }
}
#undef BRAKING
#undef LAUNCH_FACTOR
