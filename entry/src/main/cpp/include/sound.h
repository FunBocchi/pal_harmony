//
// Created on 2025/10/22.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_SOUND_H
#define PAL_HARMONY_1_0_SOUND_H
extern bool g_fNoSound, g_fNoMusic;

void init_sound();
void PAL_PlayMUS(int iNumRIX, bool fLoop, float flFadeTime);
void SOUND_Play(int iNumRIX);

#endif // PAL_HARMONY_1_0_SOUND_H
