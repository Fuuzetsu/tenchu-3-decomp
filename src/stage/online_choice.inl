// The mission result slides into place before input opens. Versus
// starts directly at the choice phase. Both keep polling the peer
// while the exit notice is open.
#ifdef MISSION_RESULTS
void updateOnlineMissionVerdict(void *data)
#else
void updateOnlineResults(void *data)
#endif
{
    OnlineMatchPanel *current = (OnlineMatchPanel *)data;
    unsigned held, edge;
    LobbyNotice prompt;
#ifdef MISSION_RESULTS
    SpritePacket *label;
    int j;
#endif
    // Each console uses its own first controller on both sides.
    if (isSessionHost()) {
        edge = pressedButtons[0];
        held = menuButtons[0];
    } else {
        edge = pressedButtons[0];
        held = menuButtons[0];
    }
    if (menuInputBlocked()) {
        edge = 0;
        held = 0;
    }
    if (sessionExitRequested()) {
        setSessionExit(0);
        *current->result = 3;
        current->phase = CHOICE_PHASE + 1;
    }
#ifdef MISSION_RESULTS
    if (stageSignals & 2) {
        destroyTask(current);
        return;
    }
#endif
    switch (current->phase) {
#ifdef MISSION_RESULTS
    case 0:
        finishFade(FromBlack);
        SET_SHADE();
        SET_CURSOR(0, 0x7080, 0x7b80);
        SET_CURSOR(1, 0x8480, 0x8fa0);
        RESET_CHOICES();
        hideOverlay = 1;
        setActorSuspension(1);
        current->frames = 24;
        ++current->phase;
        changeGameMode(11);
        current->alternate = drawOnlineMissionVerdict;
        break;
    case 1:
        if (current->frames > 0)
            --current->frames;
        else
            ++current->phase;
        for (j = 0; j < 3; ++j)
            buildSprite(&current->labels[j + 2], &onlineVersusArt[j + 3]);
        break;
#endif
    case CHOICE_PHASE:
        if (!current->confirmed) {
            if (held & Up)
                current->choice = 0;
            else if (held & Down)
                current->choice = 1;
            if (edge & ButtonA) {
                if (!current->choice) {
                    LOCK_CHOICE();
                } else {
                    current->phase = 100;
                }
            }
        }
#include "online_peer.inl"
        break;
    case CHOICE_PHASE + 1:
        hideOverlay = 0;
        setActorSuspension(0);
        finishFade(ToBlack);
        destroyTask(current);
        return;
    case 100:
        prompt.code = 0x8007;
        prompt.layout = 51;
        prompt.firstPrompt = 0;
        prompt.secondPrompt = 9;
        prompt.thirdPrompt = -1;
        current->noticeResult = 0;
        openLobbyNotice(&current->noticeResult, prompt);
        ++current->phase;
        break;
    case 101:
        if (current->noticeResult == DismissNotice) {
            current->phase = CHOICE_PHASE;
            holdFade = 0;
        } else if (current->noticeResult == ConfirmNotice) {
            LOCK_CHOICE();
            current->phase = CHOICE_PHASE;
            holdFade = 0;
        }
#define NOTICE_OPEN
#include "online_peer.inl"
#undef NOTICE_OPEN
        break;
    }
    hideOverlay = 1;
#ifdef MISSION_RESULTS
    label = &current->labels[0];
    buildSprite(label, &onlineMissionArt[current->verdict + 1]);
    label->corners[0].x -= (current->frames * 32) << 4;
    label->corners[1].x -= (current->frames * 32) << 4;
    prepareSprite(label, 2);
    label = &current->labels[1];
    buildSprite(label, &onlineMissionArt[current->verdict + 2]);
    label->corners[0].x += (current->frames * 32) << 4;
    label->corners[1].x += (current->frames * 32) << 4;
    prepareSprite(label, 2);
#endif
    current->cursor[0].corners[0].y = (current->choice * 12 + 0x833) << 4;
    current->cursor[0].corners[1].y = (current->choice * 12 + 0x83f) << 4;
    current->cursor[1].corners[0].y = (current->remoteChoice * 12 + 0x833) << 4;
    current->cursor[1].corners[1].y = (current->remoteChoice * 12 + 0x83f) << 4;
    PULSE_CURSOR(0, confirmed, pulse);
    PULSE_CURSOR(1, remoteConfirmed, remotePulse);
#ifdef MISSION_RESULTS
    drawOnlineMissionVerdict(data);
#else
    drawOnlineResults(data);
#endif
}
