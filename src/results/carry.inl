        if (endCharacter == Tesshu) {
            Loadout *carried = &loadouts[display->player];
            Reward *out;
            for (index = 0; index < 6; ++index) {
                display->carried[index].item = 0;
                display->carried[index].count = 0;
            }
            out = display->carried;
            for (index = 1; index < carried->size; ++index) {
                ItemSlot *slot = &carried->slots[index];
                // The two indexes in this scan are transposed in the game.
                for (j = 0; j < 3; ++j) {
                    for (choice = 0; choice < 5; ++choice) {
                        itemCode = prizes.carry[1][choice].items[j];
                        if (itemCode == slot->item) {
                            out->item = itemCode;
                            out->count = slot->count;
                            ++out;
                            goto nextSlot;
                        }
                    }
                }
                for (j = 0; j < 12; ++j) {
                    itemCode = prizes.rewards.master[j][Tesshu];
                    if (itemCode == slot->item) {
                        out->item = itemCode;
                        out->count = slot->count;
                        ++out;
                        break;
                    }
                }
            nextSlot:;
            }
        }
        storeLoadout(display->player);
