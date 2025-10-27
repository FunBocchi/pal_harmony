//
// Created on 2025/10/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_MY_SDL_H
#define PAL_HARMONY_1_MY_SDL_H
#include "common/log_common.h"
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#define SDL_SWSURFACE 1

struct SDL_Color {
    uint8_t r, g, b;
};
struct SDL_Palette {
    int ncolor;
    SDL_Color *colors;
};
struct SDL_Rect {
    int x, y, w, h;
};
struct SDL_Surface {
    void *pixels;
    int w;
    int h;
    int pitch;
    int type_color;
    SDL_Palette *Palette_;
    SDL_Rect rect;
};

bool SDL_MUSTLOCK(SDL_Surface *);
int SDL_LockSurface(SDL_Surface *);
void SDL_UnlockSurface(SDL_Surface *);
void SDL_FreeSurface(SDL_Surface *gpScreen);
SDL_Surface *SDL_CreateRGBSurface(int, int, int, int, int, int, int, int);
void SDL_FillRect(SDL_Surface *, SDL_Rect *, uint32_t);
void SDL_UpdateRect(SDL_Surface *, int, int, int, int);
void SDL_SoftStretch(SDL_Surface *, SDL_Rect *, SDL_Surface *, SDL_Rect *);
void SDL_SetSurfacePalette(SDL_Surface *, SDL_Palette *palette);
int SDL_BlitSurface(SDL_Surface *, const SDL_Rect *, SDL_Surface *, SDL_Rect *);
#endif // PAL_HARMONY_1_MY_SDL_H
