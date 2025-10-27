//
// Created on 2025/10/20.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_UIBATTLE_H
#define PAL_HARMONY_1_0_UIBATTLE_H
#include "ui.h"
#include <cstdint>
extern uint16_t g_rgPlayerPos[5][5][2];
typedef enum tagBATTLEUISTATE {
    kBattleUIWait,
    kBattleUISelectMove,
    kBattleUISelectTargetEnemy,
    kBattleUISelectTargetPlayer,
    kBattleUISelectTargetEnemyAll,
    kBattleUISelectTargetPlayerAll,
} BATTLEUISTATE;

typedef enum tagBATTLEMENUSTATE {
    kBattleMenuMain,
    kBattleMenuMagicSelect,
    kBattleMenuUseItemSelect,
    kBattleMenuThrowItemSelect,
    kBattleMenuMisc,
    kBattleMenuMiscItemSubMenu,
} BATTLEMENUSTATE;

typedef enum tagBATTLEUIACTION {
    kBattleUIActionAttack,
    kBattleUIActionMagic,
    kBattleUIActionCoopMagic,
    kBattleUIActionMisc,
} BATTLEUIACTION;

#define SPRITENUM_BATTLEICON_ATTACK 40
#define SPRITENUM_BATTLEICON_MAGIC 41
#define SPRITENUM_BATTLEICON_COOPMAGIC 42
#define SPRITENUM_BATTLEICON_MISCMENU 43

#define SPRITENUM_BATTLE_ARROW_CURRENTPLAYER 69
#define SPRITENUM_BATTLE_ARROW_CURRENTPLAYER_RED 68

#define SPRITENUM_BATTLE_ARROW_SELECTEDPLAYER 67
#define SPRITENUM_BATTLE_ARROW_SELECTEDPLAYER_RED 66

#define BATTLEUI_LABEL_ITEM 5
// #ifdef SHOW_DATA_IN_BATTLE
#define BATTLEUI_LABEL_DATA PAL_ADDITIONAL_WORD_SECOND
// #endif

#define BATTLEUI_LABEL_ENEMY_STATUS PAL_ADDITIONAL_WORD_SECOND + 1
#define STATUS_LABEL_SORCERYRESISTANCE PAL_ADDITIONAL_WORD_SECOND + 2
#define STATUS_LABEL_POISONRESISTANCE PAL_ADDITIONAL_WORD_SECOND + 3
#define STATUS_LABEL_PHYSICALRESISTANCE PAL_ADDITIONAL_WORD_SECOND + 4
#define STATUS_LABEL_COLLECTVALUE PAL_ADDITIONAL_WORD_SECOND + 5
#define STATUS_LABEL_STEALITEM PAL_ADDITIONAL_WORD_SECOND + 6
#define STATUS_LABEL_ATTACKEQUIVITEM PAL_ADDITIONAL_WORD_SECOND + 7
#define LABEL_NOTHING PAL_ADDITIONAL_WORD_SECOND + 8

#define BATTLEUI_LABEL_DEFEND 58
#define BATTLEUI_LABEL_AUTO 56
#define BATTLEUI_LABEL_INVENTORY 57
#define BATTLEUI_LABEL_FLEE 59
#define BATTLEUI_LABEL_STATUS 60

#define BATTLEUI_LABEL_USEITEM 23
#define BATTLEUI_LABEL_THROWITEM 24

#define TIMEMETER_COLOR_DEFAULT 0x1B
#define TIMEMETER_COLOR_SLOW 0x5B
#define TIMEMETER_COLOR_HASTE 0x2A

#define BATTLEUI_MAX_SHOWNUM 16
typedef struct tagSHOWNUM {
    uint16_t wNum;
    uint32_t pos;
    uint32_t dwTime;
    NUMCOLOR color;
} SHOWNUM;

typedef struct tagBATTLEUI {
    BATTLEUISTATE state;
    BATTLEMENUSTATE MenuState;

    char szMsg[256];           // message to be shown on the screen
    char szNextMsg[256];       // next message to be shown on the screen
    uint32_t dwMsgShowTime;    // the end time of showing the message
    uint16_t wNextMsgDuration; // duration of the next message

    uint16_t wCurPlayerIndex;  // index of the current player
    uint16_t wSelectedAction;  // current selected action
    uint16_t wSelectedIndex;   // current selected index of player or enemy
    uint16_t wPrevEnemyTarget; // previous enemy target

    uint16_t wActionType; // type of action to be performed
    uint16_t wObjectID;   // object ID of the item or magic to use

    bool fAutoAttack; // TRUE if auto attack

    SHOWNUM rgShowNum[BATTLEUI_MAX_SHOWNUM];
} BATTLEUI;
void PAL_PlayerInfoBox(uint32_t pos, uint16_t wPlayerRole, int iTimeMeter, uint8_t bTimeMeterColor, bool fUpdate);
void PAL_BattleUIShowNum(uint16_t wNum, uint32_t pos, NUMCOLOR color);
static void PAL_BattleUIDrawMiscMenu(uint16_t wCurrentItem, bool fConfirmed);
static bool PAL_BattleUIIsActionValid(BATTLEUIACTION ActionType);
static uint16_t PAL_BattleUIMiscItemSubMenuUpdate(void);
static uint16_t PAL_BattleUIMiscMenuUpdate(void);
static uint16_t PAL_BattleUIPickAutoMagic(uint16_t wPlayerRole, uint16_t wRandomRange);
void PAL_BattleUIPlayerReady(uint16_t wPlayerIndex);
void PAL_BattleUIShowText(const char *lpszText, uint16_t wDuration);
static void PAL_BattleUIThrowItem(void) ;
void PAL_New_BattleUIShowData(void);
void PAL_New_EnemyStatus(void);
static void PAL_BattleUIUseItem(void);
static bool PAL_BattleUIIsActionValid(BATTLEUIACTION ActionType);
void PAL_BattleUIUpdate(void);
static void PAL_BattleUIUseItem(void);
#endif // PAL_HARMONY_1_0_UIBATTLE_H
