#include "attachment.h"
#include "blood_effects.h"
#include "enemy.h"
#include "model.h"
#include "model_draw.h"
#include "model_motion.h"
#include "projection.h"
#include "replay_effects.h"
#include "settings.h"
#include "skill_demo.h"
#include "weapon_effects.h"

void updateModelAttachment(void *data)
{
#include "attachment_model.inl"
}

void updateRemoteAttachment(void *data)
{
#define REMOTE_ATTACHMENT
#include "attachment_model.inl"
#undef REMOTE_ATTACHMENT
}

void redrawModelAttachment(void *data)
{
    EquipmentAttachment *current = (EquipmentAttachment *)data;
    int active = 0;
    WeaponPreset *profile;
    if (!areaIsActive(&current->owner->position, &current->area))
        return;
    profile = &weaponPresets[current->id];
    active = !(current->parentModel->renderFlags & 0x100000);
    active |= profile->flags & 0x80000000;
    if (!(current->parentModel->renderFlags & 0x80000000) && active) {
        current->lighting.nearest[0] = current->parentModel->nearest[0];
        advanceModelAnimation(&current->lighting);
        if ((current->parentModel->flags & 0x300)
            && (current->parentModel->submittedFrame == renderFrame) != 0) {
            if (drawModel(&current->lighting, 0x1002) != -1) {
                setProjection(&current->lighting.transform);
                transformVector(&current->trail[current->trailIndex][0], &profile->start);
                transformVector(&current->trail[current->trailIndex][1], &profile->end);
                if (current->intensity != 0.0f) {
                    switch (current->id) {
                    case 4: case 5: case 6: case 7:
                        drawShortTrail(current);
                        break;
                    case 15: case 34: case 35:
                        if (current->children[0])
                            updateShortTrail(current);
                        else
                            updateAttachmentTrail(current);
                        break;
                    default:
                        drawAttachmentTrail(current);
                    }
                }
            }
            if (bloodEffectMode() == 1)
                drawAttachmentBlood(current);
        }
    }
}
