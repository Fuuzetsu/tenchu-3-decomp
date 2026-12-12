{
    ApiMatrix view, world;
    ApiVector4 center(0, 0, 0, 1);
    TexturedPoint v[4];
    effectView(viewIndex, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1.0f;
    world.rows[3].x = task->positions[index].x;
    world.rows[3].y = -task->positions[index].y;
    world.rows[3].z = FLOAT_COMPONENT(task->positions[index].z);
    X_EXTENT(effect->radius);
    Y_EXTENT(effect->radius);
#ifdef CANDLE
    if (task->flags & 4) {
        GLOW_CELL(160, 96);
    } else {
        GLOW_CELL(160, 64);
    }
#elif defined(LANTERN)
    GLOW_CELL(224, 64);
#else
    GLOW_CELL(160, 96);
#endif
    v[0].z = v[1].z = v[2].z = v[3].z = 0.0f;
    v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)effect->alpha << 24) | 0x6c3a14;
#ifdef CANDLE
    if (task->flags & 2) {
        if (task->flags & 32)
            v[0].color = ((unsigned)effect->alpha << 24) | 0x202060;
        else
            v[0].color = ((unsigned)effect->alpha << 24) | 0x804010;
    } else {
        if (task->flags & 32)
            v[0].color = ((unsigned)effect->alpha << 24) | 0x12444e;
        else
            v[0].color = ((unsigned)effect->alpha << 24) | 0xbc8a4e;
    }
    v[1].color = v[2].color = v[3].color = v[0].color;
#elif defined(LANTERN)
    if (task->flags & 64)
        v[0].color = ((unsigned)effect->alpha << 24) | 0x806c58;
    else if (task->flags & 32)
        v[0].color = ((unsigned)effect->alpha << 24) | 0x766c80;
    else
        v[0].color = ((unsigned)effect->alpha << 24) | 0x804e3a;
    v[1].color = v[2].color = v[3].color = v[0].color;
#endif
#ifdef LANTERN
    SUBMIT_GLOW(6);
#else
    SUBMIT_GLOW(2);
#endif
}
#undef CANDLE
#undef LANTERN
