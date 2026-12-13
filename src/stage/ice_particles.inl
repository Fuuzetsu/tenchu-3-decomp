void UPDATE_PARTICLES(IceEffect *effect, PARTICLES *cloud)
{
    int i;
    Vec4 delta;
    for (i = 0; i < PARTICLES::Count; ++i) {
        switch (cloud->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 10;
            delta.y = (randomUnit() + -0.5f) * 10;
            delta.z = (randomUnit() + -0.5f) * 10;
            delta.w = 0;
            addVector(&cloud->position[i], &effect->position, &delta);
            scaleXYZ(&delta, &effect->direction, (randomUnit() + -0.5f) * 80);
            addVector(&cloud->position[i], &cloud->position[i], &delta);
            zeroVector(&cloud->velocity[i]);
#ifdef CHIPS
            cloud->velocity[i].y = 0.1f;
#endif
            cloud->tile[i] = (short)randomBelow(4);
#ifdef CHIPS
            cloud->size[i] = randomUnit() * 5 + 5;
#else
            cloud->size[i] = randomUnit() * 10 + 30;
#endif
            cloud->timer[i] = (short)randomBelow(40);
            ++cloud->phase[i];
            break;
        case 1:
#ifdef CHIPS
            cloud->velocity[i].y += 0.04f;
#else
            cloud->velocity[i].y += 0.02f;
#endif
            addVector(&cloud->position[i], &cloud->position[i], &cloud->velocity[i]);
#ifdef CHIPS
            cloud->size[i] += 0.02f;
            cloud->alpha[i] = (unsigned char)(cloud->timer[i] * 3);
#else
            cloud->size[i] += 0.5f;
            cloud->alpha[i] = (unsigned char)cloud->timer[i];
#endif
            if (cloud->timer[i])
                --cloud->timer[i];
            else if (effect->life >= 40)
                cloud->phase[i] = 0;
        }
    }
}

void DRAW_PARTICLES(IceEffect *effect, PARTICLES *cloud)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        RENDER_PARTICLES(effect, cloud, i);
}

void RENDER_PARTICLES(IceEffect *effect, PARTICLES *cloud, int screen)
{
    ApiMatrix camera, world;
    ApiVector4 test;
    TexturedPoint v[4];
    effectView(screen, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
#ifdef CHIPS
    v[0].v = v[1].v = 128.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
    v[0].u = v[2].u = 128.5f / 256;
    v[1].u = v[3].u = 191.5f / 256;
#else
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
#endif
    for (int i = 0; i < PARTICLES::Count; ++i) {
        if (!cloud->phase[i])
            continue;
        if (!cloud->timer[i])
            continue;
        world.rows[3].x = FLOAT_COMPONENT(cloud->position[i].x);
        world.rows[3].y = -cloud->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(cloud->position[i].z);
        v[0].x = -cloud->size[i];
        v[0].y = -cloud->size[i];
        v[1].x = FLOAT_COMPONENT(cloud->size[i]);
        v[1].y = -cloud->size[i];
        v[2].x = -cloud->size[i];
        v[2].y = FLOAT_COMPONENT(cloud->size[i]);
        v[3].x = FLOAT_COMPONENT(cloud->size[i]);
        v[3].y = FLOAT_COMPONENT(cloud->size[i]);
#ifndef CHIPS
        v[0].u = v[2].u = (cloud->tile[i] * 32 + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
#endif
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(cloud->alpha[i]) << 24) | 0x808080;
        test = ApiVector4(0, 0, 0, 1);
#ifdef CHIPS
        QUEUE_EFFECT_QUAD(screen, world, camera, test, v, drawTextureQuad<BlendOne>, 2, continue);
#else
        QUEUE_EFFECT_QUAD(screen, world, camera, test, v, drawTextureQuad<BlendOne>, 6, continue);
#endif
    }
}

#undef PARTICLES
#undef UPDATE_PARTICLES
#undef DRAW_PARTICLES
#undef RENDER_PARTICLES
#undef CHIPS
