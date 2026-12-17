#include "audio.h"
#include "credits.h"
#include "environment.h"
#include "event_props.h"
#include "fade.h"
#include "linkage.h"
#include "results.h"
#include "save.h"
#include "screen.h"
#include "settings.h"
#include "sky.h"
#include "stage_callbacks.h"
#include "stage_props.h"
#include "view.h"

DATA_SECTION unsigned short imageFrame = 0;
DATA_SECTION unsigned short imageLineCount = 0;
DATA_SECTION unsigned short imageTextX = 0;
DATA_SECTION unsigned short imageTextY = 0;
DATA_SECTION float imageStep = 0;
DATA_SECTION float imageTime = 0;
DATA_SECTION float imageDelay = 0;
DATA_SECTION unsigned short imageStagger = 0;
DATA_SECTION unsigned short imageFadeOut = 0;
DATA_SECTION float imageFadeRate = 0;
DATA_SECTION unsigned *imageCommand = 0;

#define READ_FLOAT() (*(float *)commands++)
#define PROP_TYPE eventPropTypes[currentStage][stageLayout][code & 0xffff]

#define PLAY_TRACK(once) \
    if (!eventMusicAction) { \
        eventMusicAction = 2; \
        eventMusicStep = 0; \
        eventOneShot = once; \
        eventTrack = (unsigned short)(code & 0xffff); \
        queuedMusicAction = 0; \
    } else { \
        queuedMusicAction = 2; \
        queuedOneShot = once; \
        queuedTrack = (signed char)(code & 0xffff); \
    }

#define STOP_TRACK(action) \
    if (!eventMusicAction) { \
        eventMusicAction = action; \
        eventMusicStep = 0; \
        queuedMusicAction = 0; \
    } else { \
        queuedMusicAction = action; \
    }

// A track advances in words. The high byte identifies the command.
// Payload lengths for the camera, captions and image are measured in bytes.
void processEventCommands(void *task)
{
    EventProp *newProp;
    unsigned effects;
    signed char aya, riki;
    LightPreset light;
    unsigned *commands;
    unsigned index, code;
    EventManager *manager = (EventManager *)task;
    Vec4 color;
    int breakLoop;

    commands = (unsigned *)manager->commands;
    breakLoop = 0;
    if (manager->frame != manager->nextCommand)
        return;
    do {
        code = *commands++;
        switch (code & 0xff000000) {
        // Record the next command frame and return to the playback loop.
        case 0x98000000:
            manager->nextCommand = code & 0xffff;
            ++breakLoop;
            break;
        case 0:
            manager->cameraDuration = (float)commands[1];
            manager->cameraFrame = 0.0f;
            manager->cameraKeys = commands[1];
            manager->cameraRateStep = 0;
            manager->cameraTime = 0;
            manager->cameraData = (float *)(commands + 2);
            commands += (code & 0xffffff) >> 2;
            break;
        // Two alternate scenes store a relative delay. The Xbox scheduler checks
        // nextCommand only, and this case leaves that frame unchanged.
        case 0x99000000:
            manager->relativeDelay = (short)(code & 0xffffff);
            ++breakLoop;
            break;
        case 0x05000000:
            ++commands;
            commands += (code & 0xffffff) >> 2;
            manager->flags |= 2;
            break;
        case 0x06000000:
            manager->flags &= ~2;
            manager->top.text = 0;
            manager->bottom.text = 0;
            break;
        case 0x74000000:
            if (!manager->top.text)
                index = 0;
            else
                index = 1;
            if (eventCaptions && captionGroup && (code & 0xffff) < captionLines) {
                manager->captions[index].x = (short)(commands[0] >> 16);
                manager->captions[index].y = (short)(commands[0] & 0xffff);
                manager->captions[index].text = (const char *)captionGroup;
                manager->captions[index].text += captionGroup[(code & 0xffff) + 1];
                if (releaseLanguage == Japanese) {
                    // The executable compares a sign-extended byte with 65535.
                    if (*manager->captions[index].text == 0xffff)
                        manager->captions[index].text = 0;
                } else if (!*manager->captions[index].text) {
                    manager->captions[index].text = 0;
                }
            }
            ++commands;
            manager->flags |= 2;
            break;
        case 0x01000000:
            if (manager->cut != manager->lastCut)
                startFade(eventTicks(code & 0xffffff), FromBlack);
            break;
        case 0x02000000:
            if (manager->cut != manager->lastCut)
                startFade(eventTicks(code & 0xffffff), ToBlack);
            break;
        case 0x1a000000:
            if (manager->cut != manager->lastCut)
                startFade(eventTicks(code & 0xffffff), FromWhite);
            break;
        case 0x1b000000:
            if (manager->cut != manager->lastCut)
                startFade(eventTicks(code & 0xffffff), ToWhite);
            break;
        case 0x64000000:
            if (sceneFlags == 1)
                playOnChannel((code & 0xffff) + 3001, (code & 0xff0000) >> 16);
            else
                playOnChannel((code & 0xffff) + 4001, (code & 0xff0000) >> 16);
            eventChannels[(code & 0xff0000) >> 16] = 1;
            break;
        case 0x30000000:
            if (sceneFlags == 1)
                playOnChannel((code & 0xffff) + 3001, 17);
            else
                playOnChannel((code & 0xffff) + 4001, 17);
            eventChannels[17] = 1;
            break;
        case 0x31000000:
            if (sceneFlags == 1)
                loopChannelEffect((code & 0xffff) + 3001, 17, MaxVolume, MaxVolume);
            else
                loopChannelEffect((code & 0xffff) + 4001, 17, MaxVolume, MaxVolume);
            eventChannels[17] = 1;
            break;
        case 0x32000000:
            stopChannel(17);
            break;
        case 0x34000000:
            if (sceneFlags == 1)
                playOnChannel((code & 0xffff) + 3001, 17);
            else
                playOnChannel((code & 0xffff) + 4001, 17);
            eventChannels[17] = 1;
            break;
        case 0x07000000:
            light.x = READ_FLOAT();
            light.y = READ_FLOAT();
            light.z = READ_FLOAT();
            light.red = READ_FLOAT();
            light.green = READ_FLOAT();
            light.blue = READ_FLOAT();
            light.radius = READ_FLOAT();
            light.enabled = 1;
            light.flags = 0;
            loadLight(code & 0xffff, &light);
            break;
        case 0x08000000:
            enableLight(code & 0xffff, 0);
            break;
        case 0x41000000:
            missionFlags |= 2;
            break;
        case 0x43000000:
            playerActors[0]->requests |= 1;
            stageEventCount = stageEventIndex + 1;
            missionFlags = EndMissionAfterScene;
            break;
        // Persist the selected branch and character-specific stage clears.
        case 0x42000000:
            recordMissionTime(playerActors[0]->playerIndex);
            if (eventFlags & 1) {
                if (eventRoute[stageLayout] & (1 << currentStage))
                    progress.flags[stageLayout * 2] = 1;
                else
                    progress.flags[stageLayout * 2] = 0;
            }
            if (!stageLayout) {
                riki = progress.flags[1];
                if (currentStage == 26)
                    riki |= 2;
                else if (currentStage == 4)
                    riki |= 1;
                progress.flags[1] = riki;
            } else if (stageLayout == 1) {
                aya = progress.flags[3];
                if (currentStage == 26)
                    aya |= 2;
                progress.flags[3] = aya;
            }
            missionFlags = EndMissionAfterScene;
            drawEventBlackout(manager);
            break;
        case 0x09000000:
            frameBlend = code & 0xffff;
            effects = 0;
            if (code & 0x10000)
                effects |= 1;
            if (code & 0x20000)
                effects |= 2;
            if (code & 0x40000)
                effects |= 4;
            screenEffects = (screenEffects & ~7) | effects;
            break;
        case 0x52000000:
            setEnvironment(currentStage);
            break;
        case 0x36000000:
            PLAY_TRACK(0);
            break;
        case 0x38000000:
            PLAY_TRACK(1);
            break;
        case 0x37000000:
            STOP_TRACK(1);
            break;
        case 0x39000000:
            STOP_TRACK(3);
            break;
        case 0x45000000:
            newProp = (EventProp *)createTask(drawSceneProp, 9420, sizeof(EventProp), "EvtS");
            newProp->phase = 0;
            newProp->index = (code & 0xff0000) >> 16;
            newProp->file = PROP_TYPE.file;
            newProp->effect = PROP_TYPE.effect;
            newProp->manager = (EventManager *)task;
            newProp->placement.x = READ_FLOAT();
            newProp->placement.y = READ_FLOAT();
            newProp->placement.z = READ_FLOAT();
            newProp->placement.w = READ_FLOAT();
            break;
        case 0x46000000:
            manager->propState[code & 0xffff] = PropActive;
            break;
        case 0x47000000:
            manager->propState[code & 0xffff] = PropFinished;
            break;
        case 0x48000000:
            eventCamera[0] = READ_FLOAT();
            eventCamera[1] = READ_FLOAT();
            eventCamera[2] = READ_FLOAT();
            eventCameraStep = 1;
            break;
        case 0x53000000:
            primaryCamera->farMargin = 0.0f;
            primaryCamera->nearMargin = 0.0f;
            break;
        case 0x55000000:
            color.x = READ_FLOAT();
            color.y = READ_FLOAT();
            color.z = READ_FLOAT();
            color.w = 1.0f;
            setAmbientColor(code & 0xffff, &color);
            break;
        case 0x58000000:
            eventFlags |= 1;
            missionFlags |= SceneChoice;
            eventChoice = 0;
            manager->choiceA = (unsigned char)(commands[0] >> 16);
            manager->choiceB = (unsigned char)(commands[0] & 0xffff);
            choicePositions[0].x = commands[1] >> 16;
            choicePositions[0].y = commands[1] & 0xffff;
            choicePositions[1].x = commands[2] >> 16;
            choicePositions[1].y = commands[2] & 0xffff;
            commands += 3;
            startFade(15, ToHalfBlack);
            break;
        case 0x59000000:
            missionFlags |= ChangeCut;
            if (!eventMask) {
                manager->nextCut = (unsigned char)((code & 0xff00) >> 8);
                manager->lastCut = manager->endA;
            } else {
                manager->nextCut = (unsigned char)(code & 0xff);
                manager->lastCut = manager->endB;
            }
            break;
        case 0x57000000:
            missionFlags |= ChangeCut;
            manager->nextCut = (unsigned char)(code & 0xff);
            break;
        case 0x5a000000:
            manager->focalLength = READ_FLOAT();
            break;
        case 0x60000000:
            if (code & 0xffff)
                screenEffects |= 8;
            else
                screenEffects &= ~8;
            break;
        // loadEventLights reads the count directly from the command word.
        case 0x65000000:
            manager->flags |= 4;
            manager->lights = commands - 1;
            commands += (code & 0xffffff) << 3;
            break;
        // The image block includes a line directory relative to its command word.
        case 0x66000000:
            missionFlags |= ShowSceneImage;
            clearEventImageLines();
            imageFrame = 0;
            imageTime = 0.0f;
            imageCommand = commands - 1;
            imageLineCount = (unsigned short)((commands[0] & 0xffff0000) >> 16);
            eventImageIndex = (unsigned short)(commands[0] & 0xffff);
            imageTextX = (unsigned short)((commands[1] & 0xffff0000) >> 16);
            imageTextY = (unsigned short)(commands[1] & 0xffff);
            imageStep = *(float *)(commands + 2);
            for (index = 0; index < 24; ++index)
                eventImageLines[index].color = 0x80808080;
            commands += ((code & 0xffffff) - 4) >> 2;
            break;
        case 0x67000000:
            missionFlags &= ~ShowSceneImage;
            stopChannel(17);
            break;
        case 0x6c000000:
        case 0x6d000000:
            imageStagger = (unsigned short)(code & 0xffff);
            imageDelay = (float)(commands[0] & 0xffff);
            eventImageLines[0].delay = (float)((commands[0] & 0xffff0000) >> 16);
            ++commands;
            imageFadeRate = READ_FLOAT();
            if (!imageStagger)
                eventImageLines[0].color = 0x80808080;
            else
                eventImageLines[0].color = 0x00808080;
            if ((code & 0xff000000) == 0x6c000000) {
                imageFadeOut = 0;
                eventImageLines[0].alpha = 0.0f;
            } else {
                imageFadeOut = 1;
                eventImageLines[0].alpha = 128.0f;
            }
            for (index = 1; index < 24; ++index) {
                if (imageStagger == 1)
                    eventImageLines[index].delay = eventImageLines[index - 1].delay + imageDelay;
                else
                    eventImageLines[index].delay = eventImageLines[index - 1].delay;
                eventImageLines[index].color = eventImageLines[index - 1].color;
                eventImageLines[index].alpha = eventImageLines[index - 1].alpha;
            }
            break;
        case 0x72000000:
            eventFlags |= 6;
            break;
        case 0x70000000:
            eventFlags |= 2;
            break;
        case 0x71000000:
            missionFlags |= WaitForSceneData;
            manager->ready = 0;
            // The credits task uses the binding address as a nonzero mode flag.
            if (!stageLayout)
                startCredits(&manager->ready, (int)(long)stage9EventBindings);
            else
                startCredits(&manager->ready, 0);
            drawEventBlackout(manager);
            break;
        case 0x73000000:
            selectSky(code & 0xffff);
            break;
        }
    } while (!breakLoop);
    manager->commands = (unsigned char *)commands;
}
