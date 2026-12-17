// An early exit replaces the action callback. Skip the remaining
// events for this frame and start the flash on the next update.
if (actor->pressedButtons & ButtonB) {
    skipStealthAttack(actor);
    break;
}
if (actor->partner) {
    s.partner = actor->stealth.other;
    if (absoluteValue(actor->lighting.position.y - s.partner->lighting.position.y) > 90.0f) {
        skipStealthAttack(actor);
        break;
    }
}
