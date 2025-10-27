//
// Created on 2025/10/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_PALETTE_H
#define PAL_HARMONY_1_PALETTE_H
#include "My_SDL.h"
#include "palcommon.h"
#include "util.h"
#include <rawfile/raw_file.h>
#define    FPS             10
#define    FRAME_TIME      (1000 / FPS)
SDL_Color *PAL_GetPalette(int, bool);
void PAL_SetPalette(int, bool);
void PAL_FadeIn(int iPaletteNum, bool fNight, int iDelay);
void PAL_FadeOut(int iDelay);

void PAL_FadeToRed(void);

void PAL_SceneFade(int iPaletteNum, bool fNight, int iStep);

void PAL_ColorFade(int iDelay, uint8_t bColor, bool fFrom);

void PAL_PaletteFade(int iPaletteNum, bool fNight, bool fUpdateScene) ;

#endif // PAL_HARMONY_1_PALETTE_H
//