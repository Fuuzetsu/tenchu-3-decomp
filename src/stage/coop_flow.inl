// Both players have to be present before any part of the mission runs.
#define COOP_PLAYERS(first, second)      \
    if (!playerActors[0])               \
        return;                         \
    if (!playerActors[1])               \
        return;                         \
    first = playerActors[0];            \
    second = playerActors[1]

#define COOP_INTRO()                                                      \
    case 0:                                                               \
        if (playerActors[1] && (playerActors[1]->flags & ActorActive)) {    \
            event->messageDone = 0;                                       \
            startMissionIntro(&event->messageDone);                       \
            controlLocks |= 7;                                            \
            ++event->phase;                                               \
        }                                                                 \
        break

// Online play defers the verdict until the peer acknowledges signal 4.
#define SIGNAL_RESULT(signal, phaseNumber)        \
    if (onlineSessionActive()) {                  \
        sendObjectiveSignal(signal);              \
        event->phase = phaseNumber;               \
        break;                                    \
    }

#define COOP_CHOICES()                                      \
    switch (event->messageDone) {                            \
    case 1:                                                  \
        requestActorAction(playerActors[0], 10);             \
        ++event->phase;                                      \
        break;                                               \
    case 2:                                                  \
        requestActorAction(playerActors[0], 18);             \
        ++event->phase;                                      \
        break;                                               \
    case 3:                                                  \
        requestActorAction(playerActors[0], 34);             \
        ++event->phase;                                      \
    }

#define PEER_VERDICT(verdict, next)                         \
    if (sessionSignals() & 4) {                             \
        startMissionVerdict(&event->messageDone, verdict);  \
        event->phase = next;                                \
        clearSessionSignal(4);                              \
    }

#define COOP_RESULTS(next)                   \
    case next:                               \
        COOP_CHOICES();                      \
        break;                               \
    case 1000:                               \
        PEER_VERDICT(-1, next);              \
        break;                               \
    case 2000:                               \
        PEER_VERDICT(1, next)
