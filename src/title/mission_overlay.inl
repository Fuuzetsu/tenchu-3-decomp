// Draw the map, then only the routes through the last unlocked mission.
#define SUBMIT_LABEL() \
    packetCursor = resetPacketBlend(packetCursor); \
    packetCursor = clearPacketTexture(packetCursor); \
    packetCursor = setPacketTexture(packetCursor, output->texture); \
    packetCursor = submitSprite(packetCursor, output); \
    packetCursor = packetState(packetCursor, 0)
#define DRAW_LABEL() \
    prepareSprite(output, 2); \
    uploadResultPage(current->legacySlots[output->texture], 0); \
    SUBMIT_LABEL()

    output = spriteBuffer;
    for (i = 0; i < 2; ++i) {
        *output = current->labels[i];
        DRAW_LABEL();
    }
    for (i = 0; i < 10; ++i) {
        if (progress.missions[hero][i + 1].rank[0] < 0)
            break;
        buildSprite(output, &missionRoutes[hero][i]);
        output->corners[0].y -= (current->scroll >> 1) << 4;
        output->corners[1].y -= (current->scroll >> 1) << 4;
        DRAW_LABEL();
    }
    for (i = 2; i < 6; ++i) {
        *output = current->labels[i];
        DRAW_LABEL();
    }

    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 43);
    packetCursor = passPacket(packetCursor, 0);
    fog = (TexturedPacket *)spriteBuffer;

    // Each pass draws two scrolling strips at both edges of the map.
#define LEFT_FOG(u) \
    fog->st[0].s = fog->st[2].s = u; \
    fog->st[1].s = fog->st[3].s = u + 0.1f
#define RIGHT_FOG(u) \
    fog->st[0].s = fog->st[2].s = u + 0.1f; \
    fog->st[1].s = fog->st[3].s = u + 0.2f
#define DRAW_FOG(blend, depth, colorAtEdge, top, bottom) \
    packetCursor = setPacketBlend(packetCursor, blend); \
    fog->position[0].x = fog->position[2].x = 0x6c00; \
    fog->position[1].x = fog->position[3].x = 0x7800; \
    fog->position[0].y = fog->position[1].y = 0x7900; \
    fog->position[2].y = fog->position[3].y = 0x8900; \
    fog->position[0].z = fog->position[1].z = fog->position[2].z = fog->position[3].z = depth; \
    LEFT_FOG(current->frontU); \
    fog->st[0].t = fog->st[1].t = top; \
    fog->st[2].t = fog->st[3].t = bottom; \
    fog->color[0].q = fog->color[1].q = fog->color[2].q = fog->color[3].q = 1; \
    fog->color[0].rgba = fog->color[2].rgba = colorAtEdge; \
    fog->color[1].rgba = fog->color[3].rgba = 0x00808080; \
    fog->flags = SmoothShading | EnableBlend; \
    prepareResultQuad(fog, 4); \
    packetCursor = submitShadedQuad(packetCursor, fog); \
    LEFT_FOG(current->backU); \
    packetCursor = submitShadedQuad(packetCursor, fog); \
    fog->position[0].x = fog->position[2].x = 0x8800; \
    fog->position[1].x = fog->position[3].x = 0x9400; \
    RIGHT_FOG(current->frontU); \
    fog->color[0].rgba = fog->color[2].rgba = 0x00808080; \
    fog->color[1].rgba = fog->color[3].rgba = colorAtEdge; \
    packetCursor = submitShadedQuad(packetCursor, fog); \
    RIGHT_FOG(current->backU); \
    packetCursor = submitShadedQuad(packetCursor, fog)
    DRAW_FOG(PacketSubtractDestination, 0xfff800, 0x30808080, -0.1f, 1.1f);
    DRAW_FOG(PacketTranslucent, 0xfff900, 0x50808080, 0, 1.2f);
#undef DRAW_FOG
#undef RIGHT_FOG
#undef LEFT_FOG

    packetCursor = packetState(packetCursor, 0);
    current->frontU -= 0.0003f;
    current->backU -= 0.00012f;
    if (current->frontU <= 0)
        current->frontU += 1;
    if (current->backU <= 0)
        current->backU += 1;

    *output = current->labels[6];
    if (current->phase > 1) {
        SUBMIT_LABEL();
        for (i = 7; i < 16; ++i) {
            *output = current->labels[i];
            prepareSprite(output, 2);
            switch (i) {
            case 8:
                output->corners[0].x += (current->layout << 7) << 4;
                output->corners[1].x += (current->layout << 7) << 4;
                break;
            case 13:
                if (progress.missions[hero][current->mission].skillEarned)
                    output->rgba = 0x80808080;
                break;
            case 14:
                if (!current->mission)
                    output->rgba = 0x80404040;
                break;
            case 15:
                if (current->mission == lastMission ||
                    progress.missions[hero][current->mission + 1].rank[0] < 0)
                    output->rgba = 0x80404040;
                break;
            // Retained in the switch even though the loop stops at 15.
            case 16:
                if (!current->layout)
                    output->rgba = 0x80404040;
                break;
            case 17:
                if (current->layout == 2 ||
                    progress.missions[hero][current->mission].rank[current->layout + 1] < 0)
                    output->rgba = 0x80404040;
            }
            uploadResultPage(current->legacySlots[output->texture], 0);
            SUBMIT_LABEL();
        }
        buildSprite(output, &missionNumbers[current->mission]);
        DRAW_LABEL();
        buildSprite(output, &missionNames[hero][current->mission]);
        prepareSprite(output, 2);
        uploadResultPage(current->legacySlots[output->texture], 0);
        packetCursor = resetPacketBlend(packetCursor);
        setPacketBlend(0, PacketClamped);
        packetCursor = clearPacketTexture(packetCursor);
        packetCursor = setPacketTexture(packetCursor, output->texture);
        packetCursor = submitSprite(packetCursor, output);
        packetCursor = packetState(packetCursor, 0);

        for (i = 0; i < 3; ++i) {
            ranking = progress.missions[hero][current->mission].rank[i];
            // The first locked layout ends the row, even if a later rank exists.
            if (ranking < 0)
                break;
            buildSprite(output, &(hero == Tesshu ?
                (i == current->layout ? selectedTesshuRanks : otherTesshuRanks) :
                (i == current->layout ? selectedRanks : otherRanks))[ranking]);
            output->corners[0].x += (i << 7) << 4;
            output->corners[1].x += (i << 7) << 4;
            DRAW_LABEL();
        }
        box.corners[0].x = (missionMovie.x + 1728) << 4;
        box.corners[0].y = (missionMovie.y / 2 + 1936) << 4;
        box.corners[1].x = (missionMovie.x + missionMovie.width + 1728) << 4;
        box.corners[1].y = ((missionMovie.y + missionMovie.height) / 2 + 1936) << 4;
        box.corners[0].z = 0xffffff;
        box.rgba = 0x80040404;
        box.flags = 0;
        packetCursor = submitRectangle(packetCursor, &box);
        advanceMovie();
        movieRect[0] = (float)missionMovie.x;
        movieRect[1] = (float)(missionMovie.y + 16);
        movieRect[2] = (float)(missionMovie.x + missionMovie.width);
        movieRect[3] = (float)(missionMovie.y + missionMovie.height + 16);
    } else {
        packetCursor = setPacketTexture(packetCursor, output->texture);
        packetCursor = submitSprite(packetCursor, output);
        *output = current->labels[7];
        packetCursor = setPacketTexture(packetCursor, output->texture);
        packetCursor = submitSprite(packetCursor, output);
    }
    packetCursor = resetPacketBlend(packetCursor);
    packetCursor = clearPacketTexture(packetCursor);
    packetCursor = setPacketTexture(packetCursor, 7);
    for (i = 18; i < 20; ++i) {
        *output = current->labels[i];
        prepareSprite(output, 2);
        packetCursor = submitSprite(packetCursor, output);
    }
    packetCursor = packetState(packetCursor, 0);
#undef DRAW_LABEL
#undef SUBMIT_LABEL
