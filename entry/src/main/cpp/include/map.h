//
// Created on 2025/10/18.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_MAP_H
#define PAL_HARMONY_1_0_MAP_H
#include <cstdint>
#include "palcommon.h"
#include "jy1.h"
typedef struct tagPALMAP {
    uint32_t Tiles[128][64][2];
    unsigned char *pTileSprite;
    int iMapNum;
} PALMAP, *LPPALMAP;
typedef const PALMAP *LPCPALMAP;

const unsigned char *PAL_MapGetTileBitmap(uint8_t x, uint8_t y, uint8_t h, uint8_t ucLayer, LPCPALMAP lpMap);
uint8_t PAL_MapGetTileHeight(uint8_t x, uint8_t y, uint8_t h, uint8_t ucLayer, LPCPALMAP lpMap);
LPPALMAP PAL_LoadMap(int iMapNum, RawFile *fpMapMKF, RawFile *fpGopMKF);
void PAL_FreeMap(LPPALMAP lpMap);
void PAL_MapBlitToSurface(LPCPALMAP lpMap, SDL_Surface *lpSurface, const SDL_Rect *lpSrcRect, uint8_t ucLayer);
bool PAL_MapTileIsBlocked(uint8_t x, uint8_t y, uint8_t h, LPCPALMAP lpMap);
#endif // PAL_HARMONY_1_0_MAP_H
