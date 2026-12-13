// The spinning marker and stock digits face the camera. The icons and
// quantities of items already in the loadout use screen coordinates.
    ApiMatrix billboard, viewMatrix, project, rotationMatrix;
    ApiVector4 coord;
    TexturedPoint points[4];
    int j;
    effectView(0, &viewMatrix);
    effectProjection(0, &project);
    apiInverse(&billboard, 0, &viewMatrix);
    apiRotateZ(&rotationMatrix, current->angle);

    points[0].x = -20;
    points[0].y = 0;
    points[1].x = 20;
    points[1].y = 0;
    points[2].x = -20;
    points[2].y = 20;
    points[3].x = 20;
    points[3].y = 20;
    points[0].z = points[1].z = points[2].z = points[3].z = 0;

    billboard.rows[3].x = FLOAT_COMPONENT(current->models[current->cursor].position.x);
    billboard.rows[3].y = -current->models[current->cursor].position.y + 5;
    billboard.rows[3].z = FLOAT_COMPONENT(current->models[current->cursor].position.z);
    billboard.rows[3].w = 1;
    if (quantities[itemCode].flags & StockUnlocked) {
        current->angle = wrapAngle(current->angle - 0.18f);
        points[0].color = points[1].color = points[2].color = points[3].color = 0xff808080;
    } else {
        current->angle = wrapAngle(current->angle - 0.12f);
        points[0].color = points[1].color = points[2].color = points[3].color = 0x80404040;
    }
    points[0].u = points[2].u = 223.0f / 512;
    points[1].u = points[3].u = 129.0f / 512;
    points[0].v = points[1].v = 145.0f / 512;
    points[2].v = points[3].v = 191.0f / 512;

#define LOAD_POINT() \
    coord.x = FLOAT_COMPONENT(points[j].x); \
    coord.y = FLOAT_COMPONENT(points[j].y); \
    coord.z = FLOAT_COMPONENT(points[j].z); \
    coord.w = 1

#define PROJECT_POINT(depth) \
    apiTransform4(&coord, &coord, &billboard); \
    apiTransform4(&coord, &coord, &viewMatrix); \
    apiTransform4(&coord, &coord, &project); \
    if (coord.w != 0) { \
        coord.x /= coord.w; \
        coord.y /= coord.w; \
    } \
    points[j].x = coord.x * 320 + 320; \
    points[j].y = coord.y * -240 + 240; \
    points[j].z = depth

    for (j = 0; j < 4; ++j) {
        LOAD_POINT();
        apiTransform4(&coord, &coord, &rotationMatrix);
        PROJECT_POINT(0.1108941f);
    }
    setPacketTexture(0, 1);
    drawQueue.screenSprite(points);

    icon = spriteBuffer;
    if (current->messageTime) {
        buildSprite(icon, &itemMessages[current->message - 1]);
        prepareSprite(icon, 2);
        packetCursor = setPacketTexture(packetCursor, icon->texture);
        packetCursor = submitSprite(packetCursor, icon);
        --current->messageTime;
    } else {
        if (quantities[itemCode].flags & StockUnlocked) {
            buildSprite(icon, &itemDescriptions[itemCode]);
            prepareSprite(icon, 2);
            packetCursor = setPacketTexture(packetCursor, icon->texture);
            packetCursor = submitSprite(packetCursor, icon);
        }
        current->message = 0;
    }

    // The highlighted icon samples one pixel below the row boundary.
    // Carried icons use half a pixel. Both use half a pixel at the left.
#define ITEM_ICON_UV(id, top) \
    icon->uv[0].u = ((itemIcons[id].column << 5) << 4) + 8; \
    icon->uv[1].u = icon->uv[0].u + (31 << 4); \
    icon->uv[0].v = top; \
    icon->uv[1].v = icon->uv[0].v + (31 << 4)

    icon->corners[0].z = 0xffc000;
    icon->rgba = 0x80808080;
    icon->flags = EnableBlend;
    packetCursor = setPacketTexture(packetCursor, 3);
    packetCursor = passPacket(packetCursor, (unsigned)(unsigned long)icon);
    if (itemCode >= 0 && (quantities[itemCode].flags & StockUnlocked)) {
        icon->corners[0].x = 0x6f00;
        icon->corners[1].x = 0x72c0;
        icon->corners[0].y = 0x8320;
        icon->corners[1].y = 0x8500;
        ITEM_ICON_UV(itemCode, ((itemIcons[itemCode].row << 5) + 1) << 4);
        prepareSprite(icon, 2);
        packetCursor = submitSprite(packetCursor, icon);
    }
    icon->corners[0].y = 0x84c0;
    icon->corners[1].y = 0x85c0;
    prepareSprite(icon, 2);
    for (cell = 0; cell < chosen->size; ++cell) {
        icon->corners[0].x = (2304 - cell * 36) << 4;
        icon->corners[1].x = icon->corners[0].x + (32 << 4);
        ITEM_ICON_UV(carried[cell].item, ((itemIcons[carried[cell].item].row << 5) << 4) + 8);
        packetCursor = submitSprite(packetCursor, icon);
    }
#undef ITEM_ICON_UV

    points[0].v = points[2].v = 454.0f / 512;
    points[1].v = points[3].v = 419.0f / 512;
    Vec4 digits[4];
    digits[0].x = 0;
    digits[0].y = 0;
    digits[0].z = 0;
    digits[0].w = 1;
    digits[1].x = 10;
    digits[1].y = 10;
    digits[1].z = 0;
    digits[1].w = 1;
    digits[2].x = 10;
    digits[2].y = 0;
    digits[2].z = 0;
    digits[2].w = 1;
    digits[3].x = 20;
    digits[3].y = 10;
    digits[3].z = 0;
    digits[3].w = 1;

#define DIGIT_BOUNDS(first, last) \
    points[0].x = points[1].x = digits[first].x; \
    points[2].x = points[3].x = digits[last].x; \
    points[0].y = points[2].y = digits[first].y; \
    points[1].y = points[3].y = digits[last].y

#define DRAW_STOCK_DIGIT(number) \
    points[0].u = points[1].u = ((number) * 19 + 0.5f) / 512; \
    points[2].u = points[3].u = points[0].u + 18.0f / 512; \
    for (j = 0; j < 4; ++j) { \
        LOAD_POINT(); \
        PROJECT_POINT(0.11105686f); \
    } \
    drawQueue.screenSprite(points)

    unsigned short count;
    for (cell = 0; cell < 32; ++cell) {
        points[0].color = points[1].color = points[2].color = points[3].color =
            cell == current->cursor ? 0x80808080 : 0x80505050;
        itemCode = grid[cell].id;
        if (itemCode >= 0 && (quantities[itemCode].flags & StockUnlocked)) {
            billboard.rows[3].x = FLOAT_COMPONENT(current->models[cell].position.x);
            billboard.rows[3].y = -current->models[cell].position.y + 2;
            billboard.rows[3].z = FLOAT_COMPONENT(current->models[cell].position.z);
            points[0].z = points[1].z = points[2].z = points[3].z = 0;
            count = quantities[itemCode].count;
            if (count >= 10) {
                DIGIT_BOUNDS(0, 1);
                DRAW_STOCK_DIGIT(count / 10);
            }
            DIGIT_BOUNDS(2, 3);
            points[0].z = points[1].z = points[2].z = points[3].z = 0;
            DRAW_STOCK_DIGIT(count % 10);
        }
    }
#undef DIGIT_BOUNDS
#undef DRAW_STOCK_DIGIT
#undef LOAD_POINT
#undef PROJECT_POINT

    ITEM_COUNT_V(icon);
    icon->rgba = 0x80808080;
    icon->corners[0].y = 0x85c0;
    icon->corners[1].y = 0x8630;
    icon->corners[0].z = 0xffe000;
    prepareSprite(icon, 2);
    for (cell = 0; cell < chosen->size; ++cell) {
        if (!carried[cell].item)
            continue;
        count = carried[cell].count;
        icon->corners[0].x = (2312 - cell * 36) << 4;
        icon->corners[1].x = icon->corners[0].x + (12 << 4);
        if (count >= 10) {
            ITEM_COUNT_U(icon, count / 10);
            packetCursor = submitSprite(packetCursor, icon);
        }
        icon->corners[0].x += 10 << 4;
        icon->corners[1].x = icon->corners[0].x + (12 << 4);
        ITEM_COUNT_U(icon, count % 10);
        packetCursor = submitSprite(packetCursor, icon);
    }
    if (current->remaining >= 0) {
        icon->corners[0].x = 0x8220;
        icon->corners[1].x = 0x8310;
        icon->corners[0].y = 0x7bb0;
        icon->corners[1].y = 0x7c20;
        prepareSprite(icon, 2);
        if (current->remaining >= 10) {
            ITEM_COUNT_U(icon, current->remaining / 10);
            packetCursor = submitSprite(packetCursor, icon);
        }
        icon->corners[0].x += 14 << 4;
        icon->corners[1].x += 14 << 4;
        ITEM_COUNT_U(icon, current->remaining % 10);
        packetCursor = submitSprite(packetCursor, icon);
    }
    finishPackets(packetCursor);
    if (hero == Tesshu) {
        itemCode = grid[current->cursor].id;
        if (itemCode >= 0 && (quantities[itemCode].flags & StockUnlocked))
            drawFunds(20, 380, 10, 18, itemLimits[itemCode].price);
        drawFunds(300, 82, 10, 18, current->funds);
    }
    for (cell = 0; cell < 5; ++cell) {
        icon = &current->labels[cell];
        packetCursor = setPacketTexture(packetCursor, icon->texture);
        packetCursor = submitSprite(packetCursor, icon);
    }
    packetCursor = packetState(packetCursor, 0);
