//
// Created on 2025/10/18.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_SCENE_H
#define PAL_HARMONY_1_0_SCENE_H
#include <cstdint>
#include "global.h"
#include "res.h"
typedef struct tagSPRITE_TO_DRAW {
    const uint8_t *lpSpriteFrame; // pointer to the frame bitmap
    uint32_t pos;                 // position on the scene
    int iLayer;                   // logical layer
} SPRITE_TO_DRAW;

static void PAL_CalcCoverTiles(SPRITE_TO_DRAW *lpSpriteToDraw);
static void PAL_AddSpriteToDraw(const unsigned char *lpSpriteFrame, int x, int y, int iLayer);
void PAL_ApplyWave(SDL_Surface *lpSurface);
bool PAL_CheckObstacle(uint32_t pos, bool fCheckEventObjects, uint16_t wSelfObject);
void PAL_NPCWalkOneStep(uint16_t wEventObjectID, int iSpeed);
static void PAL_SceneDrawSprites(void);
void PAL_UpdateParty(void);
void PAL_UpdatePartyGestures(bool fWalking);
void PAL_MakeScene(void);
#endif // PAL_HARMONY_1_0_SCENE_H
