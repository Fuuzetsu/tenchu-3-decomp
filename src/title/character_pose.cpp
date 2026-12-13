#include "character.h"
#include "character_menu.h"
#include "model_motion.h"
#include "settings.h"
#include "view.h"

enum { BlendingPose = 4 };

void updateCharacterFigure(void *data)
{
    CharacterFigure *current = (CharacterFigure *)data;
    CharacterMenu *menu = current->menu;
    int complete = 0;
    short drawFrame[3] = {35, 10, 20};
    SelectionMotion *entry;
    int i;
    if (menu->closing)
        current->phase = 1000;
    switch (current->phase) {
    case 0:
        current->poses = selectionMotions[current->character == Tesshu && releaseLanguage == Japanese
                                              ? 3 : current->character];
        current->requested = -1;
        current->playing = 0;
        current->alternate = redrawCharacterFigure;
        playModelChannel(&current->model, 0, 0, 1);
        ++current->phase;
        // Fall through.
    case 1:
        switch (current->character) {
        case Rikimaru:
            current->model.position.x = 200;
            current->step = -10;
            break;
        case Ayame:
            current->model.position.x = -200;
            current->step = 10;
            break;
        case Tesshu:
            current->model.position.x = 0;
            current->model.position.y = 0;
            current->model.position.z = -60;
            current->step = 0;
            break;
        }
        ++current->phase;
        break;
    case 2:
        if (menu->signals & BeginEntrance) {
            if (current->character == Tesshu)
                current->phase = 100;
            else
                ++current->phase;
        }
        break;
    case 3:
        current->model.position.x += current->step;
        if (current->model.position.x == 0)
            ++current->phase;
        // The first slide starts with requested == -1. Compute only the address
        // until the new pose replaces that sentinel below.
        entry = (SelectionMotion *)((unsigned long)current->poses
                                    + sizeof(SelectionMotion) * current->requested);
        if (current->requested != menu->pose[current->character]) {
            current->requested = menu->pose[current->character];
            entry = &current->poses[current->requested];
            initExternalMotion(&current->model, current->motion, entry->track);
        }
        advanceModelAnimation(&current->model);
        if (current->model.motionFrame == current->model.lastFrame) {
            if (entry->loop) {
                initExternalMotion(&current->model, current->motion, entry->track);
            } else if (entry->next != -1) {
                current->requested = entry->next;
                menu->pose[current->character] = entry->next;
                entry = &current->poses[current->requested];
                initExternalMotion(&current->model, current->motion, entry->track);
            }
        }
        for (i = 0; i < 4; ++i)
            current->model.nearest[i] = menu->lightSets[current->character + 2][i];
        current->model.ambientIndex = menu->lightSets[current->character + 2][4];
        if (menu->visible & (1 << (current->character + 10)))
            drawActorModel(&current->model, 2);
        break;
    case 4:
        menu->signals |= EntranceComplete;
        current->phase = 100;
        break;
    case 100:
        // The requested pose stays latched while the playing pose blends
        // into its resting or focused loop.
        entry = &current->poses[current->playing];
        if (current->requested != menu->pose[current->character]) {
            current->requested = menu->pose[current->character];
            current->playing = current->requested;
            entry = &current->poses[current->playing];
            initExternalMotion(&current->model, current->motion, entry->track);
            if (current->playing == ConfirmPose) {
                blendModelChannel(&current->model, 0, 4, 10);
                blendModelChannel(&current->model, 1, 6, 10);
                switch (current->character) {
                case Rikimaru:
                    delaySelectionSound(menu, 41, 2, 40);
                    delaySelectionSound(menu, 57, 3, 73);
                    break;
                case Ayame:
                    delaySelectionSound(menu, 41, 2, 12);
                    delaySelectionSound(menu, 62, 3, 25);
                    delaySelectionSound(menu, 41, 4, 15);
                    delaySelectionSound(menu, 62, 5, 28);
                    break;
                }
            }
        }
        for (i = 0; i < 4; ++i)
            current->model.nearest[i] = menu->lightSets[current->character + 2][i];
        current->model.ambientIndex = menu->lightSets[current->character + 2][4];

        if (current->flags & BlendingPose) {
            rotateXYZ(&current->model.transform, &identity, &current->model.rotation);
            setTranslation(&current->model.transform, &current->model.position);
            if (updateModelBlend(&current->model))
                current->flags &= ~BlendingPose;
        } else {
            complete = advanceModelAnimation(&current->model);
        }
        if (current->requested == ConfirmPose && current->model.motionFrame >= drawFrame[current->character])
            current->showEquipment = 1;
        if (complete || current->model.motionFrame == current->model.lastFrame ||
            current->model.motionFlags & ReachedLastFrame) {
            if (current->playing == ConfirmPose)
                menu->signals |= ConfirmationComplete;
            if (entry->loop) {
                initExternalMotion(&current->model, current->motion, entry->track);
            } else if (entry->next != -1) {
                current->playing = entry->next;
                current->blendFrames = entry->blend;
                entry = &current->poses[current->playing];
                current->model.motionFlags &= ~DisableTranslation;
                blendExternalMotion(&current->model, current->motion, entry->track, current->blendFrames);
                current->model.motionFlags &= ~(SkipJointOneBlend | SkipRootBlend);
                current->model.frame = 0;
                current->model.motionFrame = -100;
                current->flags |= BlendingPose;
            }
        }
        if (menu->visible & (1 << (current->character + 10))) {
            copyVector(&current->model.origin, &current->model.position);
            drawActorModel(&current->model, 2);
        }
        break;
    case 1000:
        current->update = releaseCharacterFigure;
        current->phase = 0;
        break;
    }
}
