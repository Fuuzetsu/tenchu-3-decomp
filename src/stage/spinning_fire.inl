    ApiMatrix world, camera;
    ApiVector4 test;
    TexturedPoint face[4];
    effectView(view, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    face[0].z = face[1].z = face[2].z = face[3].z = 0;
    face[0].v = face[1].v = 160.5f / 256;
    face[2].v = face[3].v = 191.5f / 256;
    for (int i = 0; i < FIRE_COUNT; ++i) {
        if (!fire->phase[i])
            continue;
        if (!fire->life[i])
            continue;
        test = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(fire->position[i].x);
        world.rows[3].y = -fire->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(fire->position[i].z);
        face[0].x = -cosine(fire->angle[i]) * fire->radius[i];
        face[0].y = -sine(fire->angle[i]) * fire->radius[i];
        face[1].x = sine(fire->angle[i]) * fire->radius[i];
        face[1].y = -cosine(fire->angle[i]) * fire->radius[i];
        face[2].x = -sine(fire->angle[i]) * fire->radius[i];
        face[2].y = cosine(fire->angle[i]) * fire->radius[i];
        face[3].x = cosine(fire->angle[i]) * fire->radius[i];
        face[3].y = sine(fire->angle[i]) * fire->radius[i];
        face[0].u = face[2].u = (fire->tile[i] * 32.0f + 0.5f) / 256;
        face[1].u = face[3].u = face[0].u + 31.0f / 256;
#ifdef MURAMASA
        // The weapon's tint is constant even though the simulation updates alpha.
        if (blade->item->id == 7)
            face[0].color = 0x0c4e9450;
        else
            face[0].color = 0x067280ff;
        face[1].color = face[2].color = face[3].color = face[0].color;
#else
        face[0].color = face[1].color = face[2].color = face[3].color =
            (unsigned(fire->alpha[i] / 10) << 24) | 0x8358a5;
#endif
        QUEUE_EFFECT_QUAD(view, world, camera, test, face, drawTextureQuad<BlendOne>, 6, continue);
    }
#undef FIRE_COUNT
#undef MURAMASA
