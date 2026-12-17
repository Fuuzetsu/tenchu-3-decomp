    ApiMatrix modelMatrix, camera;
    ApiVector4 center, point;
    int i, drawn;
    TexturedPoint fog[4];

    // Inactive slots contribute to the shared depth and visibility test.
#ifdef ITEM_SMOKE
    center = ApiVector4(0, 0, 0, 1);
#else
    point = center = ApiVector4(0, 0, 0, 1);
#endif
    for (i = 0; i < SLOTS; ++i) {
        center.x += cloud->position[i].x;
        center.y += -cloud->position[i].y;
        center.z += cloud->position[i].z;
    }
    center.x /= SLOTS;
    center.y /= SLOTS;
    center.z /= SLOTS;
    center.w = 1;
    effectView(screen, &camera);
    apiInverse(&modelMatrix, 0, &camera);
    modelMatrix.rows[3].x = FLOAT_COMPONENT(center.x);
    modelMatrix.rows[3].y = FLOAT_COMPONENT(center.y);
    modelMatrix.rows[3].z = FLOAT_COMPONENT(center.z);
    modelMatrix.rows[3].w = 1;
    fog[0].v = fog[1].v = TOP / 256;
    fog[2].v = fog[3].v = (TOP + 31) / 256;
#ifdef ITEM_SMOKE
    // The item variant transforms the average again through the translated matrix.
    apiTransform4(&point, &center, &modelMatrix);
#else
    apiTransform4(&point, &point, &modelMatrix);
#endif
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
    for (i = 0, drawn = 0; i < SLOTS; ++i) {
        if (!cloud->phase[i])
            continue;
        if (!cloud->life[i])
            continue;
        fog[0].x = cloud->position[i].x - cloud->radius[i] - center.x;
        fog[0].y = -cloud->position[i].y - center.y;
        fog[0].z = cloud->position[i].z - center.z;
        fog[1].x = cloud->position[i].x - center.x;
        fog[1].y = -cloud->position[i].y + cloud->radius[i] - center.y;
        fog[1].z = cloud->position[i].z - center.z;
        fog[2].x = cloud->position[i].x - center.x;
        fog[2].y = -cloud->position[i].y - cloud->radius[i] - center.y;
        fog[2].z = cloud->position[i].z - center.z;
        fog[3].x = cloud->position[i].x + cloud->radius[i] - center.x;
        fog[3].y = -cloud->position[i].y - center.y;
        fog[3].z = cloud->position[i].z - center.z;
#ifdef ITEM_SMOKE
        fog[0].u = fog[2].u = cloud->tile[i] * 32.0f / 256;
#else
        fog[0].u = fog[2].u = cloud->tile[i] * 32.5f / 256;
#endif
        fog[1].u = fog[3].u = fog[0].u + 31.0f / 256;
        fog[0].color = fog[1].color = fog[2].color = fog[3].color =
            (unsigned(cloud->alpha[i]) << 24) | TINT;
        APPEND_WORLD_VERTEX(fog[0]);
        APPEND_WORLD_VERTEX(fog[1]);
        APPEND_WORLD_VERTEX(fog[3]);
        APPEND_WORLD_VERTEX(fog[2]);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
#undef SLOTS
#undef TOP
#undef BLEND
#undef TINT
#undef ITEM_SMOKE
