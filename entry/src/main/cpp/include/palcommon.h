//
// Created on 2025/10/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".
#include "My_SDL.h"
#include "util.h"
#ifndef PAL_HARMONY_1_PALCOMMON_H
#define PAL_HARMONY_1_PALCOMMON_H
#define SEEK_SET 0
#define SWAP16(X) (X)
#define SWAP32(X) (X)
#define PAL_XY(x, y) (uint32_t)(((((uint16_t)(y)) << 16) & 0xFFFF0000) | (((uint16_t)(x)) & 0xFFFF))
#define PAL_X(xy) (short)((xy) & 0xFFFF)
#define PAL_Y(xy) (short)(((xy) >> 16) & 0xFFFF)
typedef enum tagPALDIRECTION {
    kDirSouth = 0,
    kDirWest,
    kDirNorth,
    kDirEast,
    kDirUnknown
} PALDIRECTION,
    *LPPALDIRECTION;

int PAL_FBPBlitToSurface(unsigned char *, SDL_Surface *);
int PAL_MKFGetChunkCount(RawFile *);
int PAL_MKFReadChunk(unsigned char *, unsigned int, unsigned int, RawFile *);
int PAL_MKFGetChunkSize(uint32_t uiChunkNum, RawFile *fp);
int PAL_MKFDecompressChunk(unsigned char *lpBuffer, uint32_t uiBufferSize, uint32_t uiChunkNum, RawFile *fp);
int PAL_MKFGetDecompressedSize(unsigned int uiChunkNum, RawFile *fp);
const unsigned char *PAL_SpriteGetFrame(const unsigned char *lpSprite, int iFrameNum);
int PAL_RLEBlitToSurface(const unsigned char *lpBitmapRLE, SDL_Surface *lpDstSurface, uint32_t pos);
int PAL_RLEBlitWithColorShift(const unsigned char *lpBitmapRLE, SDL_Surface *lpDstSurface, uint32_t pos,
                              int iColorShift);
int PAL_RLEBlitMonoColor(const unsigned char *lpBitmapRLE, SDL_Surface *lpDstSurface, uint32_t pos, uint8_t bColor,
                         int iColorShift);
int PAL_NEW_RLEBlitToSurfaceRotately(const unsigned char *lpBitmapRLE, SDL_Surface *lpDstSurface, uint32_t pos);
#endif // PAL_HARMONY_1_PALCOMMON_H
