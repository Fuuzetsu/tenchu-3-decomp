    ApiMatrix viewMatrix, world;
    ApiVector4 test;
    TexturedPoint face[4];
    int slot;
    effectView(screen, &viewMatrix);
    apiInverse(&world, 0, &viewMatrix);
    world.rows[3].w = 1;
    face[0].u = face[2].u = 224.5f / 256;
    face[1].u = face[3].u = 255.5f / 256;
    face[0].v = face[1].v = 64.5f / 256;
    face[2].v = face[3].v = 95.5f / 256;
    face[0].color = face[1].color = face[2].color = face[3].color = glintColor;
    for (slot = 0; slot < 3; ++slot) {
        if (!bolt->phase[slot])
            continue;
        if (!bolt->life[slot])
            continue;
#include "arc_points.inl"
    }
