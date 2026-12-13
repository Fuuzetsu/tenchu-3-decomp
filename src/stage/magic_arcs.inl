void DRAW_LINES(ARC_OWNER *effect, LAYER *bolt, int screen)
{
    ApiMatrix camera, world;
    TexturedPoint corners[4];
    enum { arcCount = sizeof(bolt->phase) / sizeof(short), points = sizeof(bolt->point[0]) / sizeof(Vec4) };
    effectView(screen, &camera);
    apiIdentity(&world);
    corners[0].u = corners[2].u = 64.5f / 256;
    corners[1].u = corners[3].u = 95.5f / 256;
    corners[0].v = corners[1].v = 144.5f / 256;
    corners[2].v = corners[3].v = 159.5f / 256;
    for (int arc = 0; arc < arcCount; ++arc) {
#ifdef ARM_SPARK
        if (arc == 10 && effect->phase < 2)
            break;
#elif defined(VERTICAL_BOLTS)
        if (!bolt->phase[arc])
            continue;
        if (!bolt->life[arc])
            continue;
#endif
        beginEffect(screen);
#ifdef ADDITIVE_ARCS
        if (arc < ADDITIVE_ARCS)
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
        else
            appendEffectWord(EFFECT_ADDRESS(subtractTextureQuads));
#else
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuads<BlendOne>));
#endif
        appendEffectFloat(0);
        appendEffectWord(6);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        int count = 0;
        for (int j = 0; j < points - 1; ++j) {
            corners[0].x = bolt->point[arc][j].x - bolt->width[arc][j];
            corners[1].x = bolt->point[arc][j].x + bolt->width[arc][j];
            corners[2].x = bolt->point[arc][j + 1].x - bolt->width[arc][j + 1];
            corners[3].x = bolt->point[arc][j + 1].x + bolt->width[arc][j + 1];
            corners[0].y = -bolt->point[arc][j].y;
            corners[1].y = -bolt->point[arc][j].y;
            corners[2].y = -bolt->point[arc][j + 1].y;
            corners[3].y = -bolt->point[arc][j + 1].y;
            corners[0].z = FLOAT_COMPONENT(bolt->point[arc][j].z);
            corners[1].z = FLOAT_COMPONENT(bolt->point[arc][j].z);
            corners[2].z = FLOAT_COMPONENT(bolt->point[arc][j + 1].z);
            corners[3].z = FLOAT_COMPONENT(bolt->point[arc][j + 1].z);
            unsigned char fade[2];
#ifdef VERTICAL_BOLTS
            fade[0] = (unsigned char)((points - j) * 20);
            fade[1] = (unsigned char)((points - j - 1) * 20);
#else
            if (!bolt->delay[arc]) {
                fade[0] = (unsigned char)((points - j) * 10);
                fade[1] = (unsigned char)((points - j - 1) * 10);
            } else {
                fade[0] = (unsigned char)(bolt->delay[arc] * 5);
                fade[1] = (unsigned char)((bolt->delay[arc] - 1) * 5);
            }
#endif
            corners[0].color = corners[1].color = (unsigned(fade[0]) << 24) | ARC_COLOR;
            corners[2].color = corners[3].color = (unsigned(fade[1]) << 24) | ARC_COLOR;
            APPEND_WORLD_VERTEX(corners[0]);
            APPEND_WORLD_VERTEX(corners[1]);
            APPEND_WORLD_VERTEX(corners[3]);
            APPEND_WORLD_VERTEX(corners[2]);
            ++count;
        }
        appendEffectWord(count);
        endEffect();
    }
}

void DRAW_POINTS(ARC_OWNER *effect, LAYER *bolt, int screen)
{
    ApiMatrix camera, world;
    ApiVector4 test;
    TexturedPoint face[4];
    int slot;
    enum { arcCount = sizeof(bolt->phase) / sizeof(short) };
    effectView(screen, &camera);
    apiInverse(&world, 0, &camera);
    world.rows[3].w = 1;
    face[0].u = face[2].u = 224.5f / 256;
    face[1].u = face[3].u = 255.5f / 256;
    face[0].v = face[1].v = 64.5f / 256;
    face[2].v = face[3].v = 95.5f / 256;
    face[0].color = face[1].color = face[2].color = face[3].color = (0x06000000 | ARC_COLOR);
    for (slot = 0; slot < arcCount; ++slot) {
#ifdef ARM_SPARK
        if (slot == 10 && effect->phase < 2)
            break;
#elif defined(VERTICAL_BOLTS)
        if (!bolt->phase[slot])
            continue;
        if (!bolt->life[slot])
            continue;
#endif
#include "arc_points.inl"
    }
}

#undef ADDITIVE_ARCS
#undef DRAW_LINES
#undef DRAW_POINTS
#undef LAYER
#undef VERTICAL_BOLTS
