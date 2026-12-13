// Both layers choose the number of sprites independently for each viewport.
{
    int count = 8;
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    effectView(screen, &view);
    apiInverse(&world, 0, &view);
    world.rows[3].w = 1;
    if (emitter->model->viewDetail[screen] == 2)
        count = 4;
    if (emitter->model->viewDetail[screen] == 3)
        count = 2;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
#ifdef AURA_MIST
    v[0].v = v[1].v = 160.5f / 256;
    v[2].v = v[3].v = 191.5f / 256;
#else
    v[0].v = v[1].v = 0.5f / 256;
    v[2].v = v[3].v = 31.5f / 256;
#endif
    for (i = 0; i < count; ++i) {
        if (!effect->phase[i])
            continue;
        if (!effect->timer[i])
            continue;
        point = ApiVector4(0, 0, 0, 1);
        world.rows[3].x = FLOAT_COMPONENT(effect->position[i].x);
        world.rows[3].y = -effect->position[i].y;
        world.rows[3].z = FLOAT_COMPONENT(effect->position[i].z);
        v[0].x = 0.0f - effect->size[i];
        v[0].y = 0.0f - effect->size[i];
        v[1].x = FLOAT_COMPONENT(effect->size[i]);
        v[1].y = 0.0f - effect->size[i];
        v[2].x = 0.0f - effect->size[i];
        v[2].y = FLOAT_COMPONENT(effect->size[i]);
        v[3].x = FLOAT_COMPONENT(effect->size[i]);
        v[3].y = FLOAT_COMPONENT(effect->size[i]);
        v[0].u = v[2].u = (effect->tile[i] * 32.0f + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
#ifdef AURA_MIST
        if (emitter->model->modelId == 18)
            v[0].color = (unsigned(effect->alpha[i] >> 1) << 24) | 0x101010;
        else
            v[0].color = (unsigned(effect->alpha[i]) << 24) | 0x020202;
        v[1].color = v[2].color = v[3].color = v[0].color;
#else
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(effect->alpha[i]) << 24) | ((emitter->color & 0xff) << 16) |
            (emitter->color & 0xff00) | ((emitter->color & 0xff0000) >> 16);
#endif
        apiTransform4(&point, &point, &world);
        apiTransform4(&point, &point, &view);
        if (rejectEffect(screen, point))
            continue;
        beginEffect(screen);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(point.z);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
