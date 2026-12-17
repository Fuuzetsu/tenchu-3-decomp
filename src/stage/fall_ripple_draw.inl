{
    ApiMatrix world, view;
    ApiVector4 point;
    TexturedPoint v[4];
    effectView(0, &view);
    apiIdentity(&world);
    v[0].v = v[1].v = 208.5f / 256;
    v[2].v = v[3].v = 255.5f / 256;
    for (int i = 0; i < 3; ++i) {
        if (HIDE_RIPPLE(i))
            continue;
        int j, clipped[4];
        for (j = 0; j < 4; ++j) {
            v[j].x = effect->corners[i][j].x;
            v[j].y = -effect->corners[i][j].y + 5;
            v[j].z = effect->corners[i][j].z;
            CHECK_CORNER(j);
        }
        v[0].u = v[2].u = (effect->tile[i] + 64.5f) / 256;
        v[1].u = v[3].u = v[0].u + 47.0f / 256;
        v[0].color = v[1].color = v[2].color = v[3].color =
            (unsigned(effect->alpha[i]) << 24) | 0x666678;
        DRAW_RING(InverseSourceAlpha);
    }
}
#undef HIDE_RIPPLE
