// The flat panes already contain four corners. Each shaft has four
// faces, with the last face wrapping back to the first edge.
#if WINDOW_STAGE == 10
#define WINDOW_VIEW effectViewIndex
#else
#define WINDOW_VIEW 0
#endif
#if WINDOW_STAGE == 1 || WINDOW_STAGE == 4
#define WINDOW_PANES
#define FACE_COUNT int(sizeof(BEAMS) / sizeof(BEAMS[0]))
#else
#define FACE_COUNT 4
#endif

    ApiMatrix base, camera;
    ApiVector4 pos;
    float distance[2];
    Vec4 origin;
    int rejected[4];
    TexturedPoint vertices[4];
    int slot;
    float z;
    int face;
    effectView(WINDOW_VIEW, &camera);
    apiIdentity(&base);
    for (face = 0; face < FACE_COUNT; ++face) {
        z = 0;
#if WINDOW_STAGE == 26
        pos = ApiVector4(0, 0, 0, 1);
#endif
        for (slot = 0; slot < 4; ++slot) {
#ifdef WINDOW_PANES
            vertices[slot].x = BEAMS[face][slot].x;
            vertices[slot].y = -BEAMS[face][slot].y;
            vertices[slot].z = BEAMS[face][slot].z;
#else
            vertices[slot].x = BEAMS[index][(slot + face * 2) % 8].x;
            vertices[slot].y = -BEAMS[index][(slot + face * 2) % 8].y;
            vertices[slot].z = BEAMS[index][(slot + face * 2) % 8].z;
#if WINDOW_STAGE == 2
            if (index < 18) {
                vertices[slot].x += 5426;
                vertices[slot].z -= 665;
            }
#endif
#endif
            pos.x = vertices[slot].x;
            pos.y = vertices[slot].y;
            pos.z = vertices[slot].z;
            pos.w = 1;
            z += vertices[slot].z;
            apiTransform4(&pos, &pos, &base);
            apiTransform4(&pos, &pos, &camera);
            rejected[slot] = rejectEffect(WINDOW_VIEW, pos);
        }
        z /= 4;
        if (!rejected[0] || !rejected[1] || !rejected[2] || !rejected[3]) {
            unsigned char alpha[4];
            origin.x = vertices[1].x;
            origin.y = vertices[1].y;
            origin.z = vertices[1].z;
            origin.w = 1;
            distance[0] = distanceXYZ(&primaryCamera->eye, &origin);
            origin.x = vertices[3].x;
            origin.y = vertices[3].y;
            origin.z = vertices[3].z;
            origin.w = 1;
            distance[1] = distanceXYZ(&primaryCamera->eye, &origin);
#ifdef WINDOW_PANES
            if (distance[0] > 2000 || distance[1] > 2000)
                continue;
#endif
#ifdef ITEM_ROOM
            if (!mode)
#endif
            {
                vertices[0].u = 0.245f;
                vertices[0].v = 0.245f;
                vertices[1].u = 0.245f;
                vertices[1].v = 0.495f;
                vertices[2].u = 0.495f;
                vertices[2].v = 0.245f;
                vertices[3].u = 0.495f;
                vertices[3].v = 0.495f;
            }
#if WINDOW_STAGE == 2
            if (window->flash) {
                if (index < 6)
                    alpha[0] = alpha[1] = 30;
                else if (index < 12)
                    alpha[0] = alpha[1] = 20;
                else if (index < 18)
                    alpha[0] = alpha[1] = 30;
                else
                    alpha[0] = alpha[1] = 20;
            } else {
                if (index < 6)
                    alpha[0] = alpha[1] = 20;
                else if (index < 12)
                    alpha[0] = alpha[1] = 10;
                else if (index < 18)
                    alpha[0] = alpha[1] = 0;
                else
                    alpha[0] = alpha[1] = 10;
            }
#elif defined(WINDOW_PANES)
            alpha[0] = alpha[1] = 55;
#elif defined(ITEM_ROOM)
            alpha[0] = alpha[1] = 10;
#else
            alpha[0] = alpha[1] = 20;
#endif
#ifdef ITEM_ROOM
#define EDGE_ALPHA(value) ((int)(value) & 255)
#else
#define EDGE_ALPHA(value) ((unsigned char)(int)(value))
#endif
            if (distance[0] < 100)
                alpha[0] = 0;
            else if (distance[0] < 300)
                alpha[0] = EDGE_ALPHA((distance[0] - 100) * 0.005f * alpha[0]);
            if (distance[1] < 100)
                alpha[1] = 0;
            else if (distance[1] < 300)
                alpha[1] = EDGE_ALPHA((distance[1] - 100) * 0.005f * alpha[1]);
#undef EDGE_ALPHA
#if WINDOW_STAGE == 2
            vertices[0].color = (alpha[0] << 24) | 0x373c41;
            vertices[2].color = (alpha[1] << 24) | 0x373c41;
            vertices[1].color = vertices[3].color = 0x373c41;
#elif defined(WINDOW_PANES)
            vertices[0].color = (alpha[0] << 24) | 0x0c0c0c;
            vertices[2].color = (alpha[1] << 24) | 0x0c0c0c;
            vertices[1].color = vertices[3].color = 0x0c0c0c;
#else
#ifdef ITEM_ROOM
#define WINDOW_COLOR(a) (((a) << 24) | 0x07606060)
#elif WINDOW_STAGE == 26
#define WINDOW_COLOR(a) (((a) * 2 << 24) | 0x606060)
#else
#define WINDOW_COLOR(a) (((a) << 24) | 0x606060)
#endif
            vertices[0].color = WINDOW_COLOR(alpha[0]);
            vertices[2].color = WINDOW_COLOR(alpha[1]);
            vertices[1].color = vertices[3].color = 0x808080;
#undef WINDOW_COLOR
#endif
            beginEffect(WINDOW_VIEW);
            appendEffectWord(EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
#if WINDOW_STAGE == 3
            appendEffectFloat(pos.z);
#else
            appendEffectFloat(z);
#endif
            appendEffectWord(8);
            appendEffectWord(WorldTextureFormat);
            appendEffectWord(sizeof(TexturedPoint));
            appendEffectMatrix(&base);
            APPEND_QUAD(vertices, APPEND_WORLD_VERTEX);
            endEffect();
        }
    }
#undef WINDOW_PANES
#undef WINDOW_VIEW
#undef FACE_COUNT
#undef BEAMS
#undef WINDOW_STAGE
