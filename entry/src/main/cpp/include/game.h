//
// Created on 2025/10/25.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_GAME_H
#define PAL_HARMONY_1_0_GAME_H
#include <cstdint>
#include "global.h"
#include "uigame.h"
#include <cstdint>
#include "input.h"
#include "res.h"
#include "sound.h"
void PAL_GameMain(void);
static void PAL_GameStart(void);
#endif //PAL_HARMONY_1_0_GAME_H
