void CONFIRM_TASK(void *data)
{
    LobbyPanelTask *current = (LobbyPanelTask *)data;
    unsigned buttons, controls;
    SpritePacket *label;
#ifdef REQUIRE_MENU_INPUT
    if (!menuRepeatBlocked)
        current->phase = 1000;
#endif
    buttons = localMenuButtons;
    controls = localPressedButtons;
    int match;
    for (match = 0; match < friendCount; ++match) {
        if (friends[match].user.id == current->user.id &&
            (friends[match].user.flags & 3) == (current->user.flags & 3))
            break;
    }
    if (match >= friendCount)
        current->phase = 1000;
    else
        current->player = match;

    switch (current->phase) {
    case 0:
        openLobbyDialog(5, 4);
        current->phase = 10;
        break;
    case 10:
        if (drawLobbyDialog(4)) {
            drawColoredText(160, 80, friends[current->player].name, 7, 0x80326480);
            buildSprite(&current->sprites[current->count++], &friendMenuArt[QUESTION]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[23]);
            buildSprite(&current->sprites[current->count++], &lobbyPrompts[24]);
        }
        if (controls & ButtonB) {
            *current->result = 1;
            current->phase = 1000;
            break;
        }
        if (controls & ButtonA) {
            *current->result = 2;
            current->phase = 1000;
            break;
        }
        break;
    case 1000:
        if (!*current->result)
            *current->result = 10;
        destroyTask(current);
        return;
    }

#include "submit_lobby_sprites.inl"
}

#undef CONFIRM_TASK
#undef QUESTION
