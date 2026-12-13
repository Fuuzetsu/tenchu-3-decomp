{
    ApiMatrix modelMatrix, camera;
    ApiVector4 point;
    TexturedPoint v[4];
    int i;
    effectView(screen, &camera);
    apiInverse(&modelMatrix, 0, &camera);
    modelMatrix.rows[3].w = 1;
    v[0].z = v[1].z = v[2].z = v[3].z = 0;
    v[0].u = v[2].u = 32.5f / 256;
    v[1].u = v[3].u = 63.5f / 256;
    v[0].v = v[1].v = 96.5f / 256;
    v[2].v = v[3].v = 127.5f / 256;
#ifndef SMOKE_SPRITES
    v[0].color = v[1].color = 0x606060;
#endif
    for (i = 0; i < 6; ++i) {
        point = ApiVector4(0, 0, 0, 1);
        modelMatrix.rows[3].x = FLOAT_COMPONENT(fire->points[i].x);
        modelMatrix.rows[3].y = -fire->points[i].y;
        modelMatrix.rows[3].z = FLOAT_COMPONENT(fire->points[i].z);
        v[0].x = -fire->size[i];
        v[1].x = -fire->size[i];
        v[2].x = FLOAT_COMPONENT(fire->size[i]);
        v[3].x = FLOAT_COMPONENT(fire->size[i]);
        v[0].y = -fire->size[i];
        v[1].y = FLOAT_COMPONENT(fire->size[i]);
#ifdef SMOKE_SPRITES
        v[2].y = -fire->size[i];
        v[3].y = FLOAT_COMPONENT(fire->size[i]);
        v[0].u = v[2].u = (fire->tile[i] * 32.0f + 0.5f) / 256;
        v[1].u = v[3].u = v[0].u + 31.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color = (unsigned(fire->alpha[i]) << 24) | 0x0e0505;
        QUEUE_EFFECT_QUAD(screen, modelMatrix, camera, point, v, drawTextureQuad<InverseSourceAlpha>, 6, continue);
#else
        v[2].y = -fire->size[i] * 2;
        v[3].y = fire->size[i] * 2;
        v[2].color = v[3].color = (unsigned(fire->alpha[i]) << 24) | 0x606060;
        QUEUE_EFFECT_QUAD(screen, modelMatrix, camera, point, v, drawTextureQuad<BlendOne>, 6, continue);
#endif
    }
}
