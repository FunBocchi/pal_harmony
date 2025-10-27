//
// Created on 2025/10/18.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_RES_H
#define PAL_HARMONY_1_0_RES_H

#include "map.h"
#include "global.h"
#include "palcommon.h"
#include <cstdint>
typedef enum tagLOADRESFLAG {
    kLoadScene = (1 << 0),        // load a scene
    kLoadPlayerSprite = (1 << 1), // load player sprites
} LOADRESFLAG,
    *LPLOADRESFLAG;

LPPALMAP PAL_GetCurrentMap(void);
unsigned char *PAL_GetEventObjectSprite(uint16_t wEventObjectID);
unsigned char *PAL_GetPlayerSprite(uint8_t bPlayerIndex);
static void PAL_FreeEventObjectSprites(void);
static void PAL_FreePlayerSprites(void);
void PAL_FreeResources(void);
void PAL_InitResources(void);
void PAL_SetLoadFlags(uint8_t bFlags);
void PAL_LoadResources(void);
void test_scene();
#endif // PAL_HARMONY_1_0_RES_H
