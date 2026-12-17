// Both result screens wait for the window's open and close animations
// before accepting another button. Only confirmation sets result 3.
    case 10:
        if (matchPromptReady)
            ++banner->phase;
        break;
    case 11:
        if (keys & confirmButton) {
            playChannelEffect(39, 2, 0x3fff, 0x3fff);
            matchPromptReady = 0;
            closeMessageWindow(matchPrompt);
            *banner->result = 3;
            gameFlags |= 0x1000000;
            ++banner->phase;
        } else if (keys & cancelButton) {
            matchPromptReady = 0;
            closeMessageWindow(matchPrompt);
            ++banner->phase;
        }
        break;
    case 12:
        if (matchPromptReady)
            banner->phase = RETURN_TO_CHOICES;
        break;

#undef RETURN_TO_CHOICES
