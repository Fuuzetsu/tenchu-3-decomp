// Both ripple types use four axis points, translated about their mean.
// Each layer has its own offset above the water.
{
#ifdef WIDE_RING
    ApiMatrix world, view;
#else
    ApiMatrix view, world;
#endif
    ApiVector4 point, center;
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    point = center = ApiVector4(0, 0, 0, 1);
    int i;
    TexturedPoint v[4];
    for (i = 0; i < 4; ++i) {
        v[i].x = ring->edge[i].x;
        v[i].y = -ring->edge[i].y;
        v[i].z = ring->edge[i].z;
        if (ADDITIVE)
            v[i].y += 3.5f;
#ifdef WIDE_RING
        else
#else
        else if (layer == 2)
#endif
            v[i].y += 0.5f;
        center.x += v[i].x;
        center.y += v[i].y;
        center.z += v[i].z;
    }
    center.x /= 4;
    center.y /= 4;
    center.z /= 4;
    for (i = 0; i < 4; ++i) {
        v[i].x -= center.x;
        v[i].y -= center.y;
        v[i].z -= center.z;
    }
    world.rows[3].x = FLOAT_COMPONENT(center.x);
    world.rows[3].y = FLOAT_COMPONENT(center.y);
    world.rows[3].z = FLOAT_COMPONENT(center.z);

#define MAP_TILE(left, top, right, bottom) \
    v[0].u = (left) / 256; \
    v[0].v = (top) / 256; \
    v[1].u = (left) / 256; \
    v[1].v = (bottom) / 256; \
    v[2].u = (right) / 256; \
    v[2].v = (top) / 256; \
    v[3].u = (right) / 256; \
    v[3].v = (bottom) / 256

#define RING_COLOR(rgb) \
    v[0].color = v[1].color = v[2].color = v[3].color = ((unsigned)(unsigned char)alpha << 24) | rgb

#ifdef WIDE_RING
    switch (currentStage) {
    case 4: case 29:
        MAP_TILE(128.0f, 0.0f, 176.0f, 48.0f);
        break;
    default:
        MAP_TILE(64.0f, 208.0f, 112.0f, 256.0f);
    }
    unsigned alpha = (unsigned)(ring->alpha * 2.0);
    if (alpha > 255)
        alpha = 255;
    RING_COLOR(0x202020);
#else
    if (currentStage == 1) {
        MAP_TILE(64.0f, 208.0f, 112.0f, 256.0f);
    } else {
        MAP_TILE(tile * 48.0f + 64, 208.0f, tile * 48.0f + 112, 256.0f);
    }
    float brightness = alpha * 2.0f;
    if (brightness > 255)
        brightness = 255;
    alpha = (unsigned char)(unsigned)brightness;
    if (currentStage == 0 || currentStage == 16) {
        RING_COLOR(0x808080);
    } else if (currentStage == 28) {
        RING_COLOR(0x505050);
    } else {
        RING_COLOR(0x202020);
    }
#endif
#undef RING_COLOR
#undef MAP_TILE

    int outside[4];
#define TEST_POINT(n) \
    point.x = FLOAT_COMPONENT(v[n].x); \
    point.y = FLOAT_COMPONENT(v[n].y); \
    point.z = FLOAT_COMPONENT(v[n].z); \
    apiTransform4(&point, &point, &world); \
    apiTransform4(&point, &point, &view); \
    outside[n] = rejectEffect(effectViewIndex, point)
    TEST_POINT(0);
    TEST_POINT(1);
    TEST_POINT(2);
    TEST_POINT(3);
#undef TEST_POINT
    if (outside[0] && outside[1] && outside[2] && outside[3])
        return;
    beginEffect(effectViewIndex);
    if (ADDITIVE)
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    else
        appendEffectWord(EFFECT_ADDRESS(subtractTextureQuad));
    appendEffectFloat(point.z);
    appendEffectWord(4);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    APPEND_QUAD(v, APPEND_WORLD_VERTEX);
    endEffect();
}
#undef ADDITIVE
#undef WIDE_RING
