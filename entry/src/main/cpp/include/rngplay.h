//
// Created on 2025/10/25.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_RNGPLAY_H
#define PAL_HARMONY_1_0_RNGPLAY_H
#include "global.h"
#include "jy1.h"
#include "palette.h"
#include "util.h"
#include <cstdint>
static int PAL_RNGReadFrame(unsigned char *lpBuffer, unsigned int uiBufferSize, unsigned int uiRngNum,
                            unsigned int uiFrameNum, RawFile *fpRngMKF);
static int PAL_RNGBlitToSurface(int iNumRNG, int iNumFrame, SDL_Surface *lpDstSurface, RawFile *fpRngMKF);
void PAL_RNGPlay(int iNumRNG, int iStartFrame, int iEndFrame, int iSpeed);
#endif // PAL_HARMONY_1_0_RNGPLAY_H
