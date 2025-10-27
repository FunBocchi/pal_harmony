//
// Created on 2025/10/13.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_UIGAME_H
#define PAL_HARMONY_1_0_UIGAME_H
#include "My_SDL.h"
#include "global.h"
#include "palcommon.h"
#include "palette.h"
#include "video.h"
void PAL_DrawOpeningMenuBackground(void);
//  开始菜单
int PAL_OpeningMenu(void);
int PAL_SaveSlotMenu(uint16_t wDefaultSlot);
static void PAL_SellMenu_OnItemChange(uint16_t wCurrentItem);
void PAL_BuyMenu(uint16_t wStoreNum);
static void PAL_BuyMenu_OnItemChange(uint16_t wCurrentItem);
void PAL_SellMenu(void);
bool PAL_ConfirmMenu(void);
void PAL_EquipItemMenu(uint16_t wItem);
void PAL_InGameMagicMenu(void);
void PAL_InGameMenu(void);
LPBOX
PAL_ShowCash(uint32_t dwCash);
static void PAL_InGameMenu_OnItemChange(uint16_t wCurrentItem);
void PAL_PlayerStatus(void);
static void PAL_InventoryMenu(void);
uint16_t PAL_ItemUseMenu(uint16_t wItemToUse);
bool  PAL_SwitchMenu(bool  fEnabled);
static void  PAL_SystemMenu_OnItemChange(uint16_t wCurrentItem);
static bool PAL_SystemMenu(void);
#endif // PAL_HARMONY_1_0_UIGAME_H
