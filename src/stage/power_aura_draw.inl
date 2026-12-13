{
    ApiMatrix modelMatrix, camera;
    ApiVector4 center, point;
    point = center = ApiVector4(0, 0, 0, 1);
    int bone, count, index;
    TexturedPoint v[4];
    for (bone = 0, count = 0; bone < 6; ++bone) {
        for (index = 0; index < 4; ++index) {
            center.x += aura->position[bone][index].x;
            center.y += -aura->position[bone][index].y;
            center.z += aura->position[bone][index].z;
        }
    }
    center.x /= 24;
    center.y /= 24;
    center.z /= 24;
    center.w = 1;
    effectView(screen, &camera);
    apiInverse(&modelMatrix, 0, &camera);
    modelMatrix.rows[3].x = FLOAT_COMPONENT(center.x);
    modelMatrix.rows[3].y = FLOAT_COMPONENT(center.y);
    modelMatrix.rows[3].z = FLOAT_COMPONENT(center.z);
    modelMatrix.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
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
    for (bone = 0, count = 0; bone < 6; ++bone) {
        for (index = 0; index < 4; ++index) {
            if (!aura->phase[bone][index])
                continue;
            if (!aura->remaining[bone][index])
                continue;
            v[0].x = -aura->size[bone][index] + aura->position[bone][index].x - center.x;
            v[0].y = -aura->size[bone][index] - aura->position[bone][index].y - center.y;
            v[1].x = aura->size[bone][index] + aura->position[bone][index].x - center.x;
            v[1].y = -aura->size[bone][index] - aura->position[bone][index].y - center.y;
            v[2].x = -aura->size[bone][index] + aura->position[bone][index].x - center.x;
            v[2].y = aura->size[bone][index] - aura->position[bone][index].y - center.y;
            v[3].x = aura->size[bone][index] + aura->position[bone][index].x - center.x;
            v[3].y = aura->size[bone][index] - aura->position[bone][index].y - center.y;
            v[0].u = v[2].u = (aura->tile[bone][index] * 32.0f + 0.5f) / 256;
            v[1].u = v[3].u = v[0].u + 31.0f / 256;
            v[0].v = v[1].v = 0.5f / 256;
            v[2].v = v[3].v = 31.5f / 256;
            v[0].color = v[1].color = v[2].color = v[3].color =
                (AURA_ALPHA(aura->alpha[bone][index]) << 24) | AURA_RGB;
            APPEND_WORLD_VERTEX(v[0]);
            APPEND_WORLD_VERTEX(v[1]);
            APPEND_WORLD_VERTEX(v[3]);
            APPEND_WORLD_VERTEX(v[2]);
            ++count;
        }
    }
    appendEffectWord(count);
    endEffect();

    effectView(screen, &camera);
    apiInverse(&modelMatrix, 0, &camera);
    modelMatrix.rows[3].w = 1;
    v[0].x = -36;
    v[0].y = -36;
    v[1].x = 36;
    v[1].y = -36;
    v[2].x = -36;
    v[2].y = 36;
    v[3].x = 36;
    v[3].y = 36;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 224.5f / 256;
    v[1].u = v[3].u = 255.0f / 256;
    v[0].v = v[1].v = 64.5f / 256;
    v[2].v = v[3].v = 95.5f / 256;
    // The retail loop retains index == 4. The final iteration reaches
    // velocity[0][0] and the low byte of remaining[0][0]. Use byte
    // offsets across the adjacent arrays to keep each access in bounds.
#define GLOW_POSITION (*(const Vec4 *)(&aura->vectorStorage[bone * sizeof(aura->position[0])] + index * sizeof(Vec4)))
    for (bone = 0; bone < 6; ++bone) {
        point = ApiVector4(0, 0, 0, 1);
        effectCameraPosition(screen, &center);
        center.x -= GLOW_POSITION.x;
        center.y -= -GLOW_POSITION.y;
        center.z -= GLOW_POSITION.z;
        apiNormalize4(&center, &center);
        apiScale4(&center, &center, 30);
        center.x += GLOW_POSITION.x;
        center.y += -GLOW_POSITION.y;
        center.z += GLOW_POSITION.z;
        modelMatrix.rows[3].x = FLOAT_COMPONENT(center.x);
        modelMatrix.rows[3].y = FLOAT_COMPONENT(center.y);
        modelMatrix.rows[3].z = FLOAT_COMPONENT(center.z);
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(aura->fades[bone * 4 + index]) << 24) | AURA_RGB;
        QUEUE_EFFECT_QUAD(screen, modelMatrix, camera, point, v, drawTextureQuad<BlendOne>, 6, continue);
    }
}
#undef GLOW_POSITION
#undef AURA_RGB
#undef AURA_ALPHA
