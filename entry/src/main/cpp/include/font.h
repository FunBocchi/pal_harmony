//
// Created on 2025/10/14.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_FONT_H
#define PAL_HARMONY_1_0_FONT_H
#include "My_SDL.h"

void PAL_DrawCharOnSurface(uint16_t wChar, SDL_Surface *lpSurface, uint32_t pos, char bColor);
void PAL_DrawASCIICharOnSurface(char bChar, SDL_Surface *lpSurface, uint32_t pos, char bColor) ;
int PAL_InitFont(void);
void PAL_FreeFont(void);
#endif //PAL_HARMONY_1_0_FONT_H
