// Both tasks launch particles in the joint's frame. Only the first
// drop of the main spray can leave marks on nearby surfaces.
{
#ifdef SPRAY_DROPS
    CutSpray *spray = (CutSpray *)task;
    enum { Count = 40 };
#else
    CutStreams *spray = (CutStreams *)task;
    enum { Count = 5 };
#endif
    int drop;
    float angle;
    Vec4 local;
    Matrix4 localMatrix, attachment;
    if ((stageSignals & EndStage) || !spray->life || (spray->model->renderFlags & 0x400)) {
        destroyTask((Task *)task);
        return;
    }
    if (!spray->flags && spray->life < 534) {
        destroyTask(spray);
        return;
    }
    for (drop = 0; drop < Count; ++drop) {
        switch (spray->phase[drop]) {
        case 0:
            jointPosition(&spray->position[drop], spray->model, spray->joint);
            if (!spray->flags)
                angle = (-0.5f + randomUnit()) * 1.5707964f;
            else
                angle = (-0.5f + randomUnit()) * 0.78539819f;
            applyRotationY(&localMatrix, &identity, angle);
            applyRotationX(&localMatrix, &localMatrix, -1.5707964f);
            applyMatrix(&local, &localMatrix, &spray->direction);
#ifdef SPRAY_DROPS
            scaleXYZ(&local, &local, 2);
#else
            scaleXYZ(&local, &local, 3);
#endif
            attachmentMatrix(&attachment, spray->model, spray->joint, 0);
            applyMatrix(&spray->velocity[drop], &attachment, &local);
            spray->velocity[drop].y -= randomUnit() * 2;
#ifdef SPRAY_DROPS
            scaleXYZ(&spray->direction, &spray->direction, 0.998f);
            spray->timer[drop] = randomBelow(40);
            spray->size[drop] = randomUnit() * 20 + 10;
#else
            scaleXYZ(&spray->direction, &spray->direction, 0.98f);
            spray->timer[drop] = randomBelow(40);
            spray->size[drop] = randomUnit() * 15 + 15;
#endif
            spray->alpha[drop] = (unsigned char)(spray->timer[drop] + 80);
            spray->tile[drop] = randomBelow(3);
            ++spray->phase[drop];
#ifdef SPRAY_DROPS
            if (drop == 0)
                spray->landed = 0;
#endif
            break;
        case 1:
#ifdef SPRAY_DROPS
            if (drop == 0)
                checkSprayContact(spray, drop);
#endif
            // Both flag paths apply the same acceleration.
            if (!spray->flags)
                spray->velocity[drop].y += 0.1f;
            else
                spray->velocity[drop].y += 0.1f;
            scaleXYZ(&spray->velocity[drop], &spray->velocity[drop], 0.98f);
            scaleXYZ(&local, &spray->velocity[drop], 3);
            addVector(&spray->position[drop], &spray->position[drop], &local);

            if (spray->timer[drop]) {
                --spray->timer[drop];
            } else if (spray->flags & 3) {
                if (spray->life > 40)
                    spray->phase[drop] = 0;
            } else {
                if (spray->life > 580)
                    spray->phase[drop] = 0;
            }
#ifdef SPRAY_DROPS
            spray->size[drop] += 0.2f;
            if (spray->alpha[drop])
                --spray->alpha[drop];
#else
            spray->size[drop] += 0.5f;
            if (spray->alpha[drop] >= 4)
                spray->alpha[drop] -= 4;
#endif
            if (spray->timer[drop] % 10 == 0 && spray->tile[drop] < 2)
                ++spray->tile[drop];
            break;
        }
    }
    if (spray->life)
        --spray->life;
#ifdef SPRAY_DROPS
    drawCutSpray(task);
#else
    drawCutStreams(task);
#endif
}
