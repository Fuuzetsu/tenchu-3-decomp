    ApiMatrix base;
    int arc, k, lineCount;
    apiIdentity(&base);
    for (arc = 0; arc < 3; ++arc) {
        if (!bolt->phase[arc])
            continue;
        if (!bolt->life[arc])
            continue;
        beginEffect(effectViewIndex);
        appendEffectWord(EFFECT_ADDRESS((drawSolidList<LineList, BlendOne>)));
        appendEffectFloat(0);
        appendEffectWord(WorldColorFormat);
        appendEffectWord(sizeof(ScreenPoint));
        appendEffectMatrix(&base);
        for (k = 0, lineCount = 0; k < 7; ++k) {
            ScreenPoint line[2];
            line[0].x = FLOAT_COMPONENT(bolt->point[arc][k].x);
            line[1].x = FLOAT_COMPONENT(bolt->point[arc][k + 1].x);
            line[0].y = -bolt->point[arc][k].y;
            line[1].y = -bolt->point[arc][k + 1].y;
            line[0].z = FLOAT_COMPONENT(bolt->point[arc][k].z);
            line[1].z = FLOAT_COMPONENT(bolt->point[arc][k + 1].z);
            unsigned char fade[2];
            fade[0] = (unsigned char)((8 - k) * 14);
            fade[1] = (unsigned char)((8 - k - 1) * 14);
            line[0].color = LINE_COLOR(fade[0]);
            line[1].color = LINE_COLOR(fade[1]);
            APPEND_SOLID_VERTEX(line[0]);
            APPEND_SOLID_VERTEX(line[1]);
            ++lineCount;
        }
        appendEffectWord(lineCount);
        endEffect();
    }
#undef LINE_COLOR
