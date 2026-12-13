#include "attachment.h"
#include "enemy.h"
#include "linkage.h"
#include "model.h"
#include "model_draw.h"
#include "model_motion.h"
#include "projection.h"
#include "replay_effects.h"
#include "weapon_effects.h"

DATA_SECTION Vec4 contactLight = {200, 255, 240, 130};
DATA_SECTION Vec4 trailContactColor = {32, 64, 140, 0};
DATA_SECTION Vec4 bodyContactColor = {220, 60, 0, 0};

void updatePairedAttachment(void *data)
{
#include "attachment_pair.inl"
}

void updateEmptyAttachment(void *data)
{
#include "attachment_empty.inl"
}

void redrawPairedAttachment(void *data)
{
    ActorAttachment *item = (ActorAttachment *)data;
    if (!item->parentModel)
        drawModel(&item->lighting, 0x1002);
    else if (!(item->parentModel->renderFlags & 0x80000000) &&
             (item->parentModel->flags & 0x300) &&
             (item->parentModel->submittedFrame == renderFrame) != 0)
        drawModel(&item->lighting, 0x1002);
}

#define REMOTE_ATTACHMENT
void updateRemotePair(void *data)
{
#include "attachment_pair.inl"
}

void updateRemoteEmpty(void *data)
{
#include "attachment_empty.inl"
}
