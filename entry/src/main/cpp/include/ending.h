//
// Created on 2025/10/25.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_ENDING_H
#define PAL_HARMONY_1_0_ENDING_H
#include "global.h"
#include "palette.h"
#include "play.h"
#include "rngplay.h"
#include "scene.h"
#include "sound.h"
#include "util.h"
#include <cstdint>
void PAL_EndingSetEffectSprite(uint16_t wSpriteNum);
void PAL_ShowFBP(uint16_t wChunkNum, uint16_t wFade);
void PAL_ScrollFBP(uint16_t wChunkNum, uint16_t wScrollSpeed, bool fScrollDown);
void PAL_ScrollFBP(uint16_t wChunkNum, uint16_t wScrollSpeed, bool fScrollDown);
void PAL_EndingAnimation(void);
void PAL_NEW_EndingScreen2(void);
void PAL_NEW_EndingScreen1(void);
#endif //PAL_HARMONY_1_0_ENDING_H
