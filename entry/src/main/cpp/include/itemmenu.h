//
// Created on 2025/10/22.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_ITEMMENU_H
#define PAL_HARMONY_1_0_ITEMMENU_H
#include "global.h"
#include "input.h"
#include "scene.h"
#include "ui.h"
#include <cstdint>

void PAL_ItemSelectMenuInit(uint16_t wItemFlags);
uint16_t PAL_ItemSelectMenuUpdate(void) ;
uint16_t PAL_ItemSelectMenu(LPITEMCHANGED_CALLBACK lpfnMenuItemChanged, uint16_t wItemFlags);
#endif // PAL_HARMONY_1_0_ITEMMENU_H
