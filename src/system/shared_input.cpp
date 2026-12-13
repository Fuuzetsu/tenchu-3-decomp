#include "input.h"
#include "game_math.h"

extern "C" void *memset(void *address, int value, unsigned bytes);

// Combine all connected controllers, including ports not assigned to a player.
void updateSharedInput()
{
    ControllerPort pad;
    unsigned short stickAxis;
    int startOffset;
    unsigned i;
    memset(&pad, 0, sizeof(pad));
    int leftSumX = 0, sumLeftY = 0, rightSumX = 0, rightSumY = 0;
    sharedButtons = 0;
    sharedStickButtons = 0;
    sharedSticks.axis[0] = 4;
    sharedSticks.axis[1] = 4;
    for (i = 0; i < 4; ++i) {
        if (controllerPorts[i].handle) {
#define ACCUMULATE_AXIS(name, value)                                            \
            if (controllerPorts[i].name > 7864 || controllerPorts[i].name < -7864) \
                value = controllerPorts[i].name + value
            ACCUMULATE_AXIS(leftX, leftSumX);
            ACCUMULATE_AXIS(leftY, sumLeftY);
            ACCUMULATE_AXIS(rightX, rightSumX);
            ACCUMULATE_AXIS(rightY, rightSumY);
#undef ACCUMULATE_AXIS
            pad.normalizedLeftX += controllerPorts[i].normalizedLeftX;
            pad.normalizedLeftY += controllerPorts[i].normalizedLeftY;
            pad.normalizedRightX += controllerPorts[i].normalizedRightX;
            pad.normalizedRightY += controllerPorts[i].normalizedRightY;
            pad.buttons |= controllerPorts[i].buttons;
            pad.pressed |= controllerPorts[i].pressed;
            pad.previous |= controllerPorts[i].previous;
            for (unsigned j = 0; j < 8; ++j) {
                pad.analog[j] |= controllerPorts[i].analog[j];
                pad.analogPressed[j] |= controllerPorts[i].analogPressed[j];
                pad.analogPrevious[j] |= controllerPorts[i].analogPrevious[j];
            }
        }
    }
    // Narrow after addition. The original does not clamp the combined axes.
    pad.leftX = leftSumX;
    pad.leftY = sumLeftY;
    pad.rightX = rightSumX;
    pad.rightY = rightSumY;

#define PAD pad
#define PACKET sharedPadData
#include "pack_controller.inl"
    sharedButtons = ((sharedPadData[2] << 8) | sharedPadData[3]) ^ 0xffff;
    if (sharedPrevious != sharedButtons)
        sharedRepeatTimer = 0;
    if (!sharedRepeatTimer) {
        sharedRepeatButtons = sharedButtons;
        sharedRepeatTimer = sharedInterval;
    } else {
        sharedRepeatButtons = 0;
        --sharedRepeatTimer;
    }
    sharedPressed = ~sharedPrevious & sharedButtons;
    sharedReleased = ~sharedButtons & sharedPrevious;
    sharedPrevious = sharedButtons;

    sharedPressHistory[sharedPressIndex] = sharedPressed;
    if (++sharedPressIndex >= 6)
        sharedPressIndex = 0;
    sharedRecentButtons = sharedPressHistory[0];
    for (i = 1; i < 6; ++i)
        sharedRecentButtons |= sharedPressHistory[i];

    sharedSticks.all = 0x03030303;
    if (((sharedPadData[1] >> 4) & 15) == 7) {
        startOffset = 0;
        for (i = 4; i <= 7; ++i)
            sharedSticks.axis[i - 4] = (sharedPadData[i] + 16) >> 5;
    } else {
        for (i = 4; i <= 7; ++i)
            sharedSticks.axis[i - 4] = 4;
    }

    {
        // The movement thresholds use the larger axis, giving
        // the left stick a square dead zone.
        float x = sharedPadData[6] - 127.0f;
        float stickY = sharedPadData[7] - 127.0f;
        float magnitude = (absoluteValue(x)) > (absoluteValue(stickY))
                       ? absoluteValue(x) : absoluteValue(stickY);
        sharedStickHeading = magnitude > 40.0f ? headingXZ(x, stickY) : 6.2831855f;
        sharedStickSpeed = magnitude > 75.0f ? 2 : magnitude > 40.0f ? 1 : 0;
    }

    if (sharedSticks.axis[0] < 2 || sharedSticks.axis[0] > 6)
        sharedRightStickMoved = 1;
    else if (sharedSticks.axis[1] < 2 || sharedSticks.axis[1] > 6)
        sharedRightStickMoved = 1;
    else
        sharedRightStickMoved = 0;

    sharedStickButtons = sharedButtons & 0xfff0;
    if (sharedSticks.axis[2] < 2)
        sharedStickButtons |= Left;
    else if (sharedSticks.axis[2] > 6)
        sharedStickButtons |= Right;
    if (sharedSticks.axis[3] < 2)
        sharedStickButtons |= Up;
    else if (sharedSticks.axis[3] > 6)
        sharedStickButtons |= Down;
    sharedStickPressed = ~sharedPreviousStickButtons & sharedStickButtons;
    sharedPreviousStickButtons = sharedStickButtons;

    sharedStickHistory[sharedStickIndex] = sharedStickPressed;
    if (++sharedStickIndex >= 6)
        sharedStickIndex = 0;
    sharedRecentStickButtons = sharedStickHistory[0];
    for (i = 1; i < 6; ++i)
        sharedRecentStickButtons |= sharedStickHistory[i];

    unsigned mask = 0;
    unsigned input = sharedButtons | sharedStickButtons;
    unsigned edges = sharedPressed | sharedStickPressed;
    for (i = 0; i < 16; ++i) {
        if ((1 << i) & input) {
            if (sharedKeyTimer[i]) {
                --sharedKeyTimer[i];
            } else {
                sharedKeyTimer[i] = sharedKeyInterval;
                mask |= 1 << i;
            }
            if ((1 << i) & edges) {
                sharedKeyTimer[i] = sharedKeyInterval * 5;
                mask |= 1 << i;
            }
        }
    }
    sharedMenuButtons = mask;
}
