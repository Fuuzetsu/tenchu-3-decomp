    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    int i, drawn;
    ScreenPoint line[2];
    effectView(effectViewIndex, &viewMatrix);
    apiIdentity(&world);
    // The packet depth is read before the first midpoint is assigned.
    beginEffect(effectViewIndex);
    appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
    appendEffectFloat(test.z);
    appendEffectWord(WorldColorFormat);
    appendEffectWord(sizeof(ScreenPoint));
    appendEffectMatrix(&world);
    for (i = 0, drawn = 0; i < 20; ++i) {
        if (!current->phase[i])
            continue;
        if (!current->life[i])
            continue;
        line[0].x = FLOAT_COMPONENT(current->point[i][0].x);
        line[0].y = -current->point[i][0].y;
        line[0].z = FLOAT_COMPONENT(current->point[i][0].z);
        line[1].x = FLOAT_COMPONENT(current->point[i][LAST_POINT].x);
        line[1].y = -current->point[i][LAST_POINT].y;
        line[1].z = FLOAT_COMPONENT(current->point[i][LAST_POINT].z);
#ifdef FRAGMENTS
        line[0].color = (unsigned(current->alpha[i]) << 24) | 0x605850;
        line[1].color = (unsigned(current->alpha[i]) << 24) | 0x807880;
#else
        line[0].color = 0xffe890;
        line[1].color = (unsigned(current->alpha[i]) << 24) | 0xff8850;
#endif
        test.x = (line[0].x + line[1].x) / 2;
        test.y = (line[0].y + line[1].y) / 2;
        test.z = (line[0].z + line[1].z) / 2;
        test.w = 1;
        apiTransform4(&test, &test, &viewMatrix);
        if (rejectEffect(effectViewIndex, test))
            continue;
        APPEND_SOLID_VERTEX(line[0]);
        APPEND_SOLID_VERTEX(line[1]);
        ++drawn;
    }
    appendEffectWord(drawn);
    endEffect();
#undef FRAGMENTS
#undef LAST_POINT
