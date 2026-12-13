// The two releases give the save menu different positions in the list.
// The Japanese menu also offers a separate regional effects switch.
void OPTION_MENU(void *data)
{
    enum {
#if JAPANESE_MENU
        FirstArrow = 18, LastItem = 8, ExtraSprites = 5, HelpLines = 2, TogglePhase = 5,
        AudioItem = 4, PadItem = 5, ChartItem = 6, SkillsItem = 7, SaveItem = 8,
        ToggleItem = 3, DifficultyY = 112, ToggleY = 160
#else
        FirstArrow = 17, LastItem = 7, ExtraSprites = 4, HelpLines = 3, TogglePhase = 4,
        AudioItem = 2, PadItem = 3, ChartItem = 6, SkillsItem = 7, SaveItem = 5,
        ToggleItem = 4, DifficultyY = 110, ToggleY = 182
#endif
    };
    OptionsTask *menu = (OptionsTask *)data;
    unsigned base;
    int k;
    SpritePacket *out;
    switch (menu->phase) {
    case 0:
        menu->difficulty = gameSave.data.difficulty;
#if JAPANESE_MENU
        menu->regionalEffects = gameSave.data.settings[3];
#endif
        menu->stealthKills = gameSave.data.settings[0];
        menu->alpha = 0;
        for (k = FirstArrow; k <= FirstArrow + 1; ++k) {
            out = &menu->art.sprites[k];
            buildSprite(out, &OPTION_ART[k + (25 - FirstArrow)]);
            out->rgba = 0x808080;
        }
        ++menu->phase;
        // Fall through.
    case 1:
        menu->alpha += 32;
        if (menu->alpha == 128)
            ++menu->phase;
        break;
    case 2:
        if (sharedMenuButtons & Up) {
            if (--menu->cursor < 0)
                menu->cursor = LastItem;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        if (sharedMenuButtons & Down) {
            if (++menu->cursor > LastItem)
                menu->cursor = 0;
            playChannelEffect(38, 1, 0x3fff, 0x3fff);
        }
        for (k = 2; k <= LastItem + 2; ++k) {
            out = &menu->art.sprites[k];
            out->rgba = (out->rgba & 0xffffff) | (k == menu->cursor + 2 ? 0x80000000 : 0x40000000);
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            menu->phase = 100;
            break;
        }
        if (sharedPressed & confirmButton) {
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            switch ((int)menu->cursor) {
            case 0:
                menu->page = 5;
                menu->phase = 10;
                break;
            case 1:
                for (k = FirstArrow; k <= FirstArrow + 1; ++k) {
                    out = &menu->art.sprites[k];
                    out->corners[0].y = ((DifficultyY / 2 + 1936) << 4);
                    out->corners[1].y = out->corners[0].y + out->height;
                    out->rgba = 0x80808080;
                }
                ++menu->phase;
                break;
#if JAPANESE_MENU
            case 2:
                for (k = FirstArrow; k <= FirstArrow + 1; ++k) {
                    out = &menu->art.sprites[k];
                    out->corners[0].y = (136 / 2 + 1936) << 4;
                    out->corners[1].y = out->corners[0].y + out->height;
                    out->rgba = 0x80808080;
                }
                menu->phase = 4;
                break;
#endif
#if !JAPANESE_MENU
            case AudioItem:
                menu->page = 6;
                menu->phase = 10;
                break;
            case PadItem:
                selectPrimaryController();
                controlArt[4].u = 150 + (playerPort[0] << 4);
                menu->page = 7;
                menu->phase = 10;
                break;
#endif
            case ToggleItem:
                for (k = FirstArrow; k <= FirstArrow + 1; ++k) {
                    out = &menu->art.sprites[k];
                    out->corners[0].y = (ToggleY / 2 + 1936) << 4;
                    out->corners[1].y = out->corners[0].y + out->height;
                    out->rgba = 0x80808080;
                }
                menu->phase = TogglePhase;
                break;
#if JAPANESE_MENU
            case AudioItem:
                menu->page = 6;
                menu->phase = 10;
                break;
            case PadItem:
                selectPrimaryController();
                controlArt[4].u = 150 + (playerPort[0] << 4);
                menu->page = 7;
                menu->phase = 10;
                break;
#else
            case SaveItem:
                selectPrimaryController();
                menu->page = 8;
                menu->phase = 10;
                break;
#endif
            case ChartItem:
                menu->phase = 20;
                menu->next = showBrightnessChart;
                break;
            case SkillsItem:
                menu->page = 9;
                menu->phase = 10;
                break;
#if JAPANESE_MENU
            case SaveItem:
                selectPrimaryController();
                menu->page = 8;
                menu->phase = 10;
                break;
#endif
            }
        }
        menu->column = menu->cursor;
        break;
    case 3:
        if ((sharedPressed | sharedStickPressed) & Left) {
            if (--menu->difficulty < 0)
                menu->difficulty = 2;
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
        }
        if ((sharedPressed | sharedStickPressed) & Right) {
            if (++menu->difficulty > 2)
                menu->difficulty = 0;
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            for (k = FirstArrow; k <= FirstArrow + 1; ++k)
                menu->art.sprites[k].rgba = 0x808080;
            menu->difficulty = gameSave.data.difficulty;
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            --menu->phase;
            break;
        }
        if (sharedPressed & confirmButton) {
            for (k = FirstArrow; k <= FirstArrow + 1; ++k)
                menu->art.sprites[k].rgba = 0x808080;
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            --menu->phase;
            gameSave.data.difficulty = menu->difficulty;
        }
        break;
#if JAPANESE_MENU
    case 4:
        if ((sharedPressed | sharedStickPressed) & (Left | Right)) {
            menu->regionalEffects ^= 1;
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            for (k = FirstArrow; k <= FirstArrow + 1; ++k)
                menu->art.sprites[k].rgba = 0x808080;
            menu->regionalEffects = gameSave.data.settings[3];
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            menu->phase = 2;
            break;
        }
        if (sharedPressed & confirmButton) {
            for (k = FirstArrow; k <= FirstArrow + 1; ++k)
                menu->art.sprites[k].rgba = 0x808080;
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            gameSave.data.settings[3] = menu->regionalEffects;
            applyRegionalEffects();
            menu->phase = 2;
        }
        break;
#endif
    case TogglePhase:
        if ((sharedPressed | sharedStickPressed) & (Left | Right)) {
            menu->stealthKills ^= 1;
            playChannelEffect(22, 1, 0x3fff, 0x3fff);
        }
        if ((sharedPressed & cancelButton) || (sharedPressed & (Back | ButtonB))) {
            for (k = FirstArrow; k <= FirstArrow + 1; ++k)
                menu->art.sprites[k].rgba = 0x808080;
            menu->stealthKills = gameSave.data.settings[0];
            playChannelEffect(52, 1, 0x3fff, 0x3fff);
            menu->phase = 2;
            break;
        }
        if (sharedPressed & confirmButton) {
            for (k = FirstArrow; k <= FirstArrow + 1; ++k)
                menu->art.sprites[k].rgba = 0x808080;
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            gameSave.data.settings[0] = menu->stealthKills;
            menu->phase = 2;
        }
        break;
    case 10:
        out = &menu->art.sprites[menu->cursor + 2];
        out->rgba = (out->rgba & 0xffffff) | 0x40000000;
        menu->row = 0;
        menu->scroll = 0;
        menu->phase = 0;
        menu->update = leaveOptionPage;
        break;
    case 20:
        startFade(20, ToBlack);
        ++menu->phase;
        // Fall through.
    case 21:
        if (fadeComplete()) {
            menu->phase = 0;
            menu->update = menu->next;
        }
        break;
    case 100:
        if (!fadeMusic(1100))
            break;
        startFade(30, ToBlack);
        ++menu->phase;
        // Fall through.
    case 101:
        if (fadeComplete()) {
            textureCache.releaseGroup("option_E.con");
            *menu->result = 1;
            destroyTask(menu);
            return;
        }
        break;
    }
    out = &menu->art.sprites[0];
    out->corners[0].y = (((menu->cursor * 24 + 52) >> 1) + 1936) << 4;
    out->corners[1].y = out->corners[0].y + out->height;
    out = &menu->art.sprites[15];
    base = ((unsigned)menu->alpha << 24) | 0x808080;
    buildSprite(out, &OPTION_ART[15 + menu->difficulty * 2 + (menu->cursor == 1)]);
    out->rgba = base;
    out = &menu->art.sprites[16];
#if JAPANESE_MENU
    buildSprite(out, &OPTION_ART[21 + menu->regionalEffects * 2 + (menu->cursor == 2)]);
    out->rgba = base;
    out = &menu->art.sprites[17];
#endif
    buildSprite(out, &OPTION_ART[21 + menu->stealthKills * 2 + (menu->cursor == ToggleItem)]);
#if JAPANESE_MENU
    out->corners[0].y = (150 / 2 + 1936) << 4;
    out->corners[1].y = out->corners[0].y + out->height;
#endif
    out->rgba = base;
    out = spriteBuffer;
    packetCursor = resetPacketBlend(packetCursor);
    for (k = 0; k < menu->count + ExtraSprites; ++k) {
        *out = menu->art.sprites[k];
        prepareSprite(out, 2);
        packetCursor = setPacketTexture(packetCursor, out->texture);
        packetCursor = submitSprite(packetCursor, out);
    }
    for (k = 0; k < HelpLines; ++k) {
        out = &menu->art.help[k];
        buildSprite(out, &OPTION_ART[27 + menu->cursor * HelpLines + k]);
        prepareSprite(out, 2);
        packetCursor = setPacketTexture(packetCursor, out->texture);
        packetCursor = submitSprite(packetCursor, out);
    }
    packetCursor = packetState(packetCursor, 0);
}
