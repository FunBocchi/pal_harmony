//
// Created on 2025/10/22.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_PLAY_H
#define PAL_HARMONY_1_0_PLAY_H
#include "main_test.h"
void PAL_GameEquipItem(void);
void PAL_WaitForKey(uint32_t wTimeOut);
void PAL_GameUpdate(bool fTrigger);
void PAL_GameUseItem(void);
void PAL_Search(void);
void PAL_StartFrame(void);
#endif // PAL_HARMONY_1_0_PLAY_H
