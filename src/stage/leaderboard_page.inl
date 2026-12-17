// Nearby and global rankings share the same ten-row display. The names,
// attributes, start row and account highlight belong to the current page.
buildSprite(&current->sprites[current->count++], &friendMenuArt[BOARD_HEADING]);
buildSprite(&current->sprites[current->count++], &friendMenuArt[76]);
buildSprite(&current->sprites[current->count++], &friendMenuArt[77]);
buildSprite(&current->sprites[current->count++], &friendMenuArt[78]);
buildSprite(&current->sprites[current->count++], &friendMenuArt[79]);
buildSprite(&current->sprites[current->count++], &friendMenuArt[80]);

label = &current->sprites[current->count++];
buildSprite(label, &friendMenuArt[ListUp]);
label->corners[0].x += 308 << 4;
label->corners[1].x += 308 << 4;
label->corners[0].y += 49 << 4;
label->corners[1].y += 49 << 4;
label = &current->sprites[current->count++];
buildSprite(label, &friendMenuArt[ListDown]);
label->corners[0].x += 308 << 4;
label->corners[1].x += 308 << 4;
label->corners[0].y += 189 << 4;
label->corners[1].y += 189 << 4;
buildSprite(&current->sprites[current->count++], &lobbyPrompts[BOARD_PROMPT]);
buildSprite(&current->sprites[current->count++], &lobbyPrompts[27]);

baseline = 59;
for (person = current->BOARD_START, screenRow = 0; screenRow < 10; ++person, ++screenRow) {
    if (current->BOARD_INDEX == person)
        color = 0x80008080;
    else
        color = 0x80808080;

    field = current->BOARD_FIELDS[person * 9 + 8].value;
    current->count += buildSmallLobbyNumber(&current->sprites[current->count], field, 103,
                                             baseline, color);
    drawTextAtDepth(112, baseline, 0xffffff, current->BOARD_PLAYERS[person].name, 4, color);
    field = current->BOARD_FIELDS[person * 9 + 7].value;
    current->count += buildSmallLobbyNumber(&current->sprites[current->count], field, 307,
                                             baseline, color);

    label = &current->sprites[current->count++];
    buildSprite(label, &lobbyArt[34 + current->BOARD_FIELDS[person * 9 + 2].value]);
    label->corners[0].x += 316 << 4;
    label->corners[1].x += 316 << 4;
    label->corners[0].y += (baseline - 1) << 4;
    label->corners[1].y += (baseline - 1) << 4;

    field = (int)((float)current->BOARD_FIELDS[person * 9].value /
                  (current->BOARD_FIELDS[person * 9].value +
                   current->BOARD_FIELDS[person * 9 + 1].value) * 100.0f);
    current->count += buildSmallLobbyNumber(&current->sprites[current->count], field, 462,
                                             baseline, color);
    drawTextAtDepth(464, baseline, 0xffffff, "%", 4, color);
    field = current->BOARD_FIELDS[person * 9].value;
    current->count += buildSmallLobbyNumber(&current->sprites[current->count], field, 539,
                                             baseline, color);
    drawTextAtDepth(540, baseline, 0xffffff, "/", 4, color);
    field = current->BOARD_FIELDS[person * 9].value + current->BOARD_FIELDS[person * 9 + 1].value;
    current->count += buildSmallLobbyNumber(&current->sprites[current->count], field, 591,
                                             baseline, color);
    baseline += 13;
}

if (buttons & Up) {
    --current->BOARD_START;
    if (current->BOARD_START < 0)
        current->BOARD_START = 0;
} else if (buttons & Down) {
    ++current->BOARD_START;
    if (current->BOARD_START + 10 >= current->BOARD_COUNT)
        current->BOARD_START = current->BOARD_COUNT - 10;
}
if (keys & ButtonB)
    current->phase = 100;
if (keys & ButtonA)
    current->phase = OTHER_BOARD;

#undef BOARD_PLAYERS
#undef BOARD_FIELDS
#undef BOARD_START
#undef BOARD_COUNT
#undef BOARD_INDEX
#undef BOARD_HEADING
#undef BOARD_PROMPT
#undef OTHER_BOARD
