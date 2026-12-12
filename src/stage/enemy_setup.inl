// The six low bits stay in place. Move the next 16 into the upper
// half of the actor flags and bring the following three down to bit 6.
actor->enemyFlags = 0;
actor->enemyFlags = (PLACEMENT.flags & 1)
                  | ((PLACEMENT.flags >> 1) & 1) << 1
                  | ((PLACEMENT.flags >> 2) & 3) << 2
                  | ((PLACEMENT.flags >> 4) & 3) << 4
                  | ((PLACEMENT.flags >> 22) & 7) << 6
                  | ((PLACEMENT.flags >> 6) & 0xffff) << 16;
actor->enemyScripts = PLACEMENT.scripts;
if (actor->enemyScripts && actor->enemyScripts[0] && !actor->enemyMode)
    actor->combatFlags |= HasPatrol;
actor->funds = 0;
memset(&actor->bag, 0, sizeof(Loadout));
for (slot = 0; slot < 4; ++slot) {
    item = PLACEMENT.items[slot];
    if (item == ItemCodeBase + 56 || item == ItemCodeBase + 57) {
        giveActorFunds(actor, item);
    } else if ((item >= ItemCodeBase && item < ItemCodeBase + 34) || item == ItemCodeBase + 51
#ifdef INITIAL_PLACEMENT
               || item == ItemCodeBase + 48
#endif
    ) {
        addItem(item, &actor->bag, 1);
    }
}
actor->enemyGroup = PLACEMENT.group;
