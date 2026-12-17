#include "actor_terrain.h"
#include "attachment.h"
#include "audio.h"
#include "cut_commands.h"
#include "enemy.h"
#include "event_props.h"
#include "model_channel.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage_props.h"

#define READ_FLOAT() (*(float *)commands++)
#define PROP_TYPE eventPropTypes[currentStage][stageLayout][code & 0xffff]

#define PLAY_VOICE() \
    if (sceneFlags == 1) \
        playOnChannel((code & 0xffff) + 3001, (unsigned char)actor->enemyGroup); \
    else \
        playOnChannel((code & 0xffff) + 4001, (unsigned char)actor->enemyGroup); \
    eventChannels[actor->enemyGroup] = 1

#define READ_PLACEMENT() \
    actor->lighting.position.x = READ_FLOAT(); \
    actor->lighting.position.y = READ_FLOAT(); \
    actor->lighting.position.z = READ_FLOAT(); \
    actor->lighting.rotation.y = wrapAngle(*(float *)commands); \
    ++commands

#define EQUIP(type, model) \
    actor->bag.equipped = ItemCodeBase + type; \
    discardItem(ItemCodeBase + type, &actor->bag); \
    actor->attachment = replaceAttachment(model, 5, actor->attachment)

void processActorTrack(Actor *actor)
{
    EventPropLight *source;
    EventProp *sceneProp, *item;
    Vec4 offset;
    unsigned *commands, code;
    unsigned short lightIds[5];
    int breakLoop;

    commands = (unsigned *)actor->eventScript;
    breakLoop = 0;
    if (previousEventFrame != actor->nextCommand)
        return;
    do {
        code = *commands++;
        switch (code & 0xff000000) {
        case 0x98000000:
            actor->nextCommand = code & 0xffff;
            ++breakLoop;
            break;
        // Two alternate scenes store a relative delay. The Xbox scheduler checks
        // nextCommand only, and this case leaves that frame unchanged.
        case 0x99000000:
            actor->relativeDelay = (short)(code & 0xffffff);
            ++breakLoop;
            break;
        case 0x30000000:
            PLAY_VOICE();
            break;
        case 0x34000000:
            PLAY_VOICE();
            break;
        case 0x10000000:
        case 0x11000000:
            if ((code & 0xff000000) == 0x10000000)
                actor->lighting.motionFlags = 0;
            else
                actor->lighting.motionFlags = 1;
            actor->lighting.position.x = READ_FLOAT();
            actor->lighting.position.y = READ_FLOAT();
            actor->lighting.position.z = READ_FLOAT();
            actor->lighting.rotation.x = 0.0f;
            actor->lighting.rotation.y = 0.0f;
            actor->lighting.rotation.z = 0.0f;
            actor->lighting.position.x += eventOrigin[0] + previousEventCamera[0];
            actor->lighting.position.y += eventOrigin[1] + previousEventCamera[1];
            actor->lighting.position.z += eventOrigin[2] + previousEventCamera[2];
            initMotionAtOffset(&actor->lighting, (unsigned char *)commands, 0);
            actor->eventFlags |= EventModelReady;
            actor->eventFlags |= ShowEventActor;
            commands += (code & 0xffffff) >> 2;
            break;
        case 0x12000000:
            actor->eventFlags &= ~ShowEventActor;
            break;
        case 0x21000000:
            playModelChannel(&actor->lighting, Eyes, code & 0xffffff, 0);
            break;
        case 0x22000000:
            playModelChannel(&actor->lighting, Mouth, code & 0xffffff, 0);
            break;
        case 0x23000000:
            blendModelChannel(&actor->lighting, RightHand, code & 0xffffff, 10);
            break;
        case 0x24000000:
            blendModelChannel(&actor->lighting, LeftHand, code & 0xffffff, 10);
            break;
        case 0x19000000:
            if (actor->firstProp)
                actor->firstProp->state = PropActive;
            if (actor->secondProp)
                actor->secondProp->state = PropActive;
            break;
        case 0x17000000:
            item = (EventProp *)createTask(PROP_TYPE.callback, 9400, sizeof(EventProp), "EvtO");
            if (item) {
                item->phase = 0;
                item->state = PropHidden;
                item->joint = (code & 0xff0000) >> 16;
                item->file = PROP_TYPE.file;
                item->effect = PROP_TYPE.effect;
                item->actor = actor;
                if (!actor->firstProp)
                    actor->firstProp = item;
                else
                    actor->secondProp = item;
            }
            break;
        case 0x18000000:
            if (actor->firstProp)
                actor->firstProp->state = PropFinished;
            if (actor->secondProp)
                actor->secondProp->state = PropFinished;
            actor->firstProp = 0;
            actor->secondProp = 0;
            break;
        case 0x40000000:
            playModelChannel(&actor->lighting, Mouth, 2, 0);
            blendModelChannel(&actor->lighting, RightHand, 0, 1);
            blendModelChannel(&actor->lighting, LeftHand, 0, 1);
            setModelLights(&actor->lighting, 0, 0, 1, 0, 0);
            if (actor->enemyGroup == 1) {
                setAttachmentVisibility(&actor->lighting, 1, 0);
                actor->lighting.renderFlags &= ~0x80000000;
            }
            switch (code & 0xffffff) {
            case 3:
                // Restore the saved pose but resolve its height against the stage.
                actor->eventFlags |= ResumeActor;
                copyVector(&actor->lighting.position, &actor->beforeEventPosition);
                copyVector(&actor->lighting.rotation, &actor->beforeEventRotation);
                actor->lighting.position.y = eventFloorHeight(actor, &actor->beforeEventPosition);
                commands += 4;
                break;
            case 2:
                actor->eventFlags |= ResumeStanding;
            case 0:
                actor->eventFlags |= ResumeActor;
                READ_PLACEMENT();
                actor->lighting.position.x += eventOrigin[0];
                actor->lighting.position.y += eventOrigin[1];
                actor->lighting.position.z += eventOrigin[2];
                actor->lighting.viewDetail[0] = 1;
                break;
            default:
                actor->eventFlags &= ~ResumeActor;
                READ_PLACEMENT();
            }
            if (missionFlags & EndMissionAfterScene) {
                if (!(code & 0xffffff)) {
                    actor->update = actor->normalUpdate;
                    actor->alternate = actor->normalAlternate;
                } else {
                    actor->update = waitForMission;
                    actor->alternate = waitForMission;
                }
            } else {
                actor->update = resumeEventActor;
                actor->alternate = resumeEventActor;
            }
            break;
        case 0x13000000:
            actor->eventFlags |= FreezeEventMotion;
            advanceModelAnimation(&actor->lighting);
            break;
        case 0x14000000:
            actor->eventFlags &= ~FreezeEventMotion;
            break;
        case 0x45000000:
            sceneProp = (EventProp *)createTask(drawActorProp, 9390, sizeof(EventProp), "EvtO");
            sceneProp->phase = 0;
            sceneProp->index = (code & 0xff0000) >> 16;
            sceneProp->file = PROP_TYPE.file;
            sceneProp->effect = PROP_TYPE.effect;
            sceneProp->actor = actor;
            sceneProp->placement.x = READ_FLOAT();
            sceneProp->placement.y = READ_FLOAT();
            sceneProp->placement.z = READ_FLOAT();
            sceneProp->placement.w = READ_FLOAT();
            actor->propState[sceneProp->index] = PropHidden;
            sceneProp->placement.x += previousEventCamera[0];
            sceneProp->placement.y += previousEventCamera[1];
            sceneProp->placement.z += previousEventCamera[2];
            sceneProp->joint = 99;
            sceneProp->group = 17;
            break;
        case 0x46000000:
            actor->propState[code & 0xffff] = PropActive;
            break;
        case 0x47000000:
            actor->propState[code & 0xffff] = PropFinished;
            break;
        case 0x50000000:
            actor->eventEquipment |= 1;
            setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->lighting.renderFlags &= ~0x80000000;
            break;
        case 0x51000000:
            actor->eventEquipment &= ~1;
            actor->lighting.renderFlags |= 0x80000000;
            break;
        case 0x5d000000:
            actor->bag.pendingItem = (short)(code & 0xffffff);
            break;
        case 0x5b000000:
            if (actor->enemyGroup == 1) {
                switch (code & 0xffffff) {
                case 32:
                    EQUIP(32, 17);
                    break;
                case 33:
                    EQUIP(33, 18);
                    break;
                case 35:
                    EQUIP(35, 4);
                    break;
                case 38:
                    EQUIP(38, 6);
                }
            }
            break;
        case 0x16000000:
            offset.x = READ_FLOAT();
            offset.y = READ_FLOAT();
            offset.z = READ_FLOAT();
            offset.w = 1.0f;
            if (stageCutCommands[currentStage])
                stageCutCommands[currentStage](0, &offset, 0, code & 0xffff);
            break;
        case 0x15000000:
            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = 0.0f;
            offset.w = 1.0f;
            if (stageCutCommands[currentStage])
                stageCutCommands[currentStage](actor, &offset, (code & 0xff0000) >> 16, code & 0xffff);
            break;
        case 0x78000000:
            offset.x = READ_FLOAT();
            offset.y = READ_FLOAT();
            offset.z = READ_FLOAT();
            offset.w = 1.0f;
            if (stageCutCommands[currentStage])
                stageCutCommands[currentStage](actor, &offset, (code & 0xff0000) >> 16, code & 0xffff);
            break;
        case 0x54000000:
            lightIds[4] = (unsigned short)(code & 0xffff);
            code = *commands++;
            lightIds[0] = (unsigned short)(code & 0xffff);
            lightIds[1] = (unsigned short)((code & 0xffff0000) >> 16);
            code = *commands++;
            lightIds[2] = (unsigned short)(code & 0xffff);
            lightIds[3] = (unsigned short)((code & 0xffff0000) >> 16);
            setModelLights(&actor->lighting, lightIds[0], lightIds[1], lightIds[2], lightIds[3], lightIds[4]);
            break;
        case 0x56000000:
            actor->lighting.ambientIndex = (unsigned short)(code & 0xffffff);
            break;
        case 0x5c000000:
            actor->eventFlags |= 0x200;
            actor->eventFlags &= ~0x400;
            actor->pathKey = 0;
            actor->pathCount = *(short *)commands;
            actor->eventPath = (unsigned char *)(commands + 1);
            commands += (code & 0xffffff) >> 2;
            break;
        case 0x5e000000:
            switch (code & 0xffffff) {
            case 0: actor->lighting.viewDetail[0] = 0x80; break;
            case 1: actor->lighting.viewDetail[0] = 0x81; break;
            case 2: actor->lighting.viewDetail[0] = 0x82; break;
            case 3: actor->lighting.viewDetail[0] = 0x83;
            }
            break;
        case 0x62000000:
            actor->lighting.textureSet = (unsigned short)(code & 0xffff);
            break;
        case 0x61000000:
            switch (code & 0xffff) {
            case 0: actor->lighting.flags &= ~0x18000; break;
            case 1: actor->lighting.flags |= 0x8000; break;
            case 2: actor->lighting.flags |= 0x10000;
            }
            break;
        case 0x68000000:
            actor->eventEquipment |= 2;
            actor->lighting.renderFlags |= 0x1000;
            break;
        case 0x69000000:
            actor->eventEquipment &= ~2;
            actor->lighting.renderFlags &= ~0x1000;
            break;
        case 0x6a000000:
            actor->eventFlags &= ~HideEventShadow;
            break;
        case 0x6b000000:
            actor->eventFlags |= HideEventShadow;
            break;
        case 0x75000000:
            source = (EventPropLight *)createTask(updatePropLight, 9400, sizeof(EventPropLight), "BLHT");
            actor->propLight = source;
            source->actor = actor;
            source->state = PropHidden;
            source->joint = (code & 0xff00) >> 8;
            source->index = code & 0xff;
            source->offset.x = READ_FLOAT();
            source->offset.y = READ_FLOAT();
            source->offset.z = READ_FLOAT();
            source->offset.w = 1.0f;
            source->red = READ_FLOAT();
            source->green = READ_FLOAT();
            source->blue = READ_FLOAT();
            source->radius = READ_FLOAT();
            source->group = 2;
            break;
        case 0x76000000:
            if (actor->propLight)
                actor->propLight->state = PropActive;
            break;
        case 0x77000000:
            if (actor->propLight)
                actor->propLight->state = PropFinished;
            break;
        case 0x79000000:
            if (sceneFlags == 1)
                playOnChannel(*commands + 3001, (unsigned char)actor->enemyGroup);
            else
                playOnChannel(*commands + 4001, (unsigned char)actor->enemyGroup);
            eventChannels[actor->enemyGroup] = 1;
            if (actor->lighting.channels[Mouth])
                actor->speechFlags = SpeechActive;
            else
                actor->speechFlags = 0;
            actor->mouthKey = 0;
            actor->speechFrame = -1;
            actor->speechCut = actor->actorCut;
            actor->speechData = (short *)(commands + 1);
            commands += ((code & 0xffffff) - 4) >> 2;
            break;
        case 0x7a000000:
            actor->mouthKey = 0;
            actor->speechFlags |= SwitchMouthKey;
            break;
        case 0x7b000000:
            actor->mouthKey = 1;
            actor->speechFlags |= SwitchMouthKey;
            break;
        case 0x7c000000:
            if (actor->lighting.channels[Mouth]) {
                actor->speechFlags = 0;
                actor->lighting.channels[Mouth]->flags |= ChannelReset;
            }
        }
    } while (!breakLoop);
    actor->eventScript = (unsigned char *)commands;
}
