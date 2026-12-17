        if (!current->remoteConfirmed)
            current->remoteChoice = remoteMenuChoice();
        if (sessionSignals() & PlayAgainSignal) {
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            current->remoteChoice = 0;
            current->remoteConfirmed = 1;
            clearSessionSignal(PlayAgainSignal);
        } else if (sessionSignals() & QuitSignal) {
            playChannelEffect(39, 1, 0x3fff, 0x3fff);
            current->remoteChoice = 1;
            current->remoteConfirmed = 1;
            clearSessionSignal(QuitSignal);
        }
        if (current->confirmed && current->remoteConfirmed)
            queueSessionSignal(FinishSignal);
        sendMenuCursor(current->choice);
        if ((sessionSignals() & FinishSignal) || (current->confirmed && current->choice == 1)) {
#if !defined(MISSION_RESULTS) && !defined(NOTICE_OPEN)
            queueSessionSignal(FinishSignal);
#endif
            clearSessionSignal(FinishSignal);
            if (!current->choice && !current->remoteChoice) {
                gameFlags |= 0x1000000;
                *current->result = 2;
            } else {
                *current->result = 3;
            }
#ifdef NOTICE_OPEN
            current->noticeResult = 1;
#endif
            holdFade = 0;
            menuRepeatBlocked = 0;
#ifdef NOTICE_OPEN
            current->phase = CHOICE_PHASE + 1;
#else
            ++current->phase;
#endif
        }
