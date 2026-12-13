{
    FlyingSprite *bug = (FlyingSprite *)task;
    int total = 1;
#if TEXTURE == 1
    ApiMatrix world, rotation, view;
#else
    ApiMatrix world, view, rotation;
#endif
    ApiVector4 center;
    float angle;
    TexturedPoint corners[4];
    int screen;
    if (!bug->phase)
        return;
    if (positionIsActive(bug->target) && distanceXYZ(bug->target, &primaryCamera->eye) < 2000) {
        if (gameFlags & SplitScreen)
            total = 2;
        if (bug->turn > 0)
            angle = wrapAngle(-bug->angle);
        else
            angle = wrapAngle(-bug->angle + 3.1415927f);
        corners[0].color = corners[1].color = corners[2].color = corners[3].color = COLOR;
        for (screen = 0; screen < total; ++screen) {
            effectView(screen, &view);
            apiTranslation(&world, bug->position.x, -bug->position.y, bug->position.z);
            apiRotateY(&rotation, angle);
            world = rotation * world;
            center = ApiVector4(0, 0, 0, 1);
            int corner;
            Vec4 coord;
            float jitter;
            for (corner = 0; corner < 4; ++corner) {
                copyVector(&coord, &WINGS[bug->frame / 3][corner]);
                jitter = (randomUnit() + -0.2f) * 2.0f;
                switch (corner) {
                case 0: coord.x -= jitter; break;
                case 1: coord.y += jitter; break;
                case 2: coord.y -= jitter; break;
                case 3: coord.x += jitter; break;
                }
                center.x += coord.x;
                center.y += coord.y;
                center.z += coord.z;
                corners[corner].x = FLOAT_COMPONENT(coord.x);
                corners[corner].y = FLOAT_COMPONENT(coord.y);
                corners[corner].z = FLOAT_COMPONENT(coord.z);
                corners[corner].u = UV[corner * 2] / 4096.0f;
                corners[corner].v = UV[corner * 2 + 1] / 4096.0f;
            }
            center /= 4.0f;
            center.w = 1;
            apiTransform4(&center, &center, &world);
            apiTransform4(&center, &center, &view);
            if (rejectEffect(screen, center))
                continue;
            beginEffect(screen);
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
            appendEffectFloat(center.z);
            appendEffectWord(TEXTURE);
            appendEffectWord(WorldTextureFormat);
            appendEffectWord(sizeof(TexturedPoint));
            appendEffectMatrix(&world);
            APPEND_QUAD(corners, APPEND_WORLD_VERTEX);
            endEffect();
        }
    }
}
#undef TEXTURE
#undef COLOR
#undef UV
#undef WINGS
