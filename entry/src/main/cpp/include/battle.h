//
// Created on 2025/10/20.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_BATTLE_H
#define PAL_HARMONY_1_0_BATTLE_H

#include "global.h"
#include "uibattle.h"
#include <cstdint>
#include "script.h"
#include "sound.h"
#include "scene.h"
#include "input.h"
#include "play.h"
#include "enemy.h"
#define BATTLE_FPS 25
#define BATTLE_FRAME_TIME (1000 / BATTLE_FPS)

#define CHUNKNUM_SPRITEUI 9

#define MENUITEM_COLOR 0x4F
#define MENUITEM_COLOR_INACTIVE 0x1C
#define MENUITEM_COLOR_CONFIRMED 0x2C
#define MENUITEM_COLOR_SELECTED_INACTIVE 0x1F
#define MENUITEM_COLOR_SELECTED_FIRST 0xF9
#define MENUITEM_COLOR_SELECTED_TOTALNUM 6

#define MENUITEM_COLOR_SELECTED                                                                                        \
    (MENUITEM_COLOR_SELECTED_FIRST +                                                                                   \
     SDL_GetTicks() / (600 / MENUITEM_COLOR_SELECTED_TOTALNUM) % MENUITEM_COLOR_SELECTED_TOTALNUM)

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

typedef enum tagBATTLERESULT {
    kBattleResultWon = 3,             // player won the battle
    kBattleResultLost = 1,            // player lost the battle
    kBattleResultEnemyFleed = 0x7FFF, // 敌人逃跑
    kBattleResultFleed = 0xFFFF,      // player fleed from the battle
    kBattleResultTerminated = 0,      // battle terminated with scripts
    kBattleResultOnGoing = 1000,      // the battle is ongoing
    kBattleResultPreBattle = 1001,    // running pre-battle scripts
    kBattleResultPause = 1002,        // battle pause

} BATTLERESULT;

typedef enum tagFIGHTERSTATE {
    kFighterWait, // waiting time
    kFighterCom,  // accepting command
    kFighterAct,  // doing the actual move
} FIGHTERSTATE;

typedef enum tagBATTLEACTIONTYPE {
    kBattleActionPass,       // do nothing						无动作
    kBattleActionDefend,     // defend							防御
    kBattleActionAttack,     // physical attack					物攻
    kBattleActionMagic,      // use magic							使用法术
    kBattleActionCoopMagic,  // use cooperative magic				使用合体法术
    kBattleActionFlee,       // flee from the battle				逃跑
    kBattleActionThrowItem,  // throw item onto enemy				投掷物品
    kBattleActionUseItem,    // use item							使用物品
    kBattleActionAttackMate, // attack teammate (confused only)	攻击队友（疯魔状态下）
} BATTLEACTIONTYPE;

typedef struct tagBATTLEACTION {
    BATTLEACTIONTYPE ActionType;
    uint16_t wActionID;    // item/magic to use
    short sTarget;         // -1 for everyone
    float flRemainingTime; // remaining waiting time before the action start
} BATTLEACTION;

typedef struct tagBATTLEENEMY {
    uint16_t wObjectID;                  // Object ID of this enemy
    ENEMY e;                             // detailed data of this enemy
    uint16_t rgwStatus[kStatusAll];      // status effects
    float flTimeMeter;                   // time-charging meter (0 = empty, 100 = full).
    POISONSTATUS rgPoisons[MAX_POISONS]; // poisons
    unsigned char *lpSprite;
    uint32_t pos;           // current position on the screen
    uint32_t posOriginal;   // original position on the screen
    uint16_t wCurrentFrame; // current frame number
    FIGHTERSTATE state;     // state of this enemy
    bool fTurnStart;
    bool fFirstMoveDone;
    bool fDualMove;
    uint16_t wScriptOnTurnStart; // 战前脚本,一般为战前的对话
    uint16_t wScriptOnBattleEnd; // 战后脚本，例如获得某某物品
    uint16_t wScriptOnReady;     // 战时脚本，一般为敌人的出招脚本
    uint32_t wPrevHP;            // HP value prior to action（改成uint32_t类型了）
    int iColorShift;

    uint32_t dwActualHealth;
    uint32_t dwMaxHealth;
} BATTLEENEMY;

// We only put some data used in battle here; other data can be accessed in the global data.
typedef struct tagBATTLEPLAYER {
    int iColorShift;
    float flTimeMeter; // time-charging meter (0 = empty, 100 = full).
    float flTimeSpeedModifier;
    uint16_t wHidingTime; // remaining hiding time
    unsigned char *lpSprite;
    uint32_t pos;           // current position on the screen
    uint32_t posOriginal;   // original position on the screen
    uint16_t wCurrentFrame; // current frame number
    FIGHTERSTATE state;     // state of this player
    BATTLEACTION action;    // action to perform
    bool fDefending;        // TRUE if player is defending
    uint16_t wPrevHP;       // HP value prior to action
    uint16_t wPrevMP;       // MP value prior to action
#ifndef PAL_CLASSIC
    short sTurnOrder; // turn order
#endif

#ifdef EDIT_EXP_CALCULATION
    uint32_t dwExpGained;
#endif

} BATTLEPLAYER;

typedef struct tagSUMMON {
    unsigned char *lpSprite;
    uint16_t wCurrentFrame;
} SUMMON;

#define MAX_BATTLE_ACTIONS 256
#define MAX_KILLED_ENEMIES 256

#ifdef PAL_CLASSIC

typedef enum tabBATTLEPHASE { kBattlePhaseSelectAction, kBattlePhasePerformAction } BATTLEPHASE;

typedef enum tabACTIONQUEUETYPE {
    kActionQueueTypeEmpty,
    kActionQueueTypeEnemy,
    kActionQueueTypePlayer,
} ACTIONQUEUETYPE;

typedef struct tagACTIONQUEUE {
    bool fIsEmpty;
    bool fIsEnemy;
    uint32_t wDexterity;
    uint16_t wIndex;
} ACTIONQUEUE;

#define MAX_ACTIONQUEUE_ITEMS (MAX_PLAYERS_IN_PARTY + MAX_ENEMIES_IN_TEAM * ENEMY_MAX_MOVE)

#endif

typedef struct tagMENGSHECOUNT {
    uint16_t MaxHP;
    uint16_t MaxMP;
    uint16_t AttackStrength;
    uint16_t MagicStrength;
    uint16_t Defense;
    uint16_t Dexterity;
    uint16_t FleeRate;
} MENGSHECOUNT;

typedef struct tagBATTLE {
    BATTLEPLAYER rgPlayer[MAX_PLAYERS_IN_PARTY];
    BATTLEENEMY rgEnemy[MAX_ENEMIES_IN_TEAM];

    uint16_t wMaxEnemyIndex;

    SDL_Surface *lpSceneBuf;   // 战斗画面的图层，包括角色、敌人
    SDL_Surface *lpBackground; // 战斗中地图画面的图层

    short sBackgroundColorShift;

    unsigned char *lpSummonSprite; // sprite of summoned god
    uint32_t posSummon;
    int iSummonFrame; // current frame of the summoned god

    int iExpGained;  // total experience value gained
    int iCashGained; // total cash gained

    bool fIsBoss;       // TRUE if boss fight
    bool fEnemyCleared; // TRUE if enemies are cleared
    BATTLERESULT BattleResult;

    float flTimeChargingUnit; // the base waiting time unit

    BATTLEUI UI;

    uint8_t *lpEffectSprite;

    bool fEnemyMoving; // TRUE if enemy is moving

    bool fPlayerMoving; // TRUE if player is moving

    int iHidingTime; // Time of hiding

    uint16_t wMovingPlayerIndex; // current moving player index

    uint16_t wMovingEnemyIndex; // new, current moving Enemy index

    int iBlow;

#ifdef PAL_CLASSIC
    BATTLEPHASE Phase;
    ACTIONQUEUE ActionQueue[MAX_ACTIONQUEUE_ITEMS];
    int iCurAction;
    bool fRepeat; // TRUE if player pressed Repeat
    bool fForce;  // TRUE if player pressed Force
    bool fFlee;   // TRUE if player pressed Flee
#endif

#ifdef INCREASE_ATTRIBUTE_AFTER_USE_MENGSHE
    MENGSHECOUNT MSCount_Zhao;
#endif

} BATTLE;

extern BATTLE g_Battle;

void PAL_BattleBackupScene(void);
void PAL_BattleMakeScene(void);
void PAL_BattleEnemyEscape(void);
void PAL_BattleFadeScene(void);
void PAL_BattlePlayerEscape(void);
void PAL_BattleWon(void);
void Pal_New_RecoverAfterBattle(uint16_t wPlayerRole, uint16_t wPercent);
void PAL_New_CheckMengsheAttriIncre(uint16_t wPlayerRole, MENGSHECOUNT msCount);
uint32_t PAL_New_GetMSTotalCount(MENGSHECOUNT msCount);
static void PAL_FreeBattleSprites(void);
static void PAL_LoadBattleBackground(void);
void PAL_LoadBattleSprites(void);
bool PAL_New_IsPlayerUsingMengshe(uint16_t wPlayerRole);
BATTLEENEMY
PAL_New_StrengthenEnemy(BATTLEENEMY be);

static BATTLERESULT PAL_BattleMain(void);
BATTLERESULT
PAL_StartBattle(uint16_t wEnemyTeam, bool fIsBoss);
#endif // PAL_HARMONY_1_0_BATTLE_H
