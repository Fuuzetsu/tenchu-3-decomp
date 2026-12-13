        if (missionNumber < (endCharacter == Tesshu ? 7 : 11) &&
            progress.missions[endCharacter][missionNumber + 1].rank[0] < 0)
            progress.missions[endCharacter][missionNumber + 1].rank[0] = 0;
        if (enemyLayout < 2 &&
            progress.missions[endCharacter][missionNumber].rank[enemyLayout + 1] < 0)
            progress.missions[endCharacter][missionNumber].rank[enemyLayout + 1] = 0;

        // Each consecutive pair of clears opens one extra mission.
        j = 1;
        for (index = 0; index < 10; ++index) {
            if (!progress.missions[endCharacter][index].cleared)
                break;
            if (index == j * 2 - 1) {
                if (progress.extra[j].rank[0] < 0)
                    progress.extra[j].rank[0] = 0;
                ++j;
            }
        }

        if (missionNumber == (endCharacter == Tesshu ? 7 : 11)) {
            complete = 1;
            for (index = 0; index < 3; ++index) {
                rewardScene = index == Tesshu ? 8 : 12;
                for (j = 0; j < rewardScene; ++j) {
                    if (!progress.missions[index][j].cleared) {
                        complete = 0;
                        break;
                    }
                }
                if (!complete)
                    break;
            }
            if (complete) {
                switch (gameSave.data.difficulty) {
                case 1:
                case 2:
                    if (progress.missions[Rikimaru][12].rank[0] < 0)
                        progress.missions[Rikimaru][12].rank[0] = 0;
                }
            }
        }

        // A single layout at rank four or higher is enough on each mission.
        complete = 1;
        for (index = 0; index < 3; ++index) {
            rewardScene = index == Tesshu ? 8 : 12;
            for (j = 0; j < rewardScene; ++j) {
                for (choice = 0; choice < 3; ++choice) {
                    if (progress.missions[index][j].rank[choice] >= 4)
                        break;
                }
                if (choice == 3) {
                    complete = 0;
                    break;
                }
            }
            if (!complete)
                break;
        }
        if (complete)
            gameSave.data.flags |= 1;

        for (index = 2; index <= 19; ++index) {
            switch (index) {
            case 2:
                complete = 1;
                for (j = 0; j < 2; ++j) {
                    for (choice = 0; choice < 12; ++choice) {
                        if (!progress.missions[j][choice].cleared) {
                            complete = 0;
                            break;
                        }
                    }
                    if (!complete)
                        break;
                }
                if (complete)
                    progress.unlocks |= 1 << index;
                break;
            case 12:
                if (progress.missions[Tesshu][3].cleared)
                    progress.unlocks |= 1 << index;
                break;
            case 15:
                if (progress.missions[Rikimaru][12].cleared)
                    progress.unlocks |= 1 << index;
                break;
            case 16:
                complete = 1;
                for (j = 0; j < 12; ++j) {
                    for (choice = 0; choice < 3; ++choice) {
                        if (progress.missions[Rikimaru][j].rank[choice] == 5)
                            break;
                    }
                    if (choice == 3) {
                        complete = 0;
                        break;
                    }
                }
                if (complete)
                    progress.unlocks |= 1 << index;
                break;
            case 17:
                complete = 1;
                for (j = 0; j < 12; ++j) {
                    for (choice = 0; choice < 3; ++choice) {
                        if (progress.missions[Ayame][j].rank[choice] == 5)
                            break;
                    }
                    if (choice == 3) {
                        complete = 0;
                        break;
                    }
                }
                if (complete)
                    progress.unlocks |= 1 << index;
                break;
            case 19:
                if (progress.missions[Tesshu][2].cleared)
                    progress.unlocks |= 1 << index;
                break;
            default:
                if (endCharacter == Tesshu)
                    break;
                rewardScene = unlockMissions[endCharacter][index];
                for (j = 0; j <= rewardScene; ++j) {
                    if (!progress.missions[endCharacter][j].cleared)
                        break;
                }
                if (j > rewardScene)
                    progress.unlocks |= 1 << index;
            }
        }
