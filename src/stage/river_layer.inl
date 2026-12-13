    beginEffect(0);
    appendEffectWord(EFFECT_ADDRESS(drawTransformedQuads));
    appendEffectFloat(point.z);
    appendEffectWord(236);
    appendEffectWord(WorldTextureFormat);
    appendEffectWord(sizeof(TexturedPoint));
    appendEffectMatrix(&world);
    appendEffectMatrix(&textureMatrix);
    for (i = 0, numQuads = 0; i < water->grid.cellCount; ++i) {
        row = i / columns;
        c = i % columns;
        RIVER_POSITION(0, row, c);
        RIVER_POSITION(1, row, c + 1);
        RIVER_POSITION(2, row + 1, c + 1);
        RIVER_POSITION(3, row + 1, c);
        v[0].u = water->grid.cells[i].uv[0].u / 4096.0f;
        v[1].u = water->grid.cells[i].uv[1].u / 4096.0f;
        v[2].u = water->grid.cells[i].uv[3].u / 4096.0f;
        v[3].u = water->grid.cells[i].uv[2].u / 4096.0f;
        v[0].v = water->grid.cells[i].uv[0].v / 4096.0f;
        v[1].v = water->grid.cells[i].uv[1].v / 4096.0f;
        v[2].v = water->grid.cells[i].uv[3].v / 4096.0f;
        v[3].v = water->grid.cells[i].uv[2].v / 4096.0f;
        v[0].color = RIVER_COLOR(water->grid.cells[i].vertex[0].color);
        v[1].color = RIVER_COLOR(water->grid.cells[i].vertex[1].color);
        v[2].color = RIVER_COLOR(water->grid.cells[i].vertex[3].color);
        v[3].color = RIVER_COLOR(water->grid.cells[i].vertex[2].color);
        CHECK_POINT(0);
        CHECK_POINT(1);
        CHECK_POINT(2);
        CHECK_POINT(3);
        if (clipped[0] && clipped[1] && clipped[2] && clipped[3])
            continue;
        APPEND_QUAD(v, APPEND_WORLD_VERTEX);
        ++numQuads;
    }
    appendEffectWord(numQuads);
    endEffect();
