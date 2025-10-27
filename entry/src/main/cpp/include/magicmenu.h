//
// Created on 2025/10/24.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_MAGICMENU_H
#define PAL_HARMONY_1_0_MAGICMENU_H

#include <cstdint>
void PAL_MagicSelectionMenuInit(uint16_t wPlayerRole, bool fInBattle, uint16_t wDefaultMagic);
uint16_t PAL_MagicSelectionMenuUpdate(void);
uint16_t PAL_MagicSelectionMenu(uint16_t wPlayerRole, bool fInBattle, uint16_t wDefaultMagic);
#endif // PAL_HARMONY_1_0_MAGICMENU_H
