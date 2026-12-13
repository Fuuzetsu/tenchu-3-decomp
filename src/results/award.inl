        prizeRow = rankPrizes[display->rank - 1];
        drawCount = *prizeRow++;
        if (drawCount) {
            for (index = 0; index < 3; ++index) {
                for (j = 0; j < 5; ++j) {
                    itemCode = prizes.rewards.pools[endCharacter][index].items[j];
                    if (itemCode && (stockpile->stock[itemCode].flags & StockUnlocked))
                        addReward(display->player, display->supplies, itemCode, drawCount);
                }
            }
        }
        for (index = 0; index < 3; ++index) {
            drawCount = *prizeRow++;
            if (!drawCount)
                continue;
            for (j = 0; j < drawCount; ++j) {
                itemCode = prizes.rewards.pools[endCharacter][index].items[
                    randomBelow(prizes.rewards.pools[endCharacter][index].size)];
                addReward(display->player, (stockpile->stock[itemCode].flags & StockUnlocked)
                          ? display->supplies : display->extras, itemCode, 1);
            }
        }

        drawCount = *prizeRow++;
        if (drawCount) {
            for (index = 0; index < 2; ++index)
                addReward(display->player, display->bonuses, prizes.rewards.special[index], drawCount);
        }
        drawCount = *prizeRow++;
        for (index = 0; index < drawCount; ++index) {
            itemCode = prizes.rewards.special[randomBelow(10) < 6 ? 0 : 1];
            addReward(display->player, display->bonuses, itemCode, 1);
        }

        drawCount = *prizeRow++;
        if (drawCount) {
            for (index = 0; index < 12; ++index) {
                itemCode = prizes.rewards.master[index][endCharacter];
                if (itemCode && (stockpile->stock[itemCode].flags & StockUnlocked))
                    addReward(display->player, display->bonuses, itemCode, drawCount);
            }
        }
        drawCount = *prizeRow;
        if (drawCount) {
            j = 0;
            for (index = 0; index < 12; ++index) {
                itemCode = prizes.rewards.master[index][endCharacter];
                if (itemCode && (stockpile->stock[itemCode].flags & StockUnlocked))
                    rewardCandidates[j++] = itemCode;
            }
            if (j) {
                for (index = 0; index < drawCount; ++index) {
                    itemCode = rewardCandidates[randomBelow(j)];
                    addReward(display->player, display->bonuses, itemCode, 1);
                }
            }
        }
        if (display->rank == 5) {
            itemCode = prizes.rewards.master[missionNumber][endCharacter];
            if (itemCode) {
                if (stockpile->stock[itemCode].flags & StockUnlocked)
                    addReward(display->player, display->bonuses, itemCode, 1);
                else
                    display->masterItem = itemCode;
            }
        }

        for (index = 0; index < 13; ++index) {
            if (display->supplies[index].count)
                addStock(display->player, display->supplies[index].item + ItemCodeBase,
                         display->supplies[index].count);
            if (display->extras[index].count)
                addStock(display->player, display->extras[index].item + ItemCodeBase,
                         display->extras[index].count);
            if (display->bonuses[index].count)
                addStock(display->player, display->bonuses[index].item + ItemCodeBase,
                         display->bonuses[index].count);
        }
        if (display->masterItem)
            addStock(display->player, display->masterItem + ItemCodeBase, 1);
        saveInventory(display->player);
