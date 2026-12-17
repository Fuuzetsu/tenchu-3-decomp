// The guest loads the same pair but follows the host's player placement.
// The first pair was loaded as part of the stage.
case 0:
    if (!playerActors[0])
        break;
    if (!playerActors[1])
        break;
    if (!(playerActors[1]->flags & ActorActive))
        break;
    event->timeLeft = 0;
    ROUND_INDEX = 0;
    missionFlags = 2;
    ++event->phase;
case 1:
#ifdef PLACE_PLAYERS
    positionPlayerPair(ROUND_INDEX);
#endif
    controlLocks |= 7;
    if (ROUND_INDEX == 0)
        event->messageDone = 1;
    else {
        event->messageDone = 0;
        startStage21Pair(ROUND_INDEX, (signed char *)&event->messageDone);
        changeGameMode(5);
    }
    ++event->phase;
case 2:
    if (!event->messageDone)
        break;
    spawnRoundPair(ROUND_INDEX);
    startFade(gameFlags & Timing50Hz ? 25 : 30, FromBlack);
    if (ROUND_INDEX == 0) {
        startMissionIntro(&event->messageDone);
        ++event->phase;
    } else {
        event->phase = 4;
    }
    changeGameMode(3);
    break;
case 3:
    if (!event->messageDone)
        break;
    ++event->phase;
case 4:
    event->messageDone = 0;
    startRoundIntro(&event->messageDone, ROUND_INDEX);
    ++event->phase;
#undef ROUND_INDEX
