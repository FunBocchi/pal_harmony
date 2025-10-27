//
// Created on 2025/10/13.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_FIGHT_H
#define PAL_HARMONY_1_0_FIGHT_H
#include "global.h"
#include <cstdint>
#include "global.h"
#define PAL_CLASSIC

bool PAL_New_IfPlayerCanMove(uint16_t wPlayerRole);
void PAL_BattleBackupStat(void);
void PAL_BattleCommitAction(bool fRepeat);
static int PAL_BattleEnemySelectTargetIndex(void);
bool PAL_IsPlayerDying(uint16_t wPlayerRole);
void PAL_BattlePlayerCheckReady(void);
int PAL_BattleSelectAutoTarget(void);
void PAL_BattleDelay(uint16_t wDuration, uint16_t wObjectID, bool fUpdateGesture);
void PAL_BattleUpdateFighters(void);
void PAL_BattleStartFrame(void);
bool PAL_BattleDisplayStatChange(void);
static void PAL_BattleShowEnemyMagicAnim(uint16_t wObjectID, short sTarget);
static void PAL_BattleShowPlayerDefMagicAnim(uint16_t wPlayerIndex, uint16_t wObjectID, short sTarget);
void PAL_BattleShowPlayerPreMagicAnim(uint16_t wPlayerIndex, bool fSummon);
static void PAL_BattleShowPlayerSummonMagicAnim(uint16_t wPlayerIndex, uint16_t wObjectID);
static void PAL_BattleShowPlayerUseItemAnim(uint16_t wPlayerIndex, uint16_t wObjectID, short sTarget);
static void PAL_BattleShowPostMagicAnim(void);
void PAL_BattleSimulateMagic(short sTarget, uint16_t wMagicObjectID, uint16_t wBaseDamage, bool fIncludeMagicDamage);
void PAL_New_ApplyMagicDamageToEnemy(short sTarget, uint16_t wBaseDamage, uint16_t wMagicObjectID,
                                     bool fOneDamageAtLeast);
static int PAL_CalcMagicDamage(uint16_t wMagicStrength, uint16_t wDefense, short sElementalResistance[],
                               short sPoisonResistance, uint16_t wMagicID);
static int PAL_CalcBaseDamage(uint16_t wAttackStrength, uint16_t wDefense);
void PAL_BattleStealFromEnemy(uint16_t wTarget, uint16_t wStealRate);
static int PAL_CalcPhysicalAttackDamage(uint16_t wAttackStrength, uint16_t wDefense, uint16_t wAttackResistance);
static uint16_t PAL_GetEnemyActualDexterity(uint16_t wEnemyIndex);
static uint16_t PAL_GetPlayerActualDexterity(uint16_t wPlayerRole);
int PAL_New_GetAliveEnemyNum();
int PAL_New_GetAlivePlayerNum(void);
int PAL_New_GetHealthyPlayerNum(void);
static bool PAL_New_IfEnemyCanEscape(uint16_t wEnemyIndex);
bool PAL_New_IfEnemyCanMove(uint16_t wEnemyIndex);
void PAL_BattleEnemyPerformAction(uint16_t wEnemyIndex);
static void  PAL_BattlePlayerValidateAction(uint16_t wPlayerIndex);
static void PAL_BattlePostActionCheck(bool fCheckPlayers);
void PAL_BattlePlayerPerformAction(uint16_t wPlayerIndex);
#endif // PAL_HARMONY_1_0_FIGHT_H
