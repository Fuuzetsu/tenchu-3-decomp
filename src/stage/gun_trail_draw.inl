    ApiMatrix world, camera;
    ApiVector4 test;
    TexturedPoint face[4];
    effectView(view, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].v = face[1].v = TRAIL_TOP / 256;
    face[2].v = face[3].v = (TRAIL_TOP + 31) / 256;
    for (int i = 0; i < TRAIL_SLOTS; ++i) {
        if (!trail->phase[i])
            continue;
        if (!trail->alpha[i])
            continue;
        test = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(trail->position[i].x);
        world.rows[3].y = -trail->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(trail->position[i].z);
        face[0].x = FLOAT_COMPONENT(trail->radius[i]);
        face[1].x = 0;
        face[2].x = 0;
        face[3].x = -trail->radius[i];
        face[0].y = 0;
        face[1].y = FLOAT_COMPONENT(trail->radius[i]);
        face[2].y = -trail->radius[i];
        face[3].y = 0;
        face[0].u = face[2].u = (trail->tile[i] * 32.0f + 0.5f) / 256;
        face[1].u = face[3].u = face[0].u + 31.0f / 256;
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(TRAIL_ALPHA(i)) << 24) | 0x606060;
        QUEUE_EFFECT_QUAD(view, world, camera, test, face, drawTextureQuad<BlendOne>, 6, continue);
    }
#undef TRAIL_SLOTS
#undef TRAIL_TOP
#undef TRAIL_ALPHA
