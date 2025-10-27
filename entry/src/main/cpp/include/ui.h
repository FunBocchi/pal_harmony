//
// Created on 2025/10/13.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_UI_H
#define PAL_HARMONY_1_0_UI_H
#include "My_SDL.h"
#include "palcommon.h"
#include "text.h"
#include "video.h"
#include <cstdint>
#include <rawfile/raw_file.h>

#define MENUITEM_COLOR_EQUIPPEDITEM 0xC8

#define DESCTEXT_COLOR 0x2E

#ifdef PAL_WIN95
#define MAINMENU_BACKGROUND_FBPNUM 2
#else
#define MAINMENU_BACKGROUND_FBPNUM 60
#endif
#define RIX_NUM_OPENINGMENU 4
#define MAINMENU_LABEL_NEWGAME 7
#define MAINMENU_LABEL_LOADGAME 8

#define LOADMENU_LABEL_SLOT_FIRST 43

#define CONFIRMMENU_LABEL_NO 19
#define CONFIRMMENU_LABEL_YES 20

#define CASH_LABEL 21

#define SWITCHMENU_LABEL_DISABLE 17
#define SWITCHMENU_LABEL_ENABLE 18

#define GAMEMENU_LABEL_STATUS 3
#define GAMEMENU_LABEL_MAGIC 4
#define GAMEMENU_LABEL_INVENTORY 5
#define GAMEMENU_LABEL_SYSTEM 6

#define SYSMENU_LABEL_SAVE 11
#define SYSMENU_LABEL_LOAD 12
#define SYSMENU_LABEL_MUSIC 13
#define SYSMENU_LABEL_SOUND 14
#define SYSMENU_LABEL_QUIT 15
#define SYSMENU_LABEL_BATTLEMODE (PAL_ADDITIONAL_WORD_FIRST)

#define BATTLESPEEDMENU_LABEL_1 (PAL_ADDITIONAL_WORD_FIRST + 1)
#define BATTLESPEEDMENU_LABEL_2 (PAL_ADDITIONAL_WORD_FIRST + 2)
#define BATTLESPEEDMENU_LABEL_3 (PAL_ADDITIONAL_WORD_FIRST + 3)
#define BATTLESPEEDMENU_LABEL_4 (PAL_ADDITIONAL_WORD_FIRST + 4)
#define BATTLESPEEDMENU_LABEL_5 (PAL_ADDITIONAL_WORD_FIRST + 5)

#define INVMENU_LABEL_USE 23
#define INVMENU_LABEL_EQUIP 22

#define STATUS_BACKGROUND_FBPNUM 0
#define STATUS_LABEL_EXP 2
#define STATUS_LABEL_LEVEL 48
#define STATUS_LABEL_HP 49
#define STATUS_LABEL_MP 50
#define STATUS_LABEL_ATTACKPOWER 51
#define STATUS_LABEL_MAGICPOWER 52
#define STATUS_LABEL_RESISTANCE 53
#define STATUS_LABEL_DEXTERITY 54
#define STATUS_LABEL_FLEERATE 55
#define STATUS_COLOR_EQUIPMENT 0xBE

#define BUYMENU_LABEL_CURRENT 35
#define SELLMENU_LABEL_PRICE 25

#define SPRITENUM_SLASH 39
#define SPRITENUM_ITEMBOX 70
#define SPRITENUM_CURSOR_YELLOW 68
#define SPRITENUM_CURSOR 69
#define SPRITENUM_PLAYERINFOBOX 18
#define SPRITENUM_PLAYERFACE_FIRST 48

#define EQUIPMENU_BACKGROUND_FBPNUM 1

#define ITEMUSEMENU_COLOR_STATLABEL 0xBB

#define BATTLEWIN_GETEXP_LABEL 30
#define BATTLEWIN_BEATENEMY_LABEL 9
#define BATTLEWIN_DOLLAR_LABEL 10
#define BATTLEWIN_LEVELUP_LABEL 32
#define BATTLEWIN_ADDMAGIC_LABEL 33
#define BATTLEWIN_LEVELUP_LABEL_COLOR 0x39
#define SPRITENUM_ARROW 47

#define BATTLE_LABEL_ESCAPEFAIL 31
#define CHUNKNUM_SPRITEUI 9

#define MENUITEM_COLOR 0x4F
#define MENUITEM_COLOR_INACTIVE 0x1C
#define MENUITEM_COLOR_CONFIRMED 0x2C
#define MENUITEM_COLOR_SELECTED_INACTIVE 0x1F
#define MENUITEM_COLOR_SELECTED_FIRST 0xF9
#define MENUITEM_COLOR_SELECTED_TOTALNUM 6

#define MAINMENU_BACKGROUND_FBPNUM 60

#define MAINMENU_LABEL_NEWGAME 7
#define MAINMENU_LABEL_LOADGAME 8

#define LOADMENU_LABEL_SLOT_FIRST 43

#define MENUITEM_COLOR_SELECTED                                    \
   (MENUITEM_COLOR_SELECTED_FIRST +                                \
      SDL_GetTicks() / (600 / MENUITEM_COLOR_SELECTED_TOTALNUM)    \
      % MENUITEM_COLOR_SELECTED_TOTALNUM)
extern unsigned char * gpSpriteUI;
typedef struct tagBOX {
    uint32_t pos;
    uint16_t wWidth, wHeight;
    SDL_Surface *lpSavedArea;
} BOX, *LPBOX;

typedef struct tagOBJECTDESC {
    uint16_t wObjectID;
    char *lpDesc;
    struct tagOBJECTDESC *next;
} OBJECTDESC, *LPOBJECTDESC;

typedef struct tagMENUITEM {
    uint16_t wValue;
    uint16_t wNumWord;
    bool fEnabled;
    uint32_t pos;
} MENUITEM, *LPMENUITEM;

typedef void (*LPITEMCHANGED_CALLBACK)(uint16_t);
// 用于PAL_ReadMenu 函数的回执创建监听所设计的结构体
struct PAL_ReadMenu_stats {
    LPITEMCHANGED_CALLBACK lpfnMenuItemChanged;
    LPMENUITEM rgMenuItem;
    int nMenuItem;
    int wCurrentItem;
    char bLabelColor;
};
extern PAL_ReadMenu_stats PAL_OpeningMenu_stats, PAL_SaveSlotMenu_stats, PAL_ConfirmMenu_stats;

#define MENUITEM_VALUE_CANCELLED 0xFFFF

typedef enum tagNUMCOLOR { kNumColorYellow, kNumColorBlue, kNumColorCyan } NUMCOLOR;

typedef enum tagNUMALIGN { kNumAlignLeft, kNumAlignMid, kNumAlignRight } NUMALIGN;
// 函数
int PAL_InitUI(void);
void PAL_FreeUI(void);
LPOBJECTDESC PAL_LoadObjectDesc(const char *);
uint32_t PAL_RLEGetWidth(const unsigned char *);
uint32_t PAL_RLEGetHeight(const unsigned char *);
uint16_t PAL_SpriteGetNumFrames(const unsigned char *);
LPBOX PAL_CreateBox(uint32_t, int, int, int, bool);
LPBOX PAL_CreateSingleLineBox(uint32_t, int, bool);
void PAL_DeleteBox(LPBOX lpBox);
void PAL_DrawNumber(unsigned int, unsigned int, uint32_t, NUMCOLOR, NUMALIGN);
void PAL_FreeObjectDesc(LPOBJECTDESC);
char *PAL_GetObjectDesc(LPOBJECTDESC, uint16_t);
void PAL_ReadMenu_();
void PAL_ReadMenu_tell(LPITEMCHANGED_CALLBACK lpfnMenuItemChanged, LPMENUITEM rgMenuItem, int nMenuItem,
                       uint16_t *wCurrentItem, char bLabelColor);
//void PAL_ReadMenu(LPITEMCHANGED_CALLBACK lpfnMenuItemChanged, LPMENUITEM rgMenuItem, int nMenuItem,
//                  int *wDefaultItem, char bLabelColor);
//bool PAL_ReadMenu_(LPITEMCHANGED_CALLBACK lpfnMenuItemChanged, LPMENUITEM rgMenuItem, int nMenuItem,
//                   int *wCurrentItem, char bLabelColor);
uint16_t PAL_ReadMenu(LPITEMCHANGED_CALLBACK lpfnMenuItemChanged, LPMENUITEM rgMenuItem, int nMenuItem,
                      uint16_t wDefaultItem, uint8_t bLabelColor);
#endif // PAL_HARMONY_1_0_UI_H
