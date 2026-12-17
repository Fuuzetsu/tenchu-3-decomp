// Both the initial search and the quality probe keep this panel open.
if (drawLobbyDialog(0)) {
    BUILD_LABEL(lobbyDialogLayouts[21]);
    PULSE_LABEL();
    BUILD_LABEL(lobbyPrompts[10]);
    graphic->corners[1].x = graphic->corners[1].x - graphic->corners[0].x + 0x7c00;
    graphic->corners[0].x = 0x7c00;
    graphic->corners[1].y = graphic->corners[1].y - graphic->corners[0].y + 0x8050;
    graphic->corners[0].y = 0x8050;
    offset = 0;
    if (current->mode == 0) {
        BUILD_LABEL(lobbyArt[17]);
        MOVE_LABEL(158, offset * 12 + 75);
        BUILD_LABEL(lobbyArt[31 + current->rankFilter]);
        MOVE_LABEL(352, offset * 12 + 75);
        graphic->rgba = 0x80808080;
        ++offset;
    }
    BUILD_LABEL(lobbyArt[13]);
    MOVE_LABEL(158, offset * 12 + 75);
    BUILD_LABEL(lobbyArt[23 + current->access]);
    MOVE_LABEL(352, offset * 12 + 75);
    graphic->rgba = 0x80808080;
}
if (controls & ButtonB) {
    current->phase = LeaveSearch;
    break;
}
hr = publicSearch.poll();
