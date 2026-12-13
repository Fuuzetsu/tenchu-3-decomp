{
    ApiMatrix modelMatrix, camera;
    ApiVector4 center, point;
    point = center = ApiVector4(0, 0, 0, 1);
    int i, drawn;
    TexturedPoint fog[4];
    // Only the first half contributes to this batch. Clip each particle
    // after opening the packet, which can leave the batch empty.
    for (i = 0; i < PARTICLES; ++i) {
        center.x += cloud->position[i].x;
        center.y += -cloud->position[i].y;
        center.z += cloud->position[i].z;
    }
    center /= PARTICLES;
    center.w = 1;
    effectView(screen, &camera);
    apiInverse(&modelMatrix, 0, &camera);
    modelMatrix.rows[3].x = FLOAT_COMPONENT(center.x);
    modelMatrix.rows[3].y = FLOAT_COMPONENT(center.y);
    modelMatrix.rows[3].z = FLOAT_COMPONENT(center.z);
    modelMatrix.rows[3].w = 1;
    fog[0].v = fog[1].v = (ROW + 0.5f) / 256;
    fog[2].v = fog[3].v = (ROW + 31.5f) / 256;
    beginEffect(screen);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
    appendEffectFloat(point.z);
    appendEffectWord(6);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&modelMatrix);
    for (i = 0, drawn = 0; i < PARTICLES; ++i) {
        if (!cloud->phase[i])
            continue;
        if (!cloud->remaining[i])
            continue;
#ifdef SMOKE_DIAMOND
        fog[0].x = cloud->position[i].x - cloud->size[i] - center.x;
        fog[0].y = -cloud->position[i].y - center.y;
        fog[0].z = cloud->position[i].z - center.z;
        fog[1].x = cloud->position[i].x - center.x;
        fog[1].y = -cloud->position[i].y + cloud->size[i] - center.y;
        fog[1].z = cloud->position[i].z - center.z;
        fog[2].x = cloud->position[i].x - center.x;
        fog[2].y = -cloud->position[i].y - cloud->size[i] - center.y;
        fog[2].z = cloud->position[i].z - center.z;
        fog[3].x = cloud->position[i].x + cloud->size[i] - center.x;
        fog[3].y = -cloud->position[i].y - center.y;
        fog[3].z = cloud->position[i].z - center.z;
#else
        CLOUD_CORNERS();
#endif
        point.x = (fog[0].x + fog[1].x + fog[2].x + fog[3].x) / 4;
        point.y = (fog[0].y + fog[1].y + fog[2].y + fog[3].y) / 4;
        point.z = (fog[0].z + fog[1].z + fog[2].z + fog[3].z) / 4;
        apiTransform4(&point, &point, &modelMatrix);
        apiTransform4(&point, &point, &camera);
        if (rejectEffect(screen, point))
            continue;
        APPEND_CLOUD(COLOR);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
#ifdef FIRST_FIRE
    // Only aeFire adds a second, additive batch. Here clipping tests
    // the center of the batch once before any vertices are submitted.
    point = center = ApiVector4(0, 0, 0, 1);
    for (i = 10; i < 20; ++i) {
        center.x += cloud->position[i].x;
        center.y += -cloud->position[i].y;
        center.z += cloud->position[i].z;
    }
    center.x /= 10;
    center.y /= 10;
    center.z /= 10;
    effectView(screen, &camera);
    apiInverse(&modelMatrix, 0, &camera);
    modelMatrix.rows[3].x = FLOAT_COMPONENT(center.x);
    modelMatrix.rows[3].y = FLOAT_COMPONENT(center.y);
    modelMatrix.rows[3].z = FLOAT_COMPONENT(center.z);
    modelMatrix.rows[3].w = 1;
    fog[0].v = fog[1].v = (ROW + 0.5f) / 256;
    fog[2].v = fog[3].v = (ROW + 31.5f) / 256;
    apiTransform4(&point, &point, &modelMatrix);
    apiTransform4(&point, &point, &camera);
    if (rejectEffect(screen, point))
        return;
    beginEffect(screen);
    appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
    appendEffectFloat(point.z);
    appendEffectWord(6);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&modelMatrix);
    for (i = 10, drawn = 0; i < 20; ++i) {
        if (!cloud->phase[i])
            continue;
        if (!cloud->remaining[i])
            continue;
        CLOUD_CORNERS();
        APPEND_CLOUD(COLOR);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
#endif
}
#undef COLOR
#undef PARTICLES
#undef ROW
