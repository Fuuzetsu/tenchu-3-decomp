// Both horizontal buttons toggle the pending mute setting.
if (current->phase == 10) {
    if (buttons & Up) {
        --current->cursor;
        if (current->cursor < 0)
            current->cursor = 0;
    } else if (buttons & Down) {
        ++current->cursor;
        if (current->cursor >= current->actionCount)
            current->cursor = current->actionCount - 1;
    }
} else if (current->phase == 11) {
    if (buttons & Left)
        ++current->muteChoice;
    else if (buttons & Right)
        ++current->muteChoice;
    current->muteChoice %= 2;
}

if (controls & ButtonB) {
    if (current->phase == 10) {
        *current->result = 10;
        current->phase = 1000;
    } else if (current->phase == 11) {
        if (current->muted)
            current->muteChoice = 1;
        else
            current->muteChoice = 0;
        --current->phase;
    }
}
