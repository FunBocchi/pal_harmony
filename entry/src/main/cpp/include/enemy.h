//
// Created on 2025/10/24.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_ENEMY_H
#define PAL_HARMONY_1_0_ENEMY_H
#include "battle.h"
#include <cstdint>
uint16_t PAL_New_GetEnemyPhysicalResistance(uint16_t wEnemyIndex) ;
uint16_t PAL_New_GetEnemyPoisonResistance(uint16_t wEnemyIndex);
uint16_t PAL_New_GetEnemySorceryResistance(uint16_t wEnemyIndex);
void PAL_New_DecreaseHPForEnemy(uint16_t wEnemyIndex, int iDamage);
void PAL_New_CurePoisonForEnemyByKind(uint16_t wEnemyIndex, uint16_t wPoisonID);
void PAL_New_CurePoisonForEnemyByLevel(uint16_t wEnemyIndex, uint16_t wMaxLevel);
int PAL_New_GetPoisonIndexForEnemy(uint16_t wEnemyIndex, uint16_t wPoisonID);
void PAL_New_AddPoisonForEnemy(uint16_t wEnemyIndex, uint16_t wPoisonID);
void PAL_New_SortPoisonsForEnemyByLevel(uint16_t wEnemyIndex) ;
uint16_t PAL_New_GetEnemyElementalResistance(uint16_t wEnemyIndex, int iAttrib);
void PAL_New_SetEnemyStatus(uint16_t wEnemyIndex, uint16_t wStatusID, uint16_t wNumRound);
uint16_t PAL_New_GetEnemyAttackStrength(uint16_t wEnemyIndex) ;
uint16_t PAL_New_GetEnemyMagicStrength(uint16_t wEnemyIndex) ;
uint16_t PAL_New_GetEnemyDefense(uint16_t wEnemyIndex) ;
uint16_t PAL_New_GetEnemyDexterity(uint16_t wEnemyIndex);
uint16_t PAL_New_GetEnemyFleeRate(uint16_t wEnemyIndex);
uint32_t PAL_New_EstimateEnemyHealthByLevel(uint16_t wEnemyLevel);
#endif //PAL_HARMONY_1_0_ENEMY_H
