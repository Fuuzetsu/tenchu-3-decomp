// Both passes submit two faces. The planes update also moves two
// additional faces that never reach the draw queue.
{
    ApiMatrix view, world;
    TexturedPoint points[4];
    int group, edge;
    effectView(effectViewIndex, &view);
    apiIdentity(&world);
    for (group = 0; group < 2; ++group) {
        for (edge = 0; edge < 4; ++edge) {
            points[edge].x = layer->point[group][edge].x;
            points[edge].y = -layer->point[group][edge].y;
            points[edge].z = layer->point[group][edge].z;
        }
        points[0].u = 0.002f;
        points[0].v = 0.502f;
        points[1].u = 0.4355f;
        points[1].v = 0.502f;
        points[3].u = 0.002f;
        points[3].v = 0.9355f;
        points[2].u = 0.4355f;
        points[2].v = 0.9355f;
        points[0].color = points[1].color = points[2].color = points[3].color =
            (unsigned(layer->alpha) << 24) | 0x808080;
        beginEffect(effectViewIndex);
        appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        appendEffectFloat(0);
        appendEffectWord(8);
        appendEffectWord(WorldTextureFormat);
        appendEffectWord(sizeof(TexturedPoint));
        appendEffectMatrix(&world);
        APPEND_QUAD(points, APPEND_WORLD_VERTEX);
        endEffect();
    }
}
