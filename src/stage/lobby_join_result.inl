// Remember an early acknowledgement, but display the message for at least 60 frames.
if (controls & ButtonA)
    current->ready = 1;
++current->timer;
if (current->timer >= 300 || (current->timer >= 60 && current->ready)) {
    current->timer = 0;
    if (current->action == QuickMatch) {
        joiningInvite = 0;
        current->phase = ChooseMatchAction;
    } else {
        current->phase = ChooseHost;
    }
}
