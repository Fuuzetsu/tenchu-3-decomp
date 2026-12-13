    point = center = ApiVector4(0, 0, 0, 1);
    for (i = FIRST; i < LIMIT; ++i) {
        center.x += cloud->position[i].x;
        center.y += -cloud->position[i].y;
        center.z += cloud->position[i].z;
    }
    center.x /= LIMIT - FIRST;
    center.y /= LIMIT - FIRST;
    center.z /= LIMIT - FIRST;
#if FIRST == 0
    center.w = 1;
#endif
    effectView(screen, &camera);
    apiInverse(&modelMatrix, 0, &camera);
    modelMatrix.rows[3].x = FLOAT_COMPONENT(center.x);
    modelMatrix.rows[3].y = FLOAT_COMPONENT(center.y);
    modelMatrix.rows[3].z = FLOAT_COMPONENT(center.z);
    modelMatrix.rows[3].w = 1;
    fog[0].v = fog[1].v = 96.5f / 256;
    fog[2].v = fog[3].v = 127.5f / 256;
    apiTransform4(&point, &point, &modelMatrix);
    apiTransform4(&point, &point, &camera);
    if (rejectEffect(screen, point))
        return;
    beginEffect(screen);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BLEND>));
    appendEffectFloat(point.z);
    appendEffectWord(6);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&modelMatrix);
    for (i = FIRST, drawn = 0; i < LIMIT; ++i) {
        if (!cloud->phase[i])
            continue;
#ifdef KARYU_SMOKE
        fog[0].x = cloud->position[i].x - cosine(cloud->angle[i]) * cloud->size[i] - center.x;
        fog[1].x = cloud->position[i].x - sine(cloud->angle[i]) * cloud->size[i] - center.x;
        fog[2].x = cloud->position[i].x + sine(cloud->angle[i]) * cloud->size[i] - center.x;
        fog[3].x = cloud->position[i].x + cosine(cloud->angle[i]) * cloud->size[i] - center.x;
        fog[0].y = -cloud->position[i].y - sine(cloud->angle[i]) * cloud->size[i] - center.y;
        fog[1].y = -cloud->position[i].y + cosine(cloud->angle[i]) * cloud->size[i] - center.y;
        fog[2].y = -cloud->position[i].y - cosine(cloud->angle[i]) * cloud->size[i] - center.y;
        fog[3].y = -cloud->position[i].y + sine(cloud->angle[i]) * cloud->size[i] - center.y;
        fog[0].z = cloud->position[i].z - center.z;
        fog[1].z = cloud->position[i].z - center.z;
        fog[2].z = cloud->position[i].z - center.z;
        fog[3].z = cloud->position[i].z - center.z;
        fog[0].u = fog[2].u = (cloud->tile[i] * 32.0f + 0.5f) / 256;
        fog[1].u = fog[3].u = fog[0].u + 31.0f / 256;
        if (i < 8) {
            fog[0].color = (unsigned(cloud->alpha[i] / 2) << 24) | 0x808080;
            fog[0].v = fog[1].v = 64.5f / 256;
            fog[2].v = fog[3].v = 95.5f / 256;
        } else {
            fog[0].color = (unsigned(cloud->alpha[i]) << 24) | 0x101010;
            fog[0].v = fog[1].v = 32.5f / 256;
            fog[2].v = fog[3].v = 63.5f / 256;
        }
        fog[1].color = fog[2].color = fog[3].color = fog[0].color;
        APPEND_WORLD_VERTEX(fog[0]);
        APPEND_WORLD_VERTEX(fog[1]);
        APPEND_WORLD_VERTEX(fog[3]);
        APPEND_WORLD_VERTEX(fog[2]);
#else
        CLOUD_CORNERS();
        APPEND_CLOUD(0x5558c3);
#endif
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
#undef FIRST
#undef LIMIT
#undef BLEND
