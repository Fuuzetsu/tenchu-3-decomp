#include "cut_wave.h"
#include "screen.h"

extern int effectViewIndex;

Task *createCutWave(const Vec4 *position)
{
    CutWave *current = (CutWave *)createTask(updateCutWave, 23000, sizeof(CutWave), "Wave");
    int i;
    if (current) {
        current->alternate = drawCutWave;
        current->group = 17;
        copyVector(&current->center, position);
        current->unknown30 = 0;
        current->life = 70;
        for (i = 0; i < 64; ++i)
            current->columns.phase[i] = 0;
        for (i = 0; i < 32; ++i) {
            zeroVector(&current->chips.rotation[i]);
            current->chips.phase[i] = 0;
        }
    }
    return current;
}

void updateCutWave(void *data)
{
    CutWave *current = (CutWave *)data;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    updateWaveColumns(current, &current->columns);
    updateWaveChips(current, &current->chips);
    drawCutWave(data);
    if (current->life)
        --current->life;
}

void drawCutWave(void *data)
{
    CutWave *current = (CutWave *)data;
    drawWaveColumns(current, &current->columns);
    drawWaveChips(current, &current->chips);
}

void updateWaveColumns(CutWave *effect, WaveColumns *columns)
#include "rising_columns.inl"

void drawWaveColumns(CutWave *wave, WaveColumns *columns)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderWaveColumns(wave, columns, i);
}

void updateWaveChips(CutWave *wave, WaveChips *chips)
{
    int i;
    Vec4 offset;
    float angle, range;
    for (i = 0; i < 32; ++i) {
        switch (chips->phase[i]) {
        case 0:
            range = randomUnit() * 200;
            angle = (randomUnit() + -0.5f) * 6.2831855f;
            offset.x = sine(angle) * range;
            offset.y = 50;
            offset.z = cosine(angle) * range;
            offset.w = 0;
            addVector(&chips->position[i], &offset, &wave->center);
            zeroVector(&chips->velocity[i]);
            chips->velocity[i].y = -(400 - range) * 0.02f;
            chips->velocity[i].x = offset.x * 0.02f;
            chips->velocity[i].z = offset.z * 0.02f;
            chips->rotation[i].x = (randomUnit() + -0.5f) * 6.2831855f;
            chips->rotation[i].y = (randomUnit() + -0.5f) * 6.2831855f;
            chips->rotation[i].z = (randomUnit() + -0.5f) * 6.2831855f;
            chips->rotation[i].w = 0;
            chips->timer[i] = (short)randomBelow(50);
            ++chips->phase[i];
            break;
        case 1:
            chips->velocity[i].y += 0.2f;
            addVector(&chips->position[i], &chips->position[i], &chips->velocity[i]);
            chips->position[i].y -= 4;
            chips->alpha[i] = (unsigned char)(chips->timer[i] + 50);
            if (chips->timer[i])
                --chips->timer[i];
            else if (wave->life > 40)
                chips->phase[i] = 0;
        }
    }
}

void drawWaveChips(CutWave *wave, WaveChips *chips)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderWaveChips(wave, chips);
    }
}
