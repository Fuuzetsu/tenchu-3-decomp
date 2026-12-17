// Keep grab protection through the active hit and any open
// follow-up window. Never shorten a longer protection interval.
switch (actor->attack.attackPhase) {
case 0:
    if (actor->flags & AttackActive)
        ++actor->attack.attackPhase;
    break;
case 1:
    if (actor->flags & AttackActive)
        break;
    ++actor->attack.attackPhase;
case 2:
    if (accepting == 1)
        break;
    ++actor->attack.attackPhase;
case 3:
    return;
}
if (actor->grabGrace <= 1)
    actor->grabGrace = 2;
