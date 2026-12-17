// The cancel action remains available until the reply arrives.
if (drawLobbyDialog(0)) {
    BUILD_LABEL(lobbyDialogLayouts[22]);
    PULSE_LABEL();
    ADD_PROMPT(10);
}
if (controls & ButtonB) {
    cancelJoin();
    if (joiningFriend)
        joiningFriend = 0;
    XNetUnregisterKey(&joinedSession);
    closeSessionSockets();
    openSessionSockets();
    current->ready = 0;
    current->cursor = 0;
    current->timer = 0;
    current->phase = JoinCancelledPanel;
    break;
}
