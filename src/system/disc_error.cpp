#include "application.h"
#include "dialog.h"
#include "draw_queue.h"
#include "file_queue.h"
#include "linkage.h"

extern "C" void *memset(void *address, int value, unsigned bytes);
extern "C" int __stdcall Present(void *, void *, void *, void *);

DATA_SECTION PlatformApplication *activeApplication = 0;

void showDiscError(int error)
{
    activeApplication->warningLoop(error);
}

// The disc warning takes over presentation and never returns to the task list.
void PlatformApplication::warningLoop(int error)
{
    setWarning(error);
    while (1) {
        pollControllerPorts(ports);
        memset(&combined, 0, sizeof(combined));
        int leftSumX = 0, sumLeftY = 0, rightSumX = 0, rightSumY = 0;
        for (unsigned i = 0; i < 4; ++i) {
            if (ports[i].handle) {
#define ACCUMULATE_AXIS(name, value)                               \
    if (ports[i].name > 7864 || ports[i].name < -7864)             \
        value = ports[i].name + value
                ACCUMULATE_AXIS(leftX, leftSumX);
                ACCUMULATE_AXIS(leftY, sumLeftY);
                ACCUMULATE_AXIS(rightX, rightSumX);
                ACCUMULATE_AXIS(rightY, rightSumY);
#undef ACCUMULATE_AXIS
                combined.normalizedLeftX += ports[i].normalizedLeftX;
                combined.normalizedLeftY += ports[i].normalizedLeftY;
                combined.normalizedRightX += ports[i].normalizedRightX;
                combined.normalizedRightY += ports[i].normalizedRightY;
                combined.buttons |= ports[i].buttons;
                combined.pressed |= ports[i].pressed;
                combined.previous |= ports[i].previous;
                for (unsigned j = 0; j < 8; ++j) {
                    combined.analog[j] |= ports[i].analog[j];
                    combined.analogPressed[j] |= ports[i].analogPressed[j];
                    combined.analogPrevious[j] |= ports[i].analogPrevious[j];
                }
            }
        }
        combined.leftX = leftSumX;
        combined.leftY = sumLeftY;
        combined.rightX = rightSumX;
        combined.rightY = rightSumY;
        drawWarning();
        drawQueue.flush();
        Present(0, 0, 0, 0);
    }
}
