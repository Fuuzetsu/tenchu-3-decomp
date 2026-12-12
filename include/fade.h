#pragma once

enum FadeMode {
    ToBlack, FromBlack, ToWhite, FromWhite, ToHalfBlack, FromHalfBlack
};

void drawFade();
void setDimmer(float amount);
void startFade(int frames, FadeMode mode);
void finishFade(FadeMode mode);
int fadeComplete();

extern short screenFadeAlpha;
