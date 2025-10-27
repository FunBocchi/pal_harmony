//
// Created on 2025/10/13.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_GLOBAL_H
#define PAL_HARMONY_1_0_GLOBAL_H

// maximum number of players in party
#include "common.h"
#include "fight.h"
#include "palcommon.h"
#include "stdint.h"
#include "text.h"
#include "ui.h"
#include "util.h"
#include <cassert>
#include <cstdint>
#include <rawfile/raw_file.h>


#define MAX_PLAYERS_IN_PARTY 5

// total number of possible player roles
#define MAX_PLAYER_ROLES 6

// totally number of playable player roles
#define MAX_PLAYABLE_PLAYER_ROLES 5

// maximum entries of inventory
#define MAX_INVENTORY 256

// maximum items in a store
#define MAX_STORE_ITEM 9

// total number of magic attributes
#define NUM_MAGIC_ELEMENTAL 5

// maximum number of enemies in a team
#define MAX_ENEMIES_IN_TEAM 5

// maximum number of equipments for a player
#define MAX_PLAYER_EQUIPMENTS 6

// maximum number of magics for a player
#define MAX_PLAYER_MAGICS 32

// maximum number of scenes
#define MAX_SCENES 300

// maximum number of objects
#define MAX_OBJECTS 600

// maximum number of event objects (should be somewhat more than the original,
// as there are some modified versions which has more)
#define MAX_EVENT_OBJECTS 5500

// maximum number of effective poisons to players
#define MAX_POISONS 16

// maximum number of level
#define MAX_LEVELS 99

// 物品的最大数量
#define MAX_ITEM_NUM_IN_INVENTORY 99

// status of characters
typedef enum tagSTATUS {
    kStatusConfused = 0, // attack friends randomly        //				疯魔
    kStatusParalyzed,    // paralyzed										定身
    kStatusSleep,        // not allowed to move								昏睡
    kStatusSilence,      // cannot use magic								咒封
    kStatusPuppet,       // for dead players only, continue attacking		死者继续攻击
    kStatusBravery,      // more power for physical attacks					普通攻击加强
    kStatusProtect,      // more defense value								防御加强
    kStatusHaste,        // faster											身法加强
    kStatusDualAttack,   // dual attack										两次攻击
    kStatusAll
} Play_STATUS;

// #ifndef PAL_CLASSIC
// #define kStatusParalyzed kStatusSleep
// #endif

// body parts of equipments
typedef enum tagBODYPART {
    kBodyPartHead = 0,
    kBodyPartBody,
    kBodyPartShoulder,
    kBodyPartHand,
    kBodyPartFeet,
    kBodyPartWear,
    kBodyPartExtra,
} BODYPART;

// state of event object, used by the sState field of the EVENTOBJECT struct
typedef enum tagOBJECTSTATE {
    kObjStateHidden = 0,
    kObjStateNormal = 1,
    kObjStateBlocker = 2
} OBJECTSTATE,
    *LPOBJECTSTATE;

typedef enum tagTRIGGERMODE {
    kTriggerNone = 0,
    kTriggerSearchNear = 1,
    kTriggerSearchNormal = 2,
    kTriggerSearchFar = 3,
    kTriggerTouchNear = 4,
    kTriggerTouchNormal = 5,
    kTriggerTouchFar = 6,
    kTriggerTouchFarther = 7,
    kTriggerTouchFarthest = 8
} TRIGGERMODE;

typedef struct tagEVENTOBJECT {
    short sVanishTime;         // vanish time (?)
    uint16_t x;                // X coordinate on the map
    uint16_t y;                // Y coordinate on the map
    short sLayer;              // layer value
    uint16_t wTriggerScript;   // Trigger script entry
    uint16_t wAutoScript;      // Auto script entry
    short sState;              // state of this object
    uint16_t wTriggerMode;     // trigger mode
    uint16_t wSpriteNum;       // number of the sprite
    uint16_t nSpriteFrames;    // total number of frames of the sprite
    uint16_t wDirection;       // direction
    uint16_t wCurrentFrameNum; // current frame number
    uint16_t nScriptIdleFrame; // count of idle frames, used by trigger script
    uint16_t wSpritePtrOffset; //

    uint16_t nSpriteFramesAuto;         // total number of frames of the sprite, used by auto script
    uint16_t wScriptIdleFrameCountAuto; // count of idle frames, used by auto script
} EVENTOBJECT, *LPEVENTOBJECT;

typedef struct tagSCENE {
    uint16_t wMapNum;        // number of the map 地图编号
    uint16_t wScriptOnEnter; // when entering this scene, execute script from here 进入此场景时，从此处执行脚本
    uint16_t wScriptOnTeleport; // when teleporting out of this scene, execute script from here
                                // 当从该场景传送出去时，执行此处的脚本
    uint16_t wEventObjectIndex; // event objects in this scene begins from number wEventObjectIndex + 1
                                // 此场景中的事件对象从编号 wEventObjectIndex + 1 开始
} SCENE, *LPSCENE;

// object including system strings, players, items, magics, enemies and poison scripts.

// system strings and players
typedef struct tagOBJECT_PLAYER {
    uint16_t wReserved[2];         // always zero
    uint16_t wScriptOnFriendDeath; // when friends in party dies, execute script from here
    uint16_t wScriptOnDying;       // when dying, execute script from here
} OBJECT_PLAYER;

typedef enum tagITEMFLAG {
    kItemFlagUsable = (1 << 0),
    kItemFlagEquipable = (1 << 1),
    kItemFlagThrowable = (1 << 2),
    kItemFlagConsuming = (1 << 3),
    kItemFlagApplyToAll = (1 << 4),
    kItemFlagSellable = (1 << 5),
    kItemFlagEquipableByPlayerRole_First = (1 << 6)
} ITEMFLAG;

// items
typedef struct tagOBJECT_ITEM {
    uint16_t wBitmap;        // bitmap number in BALL.MKF
    uint16_t wPrice;         // price
    uint16_t wScriptOnUse;   // script executed when using this item
    uint16_t wScriptOnEquip; // script executed when equipping this item
    uint16_t wScriptOnThrow; // script executed when throwing this item to enemy
#ifdef PAL_WIN95
    uint16_t wScriptDesc; // description script
#endif
    uint16_t wFlags; // flags
} OBJECT_ITEM;

typedef enum tagMAGICFLAG {
    kMagicFlagUsableOutsideBattle = (1 << 0),
    kMagicFlagUsableInBattle = (1 << 1),
    kMagicFlagUsableToEnemy = (1 << 3),
    kMagicFlagApplyToAll = (1 << 4),
} MAGICFLAG;

// magics
typedef struct tagOBJECT_MAGIC {
    uint16_t wMagicNumber;     // magic number, according to DATA.MKF #3
    uint16_t wReserved1;       // always zero
    uint16_t wScriptOnSuccess; // when magic succeed, execute script from here
    uint16_t wScriptOnUse;     // when use this magic, execute script from here
#ifdef PAL_WIN95
    uint16_t wScriptDesc; // description script
#endif
    uint16_t wReserved2; // always zero
    uint16_t wFlags;     // flags
} OBJECT_MAGIC;

// enemies
typedef struct tagOBJECT_ENEMY {
    uint16_t wEnemyID; // ID of the enemy, according to DATA.MKF #1.
    // Also indicates the bitmap number in ABC.MKF.
    uint16_t wResistanceToSorcery; // resistance to sorcery and poison (0 min, 10 max)
    uint16_t wScriptOnTurnStart;   // script executed when turn starts
    uint16_t wScriptOnBattleEnd;   // script executed when battle ends
    uint16_t wScriptOnReady;       // script executed when the enemy is ready
} OBJECT_ENEMY;

// poisons (scripts executed in each round)
typedef struct tagOBJECT_POISON {
    uint16_t wPoisonLevel;  // level of the poison
    uint16_t wColor;        // color of avatars
    uint16_t wPlayerScript; // script executed when player has this poison (per round)
    uint16_t wReserved;     // always zero
    uint16_t wEnemyScript;  // script executed when enemy has this poison (per round)
} OBJECT_POISON;

typedef union tagOBJECT {
#ifdef PAL_WIN95
    uint16_t rgwData[7];
#else
    uint16_t rgwData[6];
#endif
    OBJECT_PLAYER player;
    OBJECT_ITEM item;
    OBJECT_MAGIC magic;
    OBJECT_ENEMY enemy;
    OBJECT_POISON poison;
} OBJECT, *LPOBJECT;

typedef struct tagSCRIPTENTRY {
    uint16_t wOperation;    // operation code
    uint16_t rgwOperand[3]; // operands
} SCRIPTENTRY, *LPSCRIPTENTRY;

typedef struct tagINVENTORY {
    uint16_t wItem;        // item object code
    uint16_t nAmount;      // amount of this item
    uint16_t nAmountInUse; // in-use amount of this item
} INVENTORY, *LPINVENTORY;

typedef struct tagSTORE {
    uint16_t rgwItems[MAX_STORE_ITEM];
} STORE, *LPSTORE;

typedef struct tagENEMY {
    uint16_t wIdleFrames;    // total number of frames when idle
    uint16_t wMagicFrames;   // total number of frames when using magics
    uint16_t wAttackFrames;  // total number of frames when doing normal attack
    uint16_t wIdleAnimSpeed; // speed of the animation when idle
    uint16_t wActWaitFrames; //
    uint16_t wYPosOffset;
    uint16_t wAttackSound;                         // sound played when this enemy uses normal attack
    uint16_t wActionSound;                         //
    uint16_t wMagicSound;                          // sound played when this enemy uses magic
    uint16_t wDeathSound;                          // sound played when this enemy dies
    uint16_t wCallSound;                           // sound played when entering the battle
    uint16_t wHealth;                              // total HP of the enemy
    uint16_t wExp;                                 // How many EXPs we'll get for beating this enemy
    uint16_t wCash;                                // how many cashes we'll get for beating this enemy
    uint16_t wLevel;                               // this enemy's level
    uint16_t wMagic;                               // this enemy's magic number
    uint16_t wMagicRate;                           // chance for this enemy to use magic
    uint16_t wAttackEquivItem;                     // equivalence item of this enemy's normal attack
    uint16_t wAttackEquivItemRate;                 // chance for equivalence item
    uint16_t wStealItem;                           // which item we'll get when stealing from this enemy
    uint16_t nStealItem;                           // total amount of the items which can be stolen
    uint16_t wAttackStrength;                      // normal attack strength
    uint16_t wMagicStrength;                       // magical attack strength
    uint16_t wDefense;                             // resistance to all kinds of attacking
    uint16_t wDexterity;                           // dexterity
    uint16_t wFleeRate;                            // chance for successful fleeing
    uint16_t wPoisonResistance;                    // resistance to poison
    uint16_t wElemResistance[NUM_MAGIC_ELEMENTAL]; // resistance to elemental magics
    uint16_t wPhysicalResistance;                  // resistance to physical attack
    uint16_t wDualMove;                            // whether this enemy can do dual move or not
    uint16_t wCollectValue;                        // value for collecting this enemy for items
} ENEMY, *LPENEMY;

typedef struct tagENEMYTEAM {
    uint16_t rgwEnemy[MAX_ENEMIES_IN_TEAM];
} ENEMYTEAM, *LPENEMYTEAM;

typedef uint16_t PLAYERS[MAX_PLAYER_ROLES];

typedef struct tagPLAYERROLES {
    PLAYERS rgwAvatar;            // avatar (shown in status view)
    PLAYERS rgwSpriteNumInBattle; // sprite displayed in battle (in F.MKF)
    PLAYERS rgwSpriteNum;         // sprite displayed in normal scene (in MGO.MKF)
    PLAYERS rgwName;              // name of player class (in uint16_t.DAT)
    PLAYERS rgwAttackAll;         // whether player can attack everyone in a bulk or not
    PLAYERS rgwCanBeyondMaxPara;  // 未知属性 //暂时用来作为是否检查超过最大值的标志位
    PLAYERS rgwLevel;             // level
    PLAYERS rgwMaxHP;             // maximum HP
    PLAYERS rgwMaxMP;             // maximum MP
    PLAYERS rgwHP;                // current HP
    PLAYERS rgwMP;                // current MP
    uint16_t rgwEquipment[MAX_PLAYER_EQUIPMENTS][MAX_PLAYER_ROLES];         // equipments
    PLAYERS rgwAttackStrength;                                              // normal attack strength
    PLAYERS rgwMagicStrength;                                               // magical attack strength
    PLAYERS rgwDefense;                                                     // resistance to all kinds of attacking
    PLAYERS rgwDexterity;                                                   // dexterity
    PLAYERS rgwFleeRate;                                                    // chance of successful fleeing
    PLAYERS rgwPoisonResistance;                                            // resistance to poison
    uint16_t rgwElementalResistance[NUM_MAGIC_ELEMENTAL][MAX_PLAYER_ROLES]; // resistance to elemental magics
    PLAYERS rgwSorceryResistance;                                           // 未知属性 //暂时用来作为巫抗
    PLAYERS rgwPhysicalResistance;                                          // 未知属性 //暂时用来作为物抗
    PLAYERS rgwSorceryStrength;                                             // 未知属性 //暂时用来作为巫攻
    PLAYERS rgwCoveredBy;                                   // who will cover me when I am low of HP or not sane
    uint16_t rgwMagic[MAX_PLAYER_MAGICS][MAX_PLAYER_ROLES]; // magics
    PLAYERS rgwWalkFrames;                                  // walk frame (???)
    PLAYERS rgwCooperativeMagic;                            // cooperative magic
    PLAYERS rgwUnknown5;                                    //
    PLAYERS rgwUnknown6;                                    //
    PLAYERS rgwDeathSound;                                  // sound played when player dies
    PLAYERS rgwAttackSound;                                 // sound played when player attacks
    PLAYERS rgwWeaponSound;                                 // weapon sound (???)
    PLAYERS rgwCriticalSound;                               // sound played when player make critical hits
    PLAYERS rgwMagicSound;                                  // sound played when player is casting a magic
    PLAYERS rgwCoverSound;                                  // sound played when player cover others
    PLAYERS rgwDyingSound;                                  // sound played when player is dying
} PLAYERROLES, *LPPLAYERROLES;

typedef enum tagMAGIC_TYPE {
    kMagicTypeNormal = 0,
    kMagicTypeAttackAll = 1,     // draw the effect on each of the enemies
    kMagicTypeAttackWhole = 2,   // draw the effect on the whole enemy team
    kMagicTypeAttackField = 3,   // draw the effect on the battle field
    kMagicTypeApplyToPlayer = 4, // the magic is used on one player
    kMagicTypeApplyToParty = 5,  // the magic is used on the whole party
    kMagicTypeTrance = 8,        // trance the player
    kMagicTypeSummon = 9,        // summon
} MAGIC_TYPE;

typedef struct tagMAGIC {
    uint16_t wEffect; // effect sprite
    uint16_t wType;   // type of this magic
    uint16_t wXOffset;
    uint16_t wYOffset;
    uint16_t wSummonEffect; // summon effect sprite (in F.MKF)
    uint16_t wSpeed;        // speed of the effect

    uint16_t wKeepEffect; //

    uint16_t wSoundDelay;  // delay of the SFX
    uint16_t wEffectTimes; // total times of effect
    uint16_t wShake;       // shake screen
    uint16_t wWave;        // wave screen

    uint16_t wUnknown; //

    uint16_t wCostMP;     // MP cost
    uint16_t wBaseDamage; // base damage
    uint16_t wElemental;  // elemental (0 = No Elemental, last = poison)
    uint16_t wSound;      // sound played when using this magic
} MAGIC, *LPMAGIC;

typedef struct tagBATTLEFIELD {
    uint16_t wScreenWave;                      // level of screen waving
    short rgsMagicEffect[NUM_MAGIC_ELEMENTAL]; // effect of attributed magics
} BATTLEFIELD, *LPBATTLEFIELD;

// magics learned when level up
typedef struct tagLEVELUPMAGIC {
    uint16_t wLevel; // level reached
    uint16_t wMagic; // magic learned
} LEVELUPMAGIC, *LPLEVELUPMAGIC;

typedef struct tagLEVELUPMAGIC_ALL {
    LEVELUPMAGIC m[MAX_PLAYABLE_PLAYER_ROLES];
} LEVELUPMAGIC_ALL, *LPLEVELUPMAGIC_ALL;

typedef struct tagENEMYPOS {
    struct {
        uint16_t x;
        uint16_t y;
    } pos[MAX_ENEMIES_IN_TEAM][MAX_ENEMIES_IN_TEAM];
} ENEMYPOS, *LPENEMYPOS;

// Exp. points needed for the next level
typedef uint16_t LEVELUPEXP, *LPLEVELUPEXP;

// game data which is available in data files.
typedef struct tagGAMEDATA {
    LPEVENTOBJECT lprgEventObject;
    int nEventObject;

    SCENE rgScene[MAX_SCENES];
    OBJECT rgObject[MAX_OBJECTS];

    LPSCRIPTENTRY lprgScriptEntry;
    int nScriptEntry;

    LPSTORE lprgStore;
    int nStore;

    LPENEMY lprgEnemy;
    int nEnemy;

    LPENEMYTEAM lprgEnemyTeam;
    int nEnemyTeam;

    PLAYERROLES PlayerRoles;

    LPMAGIC lprgMagic;
    int nMagic;

    LPBATTLEFIELD lprgBattleField;
    int nBattleField;

    LPLEVELUPMAGIC_ALL lprgLevelUpMagic;
    int nLevelUpMagic;

    ENEMYPOS EnemyPos;
    LEVELUPEXP rgLevelUpExp[MAX_LEVELS + 1];

    uint16_t rgwBattleEffectIndex[10][2];
} GAMEDATA, *LPGAMEDATA;

typedef struct tagFILES {
    RawFile *fpFBP;  // battlefield background images
    RawFile *fpMGO;  // sprites in scenes
    RawFile *fpBALL; // item bitmaps
    RawFile *fpDATA; // misc data
    RawFile *fpF;    // player sprites during battle
    RawFile *fpFIRE; // fire effect sprites
    RawFile *fpRGM;  // character face bitmaps
    RawFile *fpSSS;  // script data
} FILES, *LPFILES;

// player party
typedef struct tagPARTY {
    uint16_t wPlayerRole; // player role
    short x, y;           // position
    uint16_t wFrame;      // current frame number

    uint16_t wImageOffset; //

} PARTY, *LPPARTY;

// player trail, used for other party members to follow the main party member
typedef struct tagTRAIL {
    uint16_t x, y;       // position
    uint16_t wDirection; // direction
} TRAIL, *LPTRAIL;

typedef struct tagEXPERIENCE {
    uint16_t wExp; // current experience points
    uint16_t wReserved;
    uint16_t wLevel; // current level
    uint16_t wCount;
} EXPERIENCE, *LPEXPERIENCE;

typedef struct tagALLEXPERIENCE {
    EXPERIENCE rgPrimaryExp[MAX_PLAYER_ROLES]; // 主经验
    EXPERIENCE rgHealthExp[MAX_PLAYER_ROLES];  // hp经验，用于增加hp最大值
    EXPERIENCE rgMagicExp[MAX_PLAYER_ROLES];   // mp经验，用于增加mp最大值
    EXPERIENCE rgAttackExp[MAX_PLAYER_ROLES];
    EXPERIENCE rgMagicPowerExp[MAX_PLAYER_ROLES];
    EXPERIENCE rgDefenseExp[MAX_PLAYER_ROLES];
    EXPERIENCE rgDexterityExp[MAX_PLAYER_ROLES];
    EXPERIENCE rgFleeExp[MAX_PLAYER_ROLES];
} ALLEXPERIENCE, *LPALLEXPERIENCE;

typedef enum tagExpType {
    PrimaryExp = 0,
    HealthExp = 1,
    MagicExp,
    AttackExp,
    MagicPowerExp,
    DefenseExp,
    DexterityExp,
    FleeExp = 7,
} ExpType;


typedef struct tagPOISONSTATUS {
    uint16_t wPoisonID;     // kind of the poison
    uint16_t wPoisonScript; // script entry
#ifdef POISON_STATUS_EXPAND
    uint16_t wPoisonIntensity; // 毒的烈度
#endif
} POISONSTATUS, *LPPOISONSTATUS;


typedef struct tagGLOBALVARS {
    FILES f;
    GAMEDATA g;

    uint8_t bCurrentSaveSlot; // current save slot (1-5)
    int iCurMainMenuItem;     // current main menu item number
    int iCurSystemMenuItem;   // current system menu item number
    int iCurInvMenuItem;      // current inventory menu item number
    int iCurPlayingRNG;       // current playing RNG animation
    bool fGameStart;          // TRUE if the has just started
    bool fEnteringScene;      // TRUE if entering a new scene
    bool fNeedToFadeIn;       // TRUE if need to fade in when drawing scene
    bool fInBattle;           // TRUE if in battle
    bool fAutoBattle;         // TRUE if auto-battle

    uint8_t bBattleSpeed; // Battle Speed (1 = Fastest, 5 = Slowest)

    uint16_t wLastUnequippedItem; // last unequipped item

    PLAYERROLES rgEquipmentEffect[MAX_PLAYER_EQUIPMENTS + 1]; // equipment effects
    uint16_t rgPlayerStatus[MAX_PLAYER_ROLES][kStatusAll];    // player status

    uint32_t viewport; // viewport coordination
    uint32_t partyoffset;
    uint16_t wLayer;
    uint16_t wMaxPartyMemberIndex;            // max index of members in party (0 to MAX_PLAYERS_IN_PARTY - 1)
    PARTY rgParty[MAX_PLAYABLE_PLAYER_ROLES]; // player party
    TRAIL rgTrail[MAX_PLAYABLE_PLAYER_ROLES]; // player trail
    uint16_t wPartyDirection;                 // direction of the party
    uint16_t wNumScene;                       // current scene number
    uint16_t wNumPalette;                     // current palette number
    bool fNightPalette;                       // TRUE if use the darker night palette
    uint16_t wNumMusic;                       // current music number
    uint16_t wNumBattleMusic;                 // current music number in battle
    uint16_t wNumBattleField;                 // current battle field number
    uint16_t wCollectValue;                   // value of "collected" items
    uint16_t wScreenWave;                     // level of screen waving
    short sWaveProgression;
    uint16_t wChaseRange;
    uint16_t wChasespeedChangeCycles;
    uint16_t nFollower;

    uint32_t dwCash; // amount of cash

    ALLEXPERIENCE Exp;                                                   // experience status
    POISONSTATUS rgPoisonStatus[MAX_POISONS][MAX_PLAYABLE_PLAYER_ROLES]; // poison status
    INVENTORY rgInventory[MAX_INVENTORY];                                // inventory status

    LPOBJECTDESC lpObjectDesc;

    uint32_t dwFrameNum;

    LPOBJECTNEWMSG lpObjectNewMsg;

    uint8_t bFinishGameTime;


    bool fShowDataInBattle;


} GLOBALVARS, *LPGLOBALVARS;

typedef struct tagSAVEDGAME {
    uint16_t wSavedTimes;            // saved times
    uint16_t wViewportX, wViewportY; // viewport location
    uint16_t nPartyMember;           // number of members in party
    uint16_t wNumScene;              // scene number
    uint16_t wPaletteOffset;
    uint16_t wPartyDirection; // party direction
    uint16_t wNumMusic;       // music number
    uint16_t wNumBattleMusic; // battle music number
    uint16_t wNumBattleField; // battle field number
    uint16_t wScreenWave;     // level of screen waving
    uint16_t wBattleSpeed;    // battle speed
    uint16_t wCollectValue;   // value of "collected" items
    uint16_t wLayer;
    uint16_t wChaseRange;
    uint16_t wChasespeedChangeCycles;
    uint16_t nFollower;


    uint8_t bFinishGameTime; // 未使用地址，用来记录共完成游戏多少次
    uint8_t rgbReserved[5];  // unused

    uint32_t dwCash;                          // amount of cash
    PARTY rgParty[MAX_PLAYABLE_PLAYER_ROLES]; // player party
    TRAIL rgTrail[MAX_PLAYABLE_PLAYER_ROLES]; // player trail
    ALLEXPERIENCE Exp;                        // experience data
    PLAYERROLES PlayerRoles;
    uint8_t rgbReserved2[320];            // poison status // 现在已经弃用
    INVENTORY rgInventory[MAX_INVENTORY]; // inventory status
    SCENE rgScene[MAX_SCENES];
    OBJECT rgObject[MAX_OBJECTS];
    EVENTOBJECT rgEventObject[MAX_EVENT_OBJECTS];
} SAVEDGAME, *LPSAVEDGAME;

extern LPGLOBALVARS gpGlobals;
int PAL_InitGlobals(void);
bool PAL_New_GetTrueByPercentage(int wPercentage);
void PAL_RemoveMagic(uint16_t wPlayerRole, uint16_t wMagic);
void PAL_SetPlayerStatus(uint16_t wPlayerRole, uint16_t wStatusID, uint16_t wNumRound);
void PAL_RemovePlayerStatus(uint16_t wPlayerRole, uint16_t wStatusID);
void PAL_New_RemovePlayerAllStatus(uint16_t wPlayerRole);
void PAL_ClearAllPlayerStatus(void);
void PAL_PlayerLevelUp(uint16_t wPlayerRole, uint16_t wNumLevel);
int PAL_New_GetPlayerIndex(uint16_t wPlayerRole);
uint16_t PAL_New_GetPlayerID(uint16_t wPlayerIndex);
int PAL_New_GetPlayerIndexByHealth(bool fGetLowest);
uint16_t PAL_New_GetLevelUpBaseExp(uint16_t wLevel);
uint32_t PAL_New_GetLevelUpExp(uint16_t wLevel);
bool PAL_AddItemToInventory(uint16_t wObjectID, int iNum);
bool PAL_AddMagic(uint16_t wPlayerRole, uint16_t wMagic);
void PAL_AddPoisonForPlayer(uint16_t wPlayerRole, uint16_t wPoisonID);
int PAL_New_GetPoisonIndexForPlayer(uint16_t wPlayerRole, uint16_t wPoisonID);
static void PAL_ReadGlobalGameData(void);
static void PAL_InitGlobalGameData(void);
static void PAL_LoadDefaultGame(void);
static int PAL_LoadGame(const char *szFileName);
void PAL_InitGameData(int iSaveSlot);
void PAL_SaveGame(const char *szFileName, uint16_t wSavedTimes);
void PAL_CompressInventory(void);
void PAL_CurePoisonByKind(uint16_t wPlayerRole, uint16_t wPoisonID);
void PAL_CurePoisonByLevel(uint16_t wPlayerRole, uint16_t wMaxLevel);
bool PAL_New_IsAnItemInArray(uint16_t item, const uint16_t items[]);
void PAL_FreeGlobals(void);
int PAL_GetItemAmount(uint16_t wItem);
uint16_t PAL_GetPlayerAttackStrength(uint16_t wPlayerRole);
uint16_t PAL_GetPlayerBattleSprite(uint16_t wPlayerRole);
uint16_t PAL_GetPlayerCooperativeMagic(uint16_t wPlayerRole);
uint16_t PAL_GetPlayerDefense(uint16_t wPlayerRole);
uint16_t PAL_GetPlayerDexterity(uint16_t wPlayerRole);
uint16_t PAL_GetPlayerElementalResistance(uint16_t wPlayerRole, int iAttrib);
uint16_t PAL_GetPlayerFleeRate(uint16_t wPlayerRole);
uint16_t PAL_GetPlayerMagicStrength(uint16_t wPlayerRole);
uint16_t PAL_GetPlayerPoisonResistance(uint16_t wPlayerRole);
bool PAL_IncreaseHPMP(uint16_t wPlayerRole, short sHP, short sMP);
bool PAL_IsPlayerPoisonedByLevel(uint16_t wPlayerRole, uint16_t wMinLevel);
uint16_t PAL_New_GetPlayerPhysicalResistance(uint16_t wPlayerRole);
uint16_t PAL_New_GetPlayerSorceryResistance(uint16_t wPlayerRole);
uint16_t PAL_New_GetPlayerSorceryStrength(uint16_t wPlayerRole);
void PAL_New_SortInventory();
void PAL_New_SortPoisonsForPlayerByLevel(uint16_t wPlayerRole);
bool PAL_PlayerCanAttackAll(uint16_t wPlayerRole);
void PAL_RemoveEquipmentEffect(uint16_t wPlayerRole, uint16_t wEquipPart);
void PAL_UpdateEquipments(void);
int PAL_New_GetPlayerIndexByPara(PlayerPara pp, bool fGetLowest);
bool PAL_New_GetTrueByPercentage(uint16_t wPercentage);
static void PAL_BattlePostActionCheck(bool fCheckPlayers);
bool PAL_New_IsPlayerPoisoned(uint16_t wPlayerRole);
static void PAL_MonsterChasePlayer(uint16_t wEventObjectID, uint16_t wSpeed, uint16_t wChaseRange, bool fFloating);
static void PAL_PartyWalkTo(int x, int y, int h, int iSpeed) ;
#endif // PAL_HARMONY_1_0_GLOBAL_H
