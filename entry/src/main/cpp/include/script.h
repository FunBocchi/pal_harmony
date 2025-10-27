//
// Created on 2025/10/22.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_SCRIPT_H
#define PAL_HARMONY_1_0_SCRIPT_H
#include "stdint.h"
#include "ending.h"
extern bool g_fScriptSuccess;
uint16_t PAL_RunTriggerScript(uint16_t wScriptEntry, uint16_t wEventObjectID);
uint16_t PAL_RunAutoScript(uint16_t wScriptEntry, uint16_t wEventObjectID);
static uint16_t PAL_InterpretInstruction(uint16_t wScriptEntry, uint16_t wEventObjectID);
static void PAL_AdditionalCredits(void);
static uint16_t PAL_NEW_CheckAndGetLegalPlayerTarget(uint16_t wPlayerRole);
static bool PAL_NPCWalkTo(uint16_t wEventObjectID, int x, int y, int h, int iSpeed);
static uint16_t PAL_NEW_CheckAndGetLegalEnemyTarget(uint16_t wEnemyIndex);
static void  PAL_PartyRideEventObject(uint16_t wEventObjectID, int x, int y, int h, int iSpeed);
#endif // PAL_HARMONY_1_0_SCRIPT_H
