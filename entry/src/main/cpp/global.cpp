//
// Created on 2025/10/13.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".
#include "include/global.h"
#include "script.h"
#include "text.h"
#include <cstdint>

#define DO_BYTESWAP(buf, size)                                                                                         \
    for (i = 0; i < (size) / 2; i++) {                                                                                 \
        ((uint16_t *)(buf))[i] = SWAP16(((uint16_t *)(buf))[i]);                                                       \
    }

#define LOAD_DATA(buf, size, chunknum, fp)                                                                             \
    {                                                                                                                  \
        PAL_MKFReadChunk((unsigned char *)(buf), (size), (chunknum), (fp));                                            \
        DO_BYTESWAP(buf, size);                                                                                        \
    }

// 复活后不解除的毒的ID，0x0233是寿葫芦毒，0x0245是忘剑五诀
const uint16_t ExcludePoisonIDAfterRevive[] = {0x0233, 0x0245};

LPGLOBALVARS gpGlobals = NULL;


/*++
Purpose:根据百分比返回真值
Parameters:	[IN]  wPercentage - 百分数
Return value:有（输入%）的可能返回真值，其余返回假
--*/
bool PAL_New_GetTrueByPercentage(int wPercentage) {
    if (RandomLong(0, 99) < wPercentage) {
        return true;
    } else {
        return false;
    }
}

/*++
目的：初始化全局数据。
参数：无。
返回值：0=成功，-1=错误。
--*/
int PAL_InitGlobals(void) {
    if (gpGlobals == NULL) {
        gpGlobals = (LPGLOBALVARS)calloc(1, sizeof(GLOBALVARS));
        if (gpGlobals == NULL) {
            return -1;
        }
    }

    //
    // Open files
    //
    gpGlobals->f.fpFBP = UTIL_OpenRequiredFile("FBP.MKF");
    gpGlobals->f.fpMGO = UTIL_OpenRequiredFile("MGO.MKF");
    gpGlobals->f.fpBALL = UTIL_OpenRequiredFile("BALL.MKF");
    gpGlobals->f.fpDATA = UTIL_OpenRequiredFile("DATA.MKF");
    gpGlobals->f.fpF = UTIL_OpenRequiredFile("F.MKF");
    gpGlobals->f.fpFIRE = UTIL_OpenRequiredFile("FIRE.MKF");
    gpGlobals->f.fpRGM = UTIL_OpenRequiredFile("RGM.MKF");
    gpGlobals->f.fpSSS = UTIL_OpenRequiredFile("SSS.MKF");

    gpGlobals->lpObjectDesc = PAL_LoadObjectDesc("desc.dat");

    gpGlobals->bCurrentSaveSlot = 1;

    return 0;
}

/*++
目的：
为玩家移除魔法。
参数：
[IN]wPlayerRole-玩家角色ID。
[IN]wMagic-魔术的对象ID。
返回值：
没有。
--*/
void PAL_RemoveMagic(uint16_t wPlayerRole, uint16_t wMagic) {
    int i;

    for (i = 0; i < MAX_PLAYER_MAGICS; i++) {
        if (gpGlobals->g.PlayerRoles.rgwMagic[i][wPlayerRole] == wMagic) {
            gpGlobals->g.PlayerRoles.rgwMagic[i][wPlayerRole] = 0;
            break;
        }
    }
}

/*++
目的：
为玩家设置一种状态。
参数：
[IN]wPlayerRole-玩家ID。
[IN]wStatusID-要设置的状态。
[IN]wNumRound-状态的有效轮次。
返回值：
没有。
--*/
void PAL_SetPlayerStatus(uint16_t wPlayerRole, uint16_t wStatusID, uint16_t wNumRound) {


    switch (wStatusID) {
    case kStatusConfused:
    case kStatusSleep:
    case kStatusSilence:
    case kStatusParalyzed:

        //
        // for "bad" statuses, don't set the status when we already have it
        //
        if (gpGlobals->g.PlayerRoles.rgwHP[wPlayerRole] != 0 &&
            gpGlobals->rgPlayerStatus[wPlayerRole][wStatusID] == 0) {
            gpGlobals->rgPlayerStatus[wPlayerRole][wStatusID] = wNumRound;
        }
        break;

    case kStatusPuppet:
        //
        // only allow dead players for "puppet" status
        //
        if (gpGlobals->g.PlayerRoles.rgwHP[wPlayerRole] == 0 &&
            gpGlobals->rgPlayerStatus[wPlayerRole][wStatusID] < wNumRound) {
            gpGlobals->rgPlayerStatus[wPlayerRole][wStatusID] = wNumRound;
        }
        break;

    case kStatusBravery:
    case kStatusProtect:
    case kStatusDualAttack:
    case kStatusHaste:
        //
        // for "good" statuses, reset the status if the status to be set lasts longer
        //
        if (gpGlobals->g.PlayerRoles.rgwHP[wPlayerRole] != 0 &&
            gpGlobals->rgPlayerStatus[wPlayerRole][wStatusID] < wNumRound) {
            gpGlobals->rgPlayerStatus[wPlayerRole][wStatusID] = wNumRound;
        } else if (gpGlobals->g.PlayerRoles.rgwHP[wPlayerRole] == 0 &&
                   gpGlobals->rgPlayerStatus[wPlayerRole][kStatusPuppet] != 0 &&
                   gpGlobals->rgPlayerStatus[wPlayerRole][wStatusID] < wNumRound) {
            if (wStatusID == kStatusBravery || wStatusID == kStatusDualAttack) {
                gpGlobals->rgPlayerStatus[wPlayerRole][wStatusID] = wNumRound;
            }
        }
        break;

    default:
        assert(false);
        break;
    }
}

/*++
  Purpose:    Remove one of the status for player.
  对角色解除某一个状态
  Parameters:	[IN]  wPlayerRole - the player ID.
  [IN]  wStatusID - the status to be set.
  Return value:    None.
  --*/
void PAL_RemovePlayerStatus(uint16_t wPlayerRole, uint16_t wStatusID) {
    //
    // Don't remove effects of equipments
    //
    if (gpGlobals->rgPlayerStatus[wPlayerRole][wStatusID] <= 999) {
        gpGlobals->rgPlayerStatus[wPlayerRole][wStatusID] = 0;
    }
}

void PAL_New_RemovePlayerAllStatus(uint16_t wPlayerRole) {
    int x;
    for (x = 0; x < kStatusAll; x++) {
        PAL_RemovePlayerStatus(wPlayerRole, x);
    }
}

/*++
  Purpose:    Clear all player status.
  清除所有角色的状态
  Parameters:    None.
  Return value:    None.
  --*/
void PAL_ClearAllPlayerStatus(void) {
    int i, j;

    for (i = 0; i < MAX_PLAYER_ROLES; i++) {
        for (j = 0; j < kStatusAll; j++) {
            //
            // Don't remove effects of equipments
            //
            if (gpGlobals->rgPlayerStatus[i][j] <= 999) {
                gpGlobals->rgPlayerStatus[i][j] = 0;
            }
        }
    }
}
/*++
目的：
将玩家的等级提高wLevels。
参数：
[IN]wPlayerRole-玩家角色ID。
[IN]wNumLevel-要增加的级别数。
返回值：
没有。
--*/
void PAL_PlayerLevelUp(uint16_t wPlayerRole, uint16_t wNumLevel) {
    uint16_t i;

    // Add the level
    gpGlobals->g.PlayerRoles.rgwLevel[wPlayerRole] += wNumLevel;
    if (gpGlobals->g.PlayerRoles.rgwLevel[wPlayerRole] > MAX_LEVELS
#ifdef CAN_BEYOND_MAX_PARAMETER_SOMETIMES
        && gpGlobals->g.PlayerRoles.rgwCanBeyondMaxPara[wPlayerRole] == 0
#endif
    ) {
        gpGlobals->g.PlayerRoles.rgwLevel[wPlayerRole] = MAX_LEVELS;
    }

    for (i = 0; i < wNumLevel; i++) {
        //
        // Increase player's stats
        //
        gpGlobals->g.PlayerRoles.rgwMaxHP[wPlayerRole] += 10 + RandomLong(0, 4);
        gpGlobals->g.PlayerRoles.rgwMaxMP[wPlayerRole] += 6 + RandomLong(0, 6);
        gpGlobals->g.PlayerRoles.rgwAttackStrength[wPlayerRole] += 4 + RandomLong(0, 1);
        gpGlobals->g.PlayerRoles.rgwMagicStrength[wPlayerRole] += 4 + RandomLong(0, 1);
        gpGlobals->g.PlayerRoles.rgwDefense[wPlayerRole] += 2 + RandomLong(0, 1);
        gpGlobals->g.PlayerRoles.rgwDexterity[wPlayerRole] += 2 + RandomLong(0, 1);
        gpGlobals->g.PlayerRoles.rgwFleeRate[wPlayerRole] += 2;
    }

#ifdef CAN_BEYOND_MAX_PARAMETER_SOMETIMES
    if (gpGlobals->g.PlayerRoles.rgwCanBeyondMaxPara[wPlayerRole] == 0) {
#endif

#define STAT_LIMIT(t)                                                                                                  \
    {                                                                                                                  \
        if ((t) > MAX_PARAMETER)                                                                                       \
            (t) = MAX_PARAMETER;                                                                                       \
    }
        STAT_LIMIT(gpGlobals->g.PlayerRoles.rgwMaxHP[wPlayerRole]);
        STAT_LIMIT(gpGlobals->g.PlayerRoles.rgwMaxMP[wPlayerRole]);
        STAT_LIMIT(gpGlobals->g.PlayerRoles.rgwAttackStrength[wPlayerRole]);
        STAT_LIMIT(gpGlobals->g.PlayerRoles.rgwMagicStrength[wPlayerRole]);
        STAT_LIMIT(gpGlobals->g.PlayerRoles.rgwDefense[wPlayerRole]);
        STAT_LIMIT(gpGlobals->g.PlayerRoles.rgwDexterity[wPlayerRole]);
        STAT_LIMIT(gpGlobals->g.PlayerRoles.rgwFleeRate[wPlayerRole]);
#undef STAT_LIMIT

#ifdef CAN_BEYOND_MAX_PARAMETER_SOMETIMES
    }
#endif


    //
    // Reset experience points to zero
    //
    gpGlobals->Exp.rgPrimaryExp[wPlayerRole].wExp = 0;
    gpGlobals->Exp.rgPrimaryExp[wPlayerRole].wLevel = gpGlobals->g.PlayerRoles.rgwLevel[wPlayerRole];
}

/*++
Purpose:穿越回去，除了主角的各项属性，其余的都恢复到最初的数据
--*/
#ifdef FINISH_GAME_MORE_ONE_TIME
void PAL_New_GoBackAndLoadDefaultGame(void) {
    GAMEDATA *p = &gpGlobals->g;
    uint32_t i;
    PLAYERROLES playerRoles;

    memset(&playerRoles, 0, sizeof(playerRoles));
    //
    // Load the default data from the game data files.
    //
    LOAD_DATA(p->lprgEventObject, p->nEventObject * sizeof(EVENTOBJECT), 0, gpGlobals->f.fpSSS);
    PAL_MKFReadChunk((unsigned char *)(p->rgScene), sizeof(p->rgScene), 1, gpGlobals->f.fpSSS);
    DO_BYTESWAP(p->rgScene, sizeof(p->rgScene));
    PAL_MKFReadChunk((unsigned char *)(p->rgObject), sizeof(p->rgObject), 2, gpGlobals->f.fpSSS);
    DO_BYTESWAP(p->rgObject, sizeof(p->rgObject));

    PAL_MKFReadChunk((unsigned char *)(&playerRoles), sizeof(PLAYERROLES), 3, gpGlobals->f.fpDATA);
    DO_BYTESWAP(&(playerRoles), sizeof(PLAYERROLES));

    // Set some other default data.
    gpGlobals->wNumMusic = 0;
    gpGlobals->wNumPalette = 0;
    gpGlobals->wNumScene = 1;
    gpGlobals->fNightPalette = false;
    gpGlobals->wMaxPartyMemberIndex = 0;
    gpGlobals->viewport = PAL_XY(0, 0);
    gpGlobals->wLayer = 0;
    gpGlobals->wChaseRange = 1;

#ifndef PAL_CLASSIC
    gpGlobals->bBattleSpeed = 2;
#endif

    gpGlobals->bFinishGameTime++;

    memset(gpGlobals->rgPoisonStatus, 0, sizeof(gpGlobals->rgPoisonStatus));
    memset(gpGlobals->rgParty, 0, sizeof(gpGlobals->rgParty));
    memset(gpGlobals->rgTrail, 0, sizeof(gpGlobals->rgTrail));
    // memset(&(gpGlobals->Exp), 0, sizeof(gpGlobals->Exp));

    for (i = 0; i < MAX_PLAYER_ROLES; i++) {
        gpGlobals->Exp.rgPrimaryExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgHealthExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgMagicExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgAttackExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgMagicPowerExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgDefenseExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgDexterityExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgFleeExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
    }

#ifdef FINISH_GAME_MORE_ONE_TIME

#ifdef CAN_BEYOND_MAX_PARAMETER_SOMETIMES
    gpGlobals->g.PlayerRoles.rgwCanBeyondMaxPara[RoleID_GaiLuoJiao] = 1;
    gpGlobals->g.PlayerRoles.rgwCanBeyondMaxPara[RoleID_WuHou] = 1;
#endif

    switch (gpGlobals->bFinishGameTime) {
    case 0:
    case 1: {
        gpGlobals->dwCash = 0;
        gpGlobals->wCollectValue = 0;
        memset(gpGlobals->rgInventory, 0, sizeof(gpGlobals->rgInventory));
        // 此处还应去除每个人的绝技，例如酒神、剑灭、梦蛇、满天花雨、无心咒等
        // 还原佩戴的物品
        for (i = 0; i < MAX_PLAYER_ROLES; i++) {
            gpGlobals->g.PlayerRoles.rgwEquipment[kBodyPartWear][i] = playerRoles.rgwEquipment[kBodyPartWear][i];
        }
#ifdef CAN_BEYOND_MAX_PARAMETER_SOMETIMES
        gpGlobals->g.PlayerRoles.rgwCanBeyondMaxPara[RoleID_LinYueRu] = 1;
        gpGlobals->g.PlayerRoles.rgwCanBeyondMaxPara[RoleID_ANu] = 1;
#endif
        break;
    }

    default: {
#ifdef CAN_BEYOND_MAX_PARAMETER_SOMETIMES
        gpGlobals->g.PlayerRoles.rgwCanBeyondMaxPara[RoleID_LiXiaoYao] = 1;
        gpGlobals->g.PlayerRoles.rgwCanBeyondMaxPara[RoleID_ZhaoLingEr] = 1;
        gpGlobals->g.PlayerRoles.rgwCanBeyondMaxPara[RoleID_LinYueRu] = 1;
        gpGlobals->g.PlayerRoles.rgwCanBeyondMaxPara[RoleID_ANu] = 1;
#endif
        break;
    }
    }
#endif

    PAL_PlayerLevelUp(RoleID_ZhaoLingEr, 4);
    PAL_PlayerLevelUp(RoleID_LinYueRu, 6);
    PAL_PlayerLevelUp(RoleID_ANu, 45);
    PAL_PlayerLevelUp(RoleID_WuHou, 80);
    PAL_PlayerLevelUp(RoleID_GaiLuoJiao, 80);

    for (i = 0; i < MAX_PLAYER_ROLES; i++) {
        gpGlobals->g.PlayerRoles.rgwAvatar[i] = playerRoles.rgwAvatar[i];
        gpGlobals->g.PlayerRoles.rgwSpriteNumInBattle[i] = playerRoles.rgwSpriteNumInBattle[i];
        gpGlobals->g.PlayerRoles.rgwSpriteNum[i] = playerRoles.rgwSpriteNum[i];
        gpGlobals->g.PlayerRoles.rgwWalkFrames[i] = playerRoles.rgwWalkFrames[i];
        gpGlobals->g.PlayerRoles.rgwHP[i] = gpGlobals->g.PlayerRoles.rgwMaxHP[i];
        gpGlobals->g.PlayerRoles.rgwMP[i] = gpGlobals->g.PlayerRoles.rgwMaxMP[i];
    }

    gpGlobals->fEnteringScene = true;
}
#endif
int PAL_New_GetPlayerIndex(uint16_t wPlayerRole) {
    int i;

    for (i = 0; i <= gpGlobals->wMaxPartyMemberIndex; i++) {
        if (wPlayerRole == gpGlobals->rgParty[i].wPlayerRole) {
            break;
        }
    }

    if (i > gpGlobals->wMaxPartyMemberIndex) {
        return -1; // 没有找到
    } else {
        return i;
    }
}


uint16_t PAL_New_GetPlayerID(uint16_t wPlayerIndex) {
    if (wPlayerIndex > MAX_PLAYERS_IN_PARTY) {
        return 0xFFFF;
    } else {
        return gpGlobals->rgParty[wPlayerIndex].wPlayerRole;
    }
}


// fGetLowest为真找属性最低的角色序号，bLow为假找属性最高的角色序号，
int PAL_New_GetPlayerIndexByPara(PlayerPara pp, bool fGetLowest) {
    uint16_t *p = (uint16_t *)(&gpGlobals->g.PlayerRoles);
    uint16_t *p1[MAX_PLAYER_EQUIPMENTS + 1] = {
        (uint16_t *)(&gpGlobals->rgEquipmentEffect[0]), (uint16_t *)(&gpGlobals->rgEquipmentEffect[1]),
        (uint16_t *)(&gpGlobals->rgEquipmentEffect[2]), (uint16_t *)(&gpGlobals->rgEquipmentEffect[3]),
        (uint16_t *)(&gpGlobals->rgEquipmentEffect[4]), (uint16_t *)(&gpGlobals->rgEquipmentEffect[5]),
        (uint16_t *)(&gpGlobals->rgEquipmentEffect[6]),
    };
    int i, j, max, maxIndex, min, minIndex, cur;
    uint16_t w = 0;

    w = gpGlobals->rgParty[0].wPlayerRole;
    cur = p[pp * MAX_PLAYER_ROLES + w];
    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        cur += p1[i][pp * MAX_PLAYER_ROLES + w];
    }
    min = cur;
    minIndex = 0;
    max = cur;
    maxIndex = 0;

    for (i = 0; i <= gpGlobals->wMaxPartyMemberIndex; i++) {
        w = gpGlobals->rgParty[i].wPlayerRole;
        cur = p[pp * MAX_PLAYER_ROLES + w];
        for (j = 0; j <= MAX_PLAYER_EQUIPMENTS; j++) {
            cur += p1[j][pp * MAX_PLAYER_ROLES + w];
        }

        if (max < cur) {
            max = cur;
            maxIndex = i;
        }
        if (min > cur) {
            min = cur;
            minIndex = i;
        }
    }

    if (fGetLowest == true) {
        return minIndex;
    } else {
        return maxIndex;
    }
}
/*++
功能：    选中生命值最低（高）的角色.
参数：    fLow为真是选择最低，反之选择最高.
返回值：   目标序号.
--*/
int PAL_New_GetPlayerIndexByHealth(bool fGetLowest) {
    int i;
    int maxHP = 0;
    int maxHPIndex = 0;
    int minHP = 0;
    int minHPIndex = 0;
    int curHP = 0;
    uint16_t w = 0;

    for (i = 0; i <= gpGlobals->wMaxPartyMemberIndex; i++) {
        w = gpGlobals->rgParty[i].wPlayerRole;
        curHP = gpGlobals->g.PlayerRoles.rgwHP[w];

        if (curHP != 0) {
            minHP = curHP;
            minHPIndex = i;
            maxHP = curHP;
            maxHPIndex = i;
            break;
        }
    }

    for (i = 0; i <= gpGlobals->wMaxPartyMemberIndex; i++) {
        w = gpGlobals->rgParty[i].wPlayerRole;
        curHP = gpGlobals->g.PlayerRoles.rgwHP[w];
        if (curHP == 0) {
            continue;
        }
        if (maxHP < curHP && PAL_New_IfPlayerCanMove(w)) {
            maxHP = curHP;
            maxHPIndex = i;
        }
        if (minHP > curHP) {
            minHP = curHP;
            minHPIndex = i;
        }
    }

    if (fGetLowest == true) {
        return minHPIndex;
    } else {
        return maxHPIndex;
    }
}


uint16_t PAL_New_GetLevelUpBaseExp(uint16_t wLevel) {
    uint16_t wExp = 0;

    if (wLevel < 52) {
        wExp = 25 * wLevel * (wLevel - 1) / 2 + 15;
    } else {
        wExp = 32000;
    }
    return wExp;
}

uint32_t PAL_New_GetLevelUpExp(uint16_t wLevel) {
    uint16_t wTimes = wLevel / 100;
    uint16_t wRemainLevel = wLevel % 100;
    uint32_t dwExp = wTimes * PAL_New_GetLevelUpBaseExp(100) + PAL_New_GetLevelUpBaseExp(wRemainLevel);
    return min(dwExp, 99999);
}

/*++
用途：在库存中添加或删除指定类型的项目。
参数：[IN]wObjectID-项目的对象编号。
[IN]iNum-要添加（正值）或删除（负值）的数字。
返回值：如果成功，则返回true；如果失败，则返回false。
--*/
bool PAL_AddItemToInventory(uint16_t wObjectID, int iNum) {
    int index;
    bool fFound;


    if (wObjectID == 0) {
        return false;
    }

    if (iNum == 0) {
        iNum = 1;
    }

    index = 0;
    fFound = false;

    //
    // Search for the specified item in the inventory
    //
    while (index < MAX_INVENTORY) {
        if (gpGlobals->rgInventory[index].wItem == wObjectID) {
            fFound = true;
            break;
        } else if (gpGlobals->rgInventory[index].wItem == 0) {
            break;
        }
        index++;
    }

    if (iNum > 0) {
        //
        // Add item
        //
        if (index >= MAX_INVENTORY) {
            //
            // inventory is full. cannot add item
            //
            return false;
        }

        if (fFound) {
            gpGlobals->rgInventory[index].nAmount += iNum;
            if (gpGlobals->rgInventory[index].nAmount > MAX_ITEM_NUM_IN_INVENTORY) {
                //
                // Maximum number is 99
                //
                gpGlobals->rgInventory[index].nAmount = MAX_ITEM_NUM_IN_INVENTORY;
            }
        } else {
            gpGlobals->rgInventory[index].wItem = wObjectID;
            if (iNum > MAX_ITEM_NUM_IN_INVENTORY) {
                iNum = MAX_ITEM_NUM_IN_INVENTORY;
            }
            gpGlobals->rgInventory[index].nAmount = iNum;
        }

        return true;
    } else {
        //
        // Remove item
        //
        if (fFound) {
            iNum *= -1;
            if (gpGlobals->rgInventory[index].nAmount < iNum) {
                //
                // This item has been run out
                //
                gpGlobals->rgInventory[index].nAmount = 0;
                return false;
            }

            gpGlobals->rgInventory[index].nAmount -= iNum;
            return true;
        }

        return false;
    }
}

/*++
目的：
为玩家添加魔法。
参数：
[IN]wPlayerRole-玩家角色ID。
[IN]wMagic-魔术的对象ID。
返回值：
如果成功，则为TRUE；如果失败，则为FALSE。
--*/
bool PAL_AddMagic(uint16_t wPlayerRole, uint16_t wMagic) {
    int i;

    for (i = 0; i < MAX_PLAYER_MAGICS; i++) {
        if (gpGlobals->g.PlayerRoles.rgwMagic[i][wPlayerRole] == wMagic) {
            //
            // already have this magic
            //
            return false;
        }
    }

    for (i = 0; i < MAX_PLAYER_MAGICS; i++) {
        if (gpGlobals->g.PlayerRoles.rgwMagic[i][wPlayerRole] == 0) {
            break;
        }
    }

    if (i >= MAX_PLAYER_MAGICS) {
        //
        // Not enough slots
        //
        return false;
    }

    gpGlobals->g.PlayerRoles.rgwMagic[i][wPlayerRole] = wMagic;
    return true;
}

/*++
  Purpose:    Add the specified poison to the player.
  对我方角色增加指定的毒
  Parameters:    [IN]  wPlayerRole - the player role ID.
  [IN]  wPoisonID - the poison to be added.
  角色id，毒的id
  Return value:    None.
  注：不可以在该函数内进行毒排序，会造成脚本执行混乱
  --*/
void PAL_AddPoisonForPlayer(uint16_t wPlayerRole, uint16_t wPoisonID) {
    int i, index, iPoisonIndex;
    uint16_t w;

    index = PAL_New_GetPlayerIndex(wPlayerRole);
    uint16_t wPoisonLevel = gpGlobals->g.rgObject[wPoisonID].poison.wPoisonLevel;

    if (index == -1 || gpGlobals->g.PlayerRoles.rgwHP[wPlayerRole] == 0) {
        return;
    }

    iPoisonIndex = PAL_New_GetPoisonIndexForPlayer(wPlayerRole, wPoisonID);
    if (iPoisonIndex != -1) {
        // already poisoned
#ifdef POISON_STATUS_EXPAND // 增加毒的烈度
        int iSuccessRate = 100;
        iSuccessRate -= wPoisonLevel * 20;
        iSuccessRate = max(iSuccessRate, 0);
        // iSuccessRate *= (100 - PAL_GetPlayerPoisonResistance(wPlayerRole)) / 100.0;
        if (PAL_New_GetTrueByPercentage(iSuccessRate)) {
            gpGlobals->rgPoisonStatus[iPoisonIndex][index].wPoisonIntensity++;
        }
        switch (wPoisonLevel) {
        case 0:
        case 1:
            gpGlobals->rgPoisonStatus[iPoisonIndex][index].wPoisonIntensity =
                min(gpGlobals->rgPoisonStatus[iPoisonIndex][index].wPoisonIntensity, 3);
            break;

        case 2:
            gpGlobals->rgPoisonStatus[iPoisonIndex][index].wPoisonIntensity =
                min(gpGlobals->rgPoisonStatus[iPoisonIndex][index].wPoisonIntensity, 2);
            break;

        case 3:
            gpGlobals->rgPoisonStatus[iPoisonIndex][index].wPoisonIntensity =
                min(gpGlobals->rgPoisonStatus[iPoisonIndex][index].wPoisonIntensity, 1);
        default:
            gpGlobals->rgPoisonStatus[iPoisonIndex][index].wPoisonIntensity = 0;
            break;
        }
#endif
        return;
    }

    for (i = 0; i < MAX_POISONS; i++) {
        w = gpGlobals->rgPoisonStatus[i][index].wPoisonID;
        if (w == wPoisonID) { // already poisoned
            return;
        } else if (w == 0) {
            break;
        }
    }

    i = min(i, MAX_POISONS - 1);
    gpGlobals->rgPoisonStatus[i][index].wPoisonID = wPoisonID;
    gpGlobals->rgPoisonStatus[i][index].wPoisonScript = gpGlobals->g.rgObject[wPoisonID].poison.wPlayerScript;

#ifdef POISON_STATUS_EXPAND // 增加毒的烈度
#ifdef FINISH_GAME_MORE_ONE_TIME
    if (wPoisonLevel < 3) {
        gpGlobals->rgPoisonStatus[i][index].wPoisonIntensity = gpGlobals->bFinishGameTime;
    }
#endif
#endif
}
/*++
  Purpose:    Check if the player is poisoned by the specified poison.

  Parameters:		[IN]  wPlayerRole - the player role ID.
  [IN]  wPoisonID - the poison to be checked.

  Return value:		如果没有中这种毒，返回-1；
  如果中毒，则返回该毒在该角色的rgPoisonStatus的位置序号
  --*/
int PAL_New_GetPoisonIndexForPlayer(uint16_t wPlayerRole, uint16_t wPoisonID) {
    int i, index;

    index = PAL_New_GetPlayerIndex(wPlayerRole);
    if (index == -1) {
        return -1;
    }

    for (i = 0; i < MAX_POISONS; i++) {
        if (gpGlobals->rgPoisonStatus[i][index].wPoisonID == wPoisonID) {
            return i;
        }
    }
    return -1;
}

/*++
目的：从数据文件中读取全局游戏数据。
参数：无。
返回值：无。
--*/
static void PAL_ReadGlobalGameData(void) {
    const GAMEDATA *p = &gpGlobals->g;
    unsigned int i;

    LOAD_DATA(p->lprgScriptEntry, p->nScriptEntry * sizeof(SCRIPTENTRY), 4, gpGlobals->f.fpSSS);

    LOAD_DATA(p->lprgStore, p->nStore * sizeof(STORE), 0, gpGlobals->f.fpDATA);
    LOAD_DATA(p->lprgEnemy, p->nEnemy * sizeof(ENEMY), 1, gpGlobals->f.fpDATA);
    LOAD_DATA(p->lprgEnemyTeam, p->nEnemyTeam * sizeof(ENEMYTEAM), 2, gpGlobals->f.fpDATA);
    LOAD_DATA(p->lprgMagic, p->nMagic * sizeof(MAGIC), 4, gpGlobals->f.fpDATA);
    LOAD_DATA(p->lprgBattleField, p->nBattleField * sizeof(BATTLEFIELD), 5, gpGlobals->f.fpDATA);
    LOAD_DATA(p->lprgLevelUpMagic, p->nLevelUpMagic * sizeof(LEVELUPMAGIC_ALL), 6, gpGlobals->f.fpDATA);
    LOAD_DATA(p->rgwBattleEffectIndex, sizeof(p->rgwBattleEffectIndex), 11, gpGlobals->f.fpDATA);
    PAL_MKFReadChunk((uint8_t *)&(p->EnemyPos), sizeof(p->EnemyPos), 13, gpGlobals->f.fpDATA);
    DO_BYTESWAP(&(p->EnemyPos), sizeof(p->EnemyPos));
    PAL_MKFReadChunk((uint8_t *)(p->rgLevelUpExp), sizeof(p->rgLevelUpExp), 14, gpGlobals->f.fpDATA);
    DO_BYTESWAP(p->rgLevelUpExp, sizeof(p->rgLevelUpExp));
}

/*++
目的：
初始化全局游戏数据。
参数：
没有。
返回值：
没有。
--*/
static void PAL_InitGlobalGameData(void) {
    int len;

#define PAL_DOALLOCATE(fp, num, type, lptype, ptr, n)                                                                  \
    {                                                                                                                  \
        len = PAL_MKFGetChunkSize(num, fp);                                                                            \
        ptr = (lptype)malloc(len);                                                                                     \
        n = len / sizeof(type);                                                                                        \
        if (ptr == NULL) {                                                                                             \
            SAMPLE_LOGE("PAL_InitGlobalGameData(): Memory allocation error!");                                         \
        }                                                                                                              \
    }

    //
    // If the memory has not been allocated, allocate first.
    //
    if (gpGlobals->g.lprgEventObject == NULL) {
        PAL_DOALLOCATE(gpGlobals->f.fpSSS, 0, EVENTOBJECT, LPEVENTOBJECT, gpGlobals->g.lprgEventObject,
                       gpGlobals->g.nEventObject);

        PAL_DOALLOCATE(gpGlobals->f.fpSSS, 4, SCRIPTENTRY, LPSCRIPTENTRY, gpGlobals->g.lprgScriptEntry,
                       gpGlobals->g.nScriptEntry);

        PAL_DOALLOCATE(gpGlobals->f.fpDATA, 0, STORE, LPSTORE, gpGlobals->g.lprgStore, gpGlobals->g.nStore);

        PAL_DOALLOCATE(gpGlobals->f.fpDATA, 1, ENEMY, LPENEMY, gpGlobals->g.lprgEnemy, gpGlobals->g.nEnemy);

        PAL_DOALLOCATE(gpGlobals->f.fpDATA, 2, ENEMYTEAM, LPENEMYTEAM, gpGlobals->g.lprgEnemyTeam,
                       gpGlobals->g.nEnemyTeam);

        PAL_DOALLOCATE(gpGlobals->f.fpDATA, 4, MAGIC, LPMAGIC, gpGlobals->g.lprgMagic, gpGlobals->g.nMagic);

        PAL_DOALLOCATE(gpGlobals->f.fpDATA, 5, BATTLEFIELD, LPBATTLEFIELD, gpGlobals->g.lprgBattleField,
                       gpGlobals->g.nBattleField);

        PAL_DOALLOCATE(gpGlobals->f.fpDATA, 6, LEVELUPMAGIC_ALL, LPLEVELUPMAGIC_ALL, gpGlobals->g.lprgLevelUpMagic,
                       gpGlobals->g.nLevelUpMagic);

        PAL_ReadGlobalGameData();
    }
#undef PAL_DOALLOCATE
}

/*++
目的：
加载默认游戏数据。
参数：
没有。
返回值：
没有。
--*/
static void PAL_LoadDefaultGame(void) {
    const GAMEDATA *p = &gpGlobals->g;
    uint32_t i;

    //
    // Load the default data from the game data files.
    //
    //
// 从游戏数据文件加载默认数据。
//
    LOAD_DATA(p->lprgEventObject, p->nEventObject * sizeof(EVENTOBJECT), 0, gpGlobals->f.fpSSS);
    //
    // 将MKF存档中的块读取到lpBuffer中
    PAL_MKFReadChunk((uint8_t *)(p->rgScene), sizeof(p->rgScene), 1, gpGlobals->f.fpSSS);
    DO_BYTESWAP(p->rgScene, sizeof(p->rgScene));
    PAL_MKFReadChunk((uint8_t *)(p->rgObject), sizeof(p->rgObject), 2, gpGlobals->f.fpSSS);
    DO_BYTESWAP(p->rgObject, sizeof(p->rgObject));

    PAL_MKFReadChunk((uint8_t *)(&(p->PlayerRoles)), sizeof(PLAYERROLES), 3, gpGlobals->f.fpDATA);
    DO_BYTESWAP(&(p->PlayerRoles), sizeof(PLAYERROLES));

    //
    // Set some other default data.
    //
    gpGlobals->dwCash = 0;
    gpGlobals->wNumMusic = 0;
    gpGlobals->wNumPalette = 0;
    gpGlobals->wNumScene = 1;
    gpGlobals->wCollectValue = 0;
    gpGlobals->fNightPalette = false;
    gpGlobals->wMaxPartyMemberIndex = 0;
    gpGlobals->viewport = PAL_XY(0, 0);
    gpGlobals->wLayer = 0;
    gpGlobals->wChaseRange = 1;

    gpGlobals->bFinishGameTime = 0;

    memset(gpGlobals->rgInventory, 0, sizeof(gpGlobals->rgInventory));
    memset(gpGlobals->rgPoisonStatus, 0, sizeof(gpGlobals->rgPoisonStatus));
    memset(gpGlobals->rgParty, 0, sizeof(gpGlobals->rgParty));
    memset(gpGlobals->rgTrail, 0, sizeof(gpGlobals->rgTrail));
    memset(&(gpGlobals->Exp), 0, sizeof(gpGlobals->Exp));

    for (i = 0; i < MAX_PLAYER_ROLES; i++) {
        gpGlobals->Exp.rgPrimaryExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgHealthExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgMagicExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgAttackExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgMagicPowerExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgDefenseExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgDexterityExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
        gpGlobals->Exp.rgFleeExp[i].wLevel = p->PlayerRoles.rgwLevel[i];
    }

    gpGlobals->fEnteringScene = true;
}

/*++
目的：
初始化游戏数据（在启动新游戏或加载已保存的游戏时使用）。
参数：
[IN]iSaveSlot-已保存游戏的插槽。
返回值：
没有。
--*/
void PAL_InitGameData(int iSaveSlot) {
    PAL_InitGlobalGameData();

    if (iSaveSlot > 0) {
        gpGlobals->bCurrentSaveSlot = (uint8_t)iSaveSlot;
    }


    if (iSaveSlot < 0) {
#ifdef FINISH_GAME_MORE_ONE_TIME
        PAL_New_GoBackAndLoadDefaultGame();
#endif
    } else if (iSaveSlot == 0 || PAL_LoadGame(va("%s/%d%s", pathBuf, iSaveSlot, ".rpg")) != 0) {
        //
        // Cannot load the saved game file. Load the defaults.
        //
        SAMPLE_LOGI("加载默认数据");
        PAL_LoadDefaultGame();
    }


    gpGlobals->fGameStart = true;
    gpGlobals->fNeedToFadeIn = false;
    gpGlobals->iCurInvMenuItem = 0;
    gpGlobals->fInBattle = false;

    memset(gpGlobals->rgPlayerStatus, 0, sizeof(gpGlobals->rgPlayerStatus));

    PAL_UpdateEquipments();
}

/*++
目的：
加载已保存的游戏。
参数：
[IN]szFileName-已保存游戏的文件名。
返回值：
如果成功，则为0；如果失败，则为-1。
--*/
static int PAL_LoadGame(const char *szFileName) {
    SAMPLE_LOGI("PAL_LoadGame要打开文件： %{public}s", szFileName);
    FILE *fp;
    SAVEDGAME s;
    uint32_t i;


    //
    // Try to open the specified file
    //
    fp = fopen(szFileName, "rb");
    if (fp == NULL) {
        SAMPLE_LOGI("PAL_LoadGame: 文件未找到");
        return -1;
    }

    //
    // Read all data from the file and close.
    //
    fread(&s, sizeof(SAVEDGAME), 1, fp);
    fclose(fp);

    //
    // Adjust endianness
    //
    DO_BYTESWAP(&s, sizeof(SAVEDGAME));

    //
    // Cash amount is in DWORD, so do a wordswap in Big-Endian.
    //
//#if SDL_BYTEORDER == SDL_BIG_ENDIAN
//    s.dwCash = ((s.dwCash >> 16) | (s.dwCash << 16));
//#endif

    //
    // Get all the data from the saved game struct.
    //
    gpGlobals->viewport = PAL_XY(s.wViewportX, s.wViewportY);

#ifdef BIG_RESOLUTION
    gpGlobals->viewport = PAL_XY(PAL_X(gpGlobals->viewport) - (0.5 * g_iTextureWidth - 160),
                                 PAL_Y(gpGlobals->viewport) - (0.56 * g_iTextureHeight - 112));
#endif

    gpGlobals->wMaxPartyMemberIndex = s.nPartyMember;
    gpGlobals->wNumScene = s.wNumScene;
    gpGlobals->fNightPalette = (s.wPaletteOffset != 0);
    gpGlobals->wPartyDirection = s.wPartyDirection;
    gpGlobals->wNumMusic = s.wNumMusic;
    gpGlobals->wNumBattleMusic = s.wNumBattleMusic;
    gpGlobals->wNumBattleField = s.wNumBattleField;
    gpGlobals->wScreenWave = s.wScreenWave;
    gpGlobals->sWaveProgression = 0;
    gpGlobals->wCollectValue = s.wCollectValue;
    gpGlobals->wLayer = s.wLayer;
    gpGlobals->wChaseRange = s.wChaseRange;
    gpGlobals->wChasespeedChangeCycles = s.wChasespeedChangeCycles;
    gpGlobals->nFollower = s.nFollower;
    gpGlobals->dwCash = s.dwCash;

#ifdef FINISH_GAME_MORE_ONE_TIME
    gpGlobals->bFinishGameTime = s.bFinishGameTime;
#endif

#ifndef PAL_CLASSIC
    gpGlobals->bBattleSpeed = s.wBattleSpeed;
    if (gpGlobals->bBattleSpeed > 5 || gpGlobals->bBattleSpeed == 0) {
        gpGlobals->bBattleSpeed = 2;
    }
#endif

    memcpy(gpGlobals->rgParty, s.rgParty, sizeof(gpGlobals->rgParty));
    memcpy(gpGlobals->rgTrail, s.rgTrail, sizeof(gpGlobals->rgTrail));

#ifdef BIG_RESOLUTION
    for (i = 0; i < MAX_PLAYABLE_PLAYER_ROLES; i++) {
        gpGlobals->rgParty[i].x += 0.5 * g_iTextureWidth - 160;
        gpGlobals->rgParty[i].y += 0.56 * g_iTextureHeight - 112;
        gpGlobals->rgTrail[i].x += 0.5 * g_iTextureWidth - 160;
        gpGlobals->rgTrail[i].y += 0.56 * g_iTextureHeight - 112;
    }
#endif

    gpGlobals->Exp = s.Exp;
    gpGlobals->g.PlayerRoles = s.PlayerRoles;
    memset(gpGlobals->rgPoisonStatus, 0, sizeof(gpGlobals->rgPoisonStatus));
    memcpy(gpGlobals->rgInventory, s.rgInventory, sizeof(gpGlobals->rgInventory));
    memcpy(gpGlobals->g.rgScene, s.rgScene, sizeof(gpGlobals->g.rgScene));
    memcpy(gpGlobals->g.rgObject, s.rgObject, sizeof(gpGlobals->g.rgObject));
    memcpy(gpGlobals->g.lprgEventObject, s.rgEventObject, sizeof(EVENTOBJECT) * gpGlobals->g.nEventObject);

    gpGlobals->fEnteringScene = false;

    PAL_CompressInventory();
    //
    // Success
    //
    return 0;
//    return -1;
}

/*++
目的：
将当前游戏状态保存到文件。
参数：
[IN]szFileName-已保存游戏的文件名。
返回值：
没有。
--*/
void PAL_SaveGame(const char *szFileName, uint16_t wSavedTimes) {
    FILE *fp;
    SAVEDGAME s;
    uint32_t i;

    memset(&s, 0, sizeof(s));
    //
    // Put all the data to the saved game struct.
    //
    s.wViewportX = PAL_X(gpGlobals->viewport);
    s.wViewportY = PAL_Y(gpGlobals->viewport);
    s.nPartyMember = gpGlobals->wMaxPartyMemberIndex;
    s.wNumScene = gpGlobals->wNumScene;
    s.wPaletteOffset = (gpGlobals->fNightPalette ? 0x180 : 0);
    s.wPartyDirection = gpGlobals->wPartyDirection;
    s.wNumMusic = gpGlobals->wNumMusic;
    s.wNumBattleMusic = gpGlobals->wNumBattleMusic;
    s.wNumBattleField = gpGlobals->wNumBattleField;
    s.wScreenWave = gpGlobals->wScreenWave;
    s.wCollectValue = gpGlobals->wCollectValue;
    s.wLayer = gpGlobals->wLayer;
    s.wChaseRange = gpGlobals->wChaseRange;
    s.wChasespeedChangeCycles = gpGlobals->wChasespeedChangeCycles;
    s.nFollower = gpGlobals->nFollower;
#ifdef FINISH_GAME_MORE_ONE_TIME
    s.bFinishGameTime = gpGlobals->bFinishGameTime;
    memset(s.rgbReserved, 0, sizeof(s.rgbReserved));
#else
    s.rgwReserved2[0] = 0;
    s.rgwReserved2[1] = 0;
    s.rgwReserved2[2] = 0;
#endif
    s.dwCash = gpGlobals->dwCash;

    s.wBattleSpeed = 2;

    memcpy(s.rgParty, gpGlobals->rgParty, sizeof(gpGlobals->rgParty));
    memcpy(s.rgTrail, gpGlobals->rgTrail, sizeof(gpGlobals->rgTrail));
    s.Exp = gpGlobals->Exp;
    s.PlayerRoles = gpGlobals->g.PlayerRoles;

    memset(s.rgbReserved2, 0, sizeof(s.rgbReserved2));

    memcpy(s.rgInventory, gpGlobals->rgInventory, sizeof(gpGlobals->rgInventory));
    memcpy(s.rgScene, gpGlobals->g.rgScene, sizeof(gpGlobals->g.rgScene));
    memcpy(s.rgObject, gpGlobals->g.rgObject, sizeof(gpGlobals->g.rgObject));
    memcpy(s.rgEventObject, gpGlobals->g.lprgEventObject, sizeof(EVENTOBJECT) * gpGlobals->g.nEventObject);

    s.wSavedTimes = wSavedTimes;

    //
    // Adjust endianness
    //
    DO_BYTESWAP(&s, sizeof(SAVEDGAME));

    //
    // Cash amount is in DWORD, so do a wordswap in Big-Endian.
    //


    //
    // Try writing to file
    //
    fp = fopen(szFileName, "wb");
    if (fp == NULL) {
        return;
    }

    i = PAL_MKFGetChunkSize(0, gpGlobals->f.fpSSS);
    i += sizeof(SAVEDGAME) - sizeof(EVENTOBJECT) * MAX_EVENT_OBJECTS;

    fwrite(&s, i, 1, fp);
    fclose(fp);
}

/*++
目的：删除库存中所有数量为零的项目。
参数：无。
返回值：无。
--*/
void PAL_CompressInventory(void) {
    int i, j;

    j = 0;

    for (i = 0; i < MAX_INVENTORY; i++) {
        if (gpGlobals->rgInventory[i].wItem == 0) {
            break;
        }

        if (gpGlobals->rgInventory[i].nAmount > 0) {
            gpGlobals->rgInventory[j] = gpGlobals->rgInventory[i];
            j++;
        }
    }

    for (; j < MAX_INVENTORY; j++) {
        gpGlobals->rgInventory[j].nAmount = 0;
        gpGlobals->rgInventory[j].nAmountInUse = 0;
        gpGlobals->rgInventory[j].wItem = 0;
    }
}

/*++
目的：
从玩家身上清除指定的毒药。
参数：
[IN]wPlayerRole-玩家角色ID。
[IN]wPoisonID-要清除的毒药。
返回值：
没有。
--*/
void PAL_CurePoisonByKind(uint16_t wPlayerRole, uint16_t wPoisonID) {
    int i, index;

    for (index = 0; index <= gpGlobals->wMaxPartyMemberIndex; index++) {
        if (gpGlobals->rgParty[index].wPlayerRole == wPlayerRole) {
            break;
        }
    }

    if (index > gpGlobals->wMaxPartyMemberIndex) {
        return; // don't go further
    }

    for (i = 0; i < MAX_POISONS; i++) {
        if (gpGlobals->rgPoisonStatus[i][index].wPoisonID == wPoisonID) {
#ifdef POISON_STATUS_EXPAND
            memset(&gpGlobals->rgPoisonStatus[i][index], 0, sizeof(gpGlobals->rgPoisonStatus[i][index]));
#else
            gpGlobals->rgPoisonStatus[i][index].wPoisonID = 0;
            gpGlobals->rgPoisonStatus[i][index].wPoisonScript = 0;
#endif
        }
    }
}
/*++
目的：清除玩家体内最高等级为wMaxLevel的毒药。
参数：[IN]wPlayerRole-玩家角色ID。
[IN]wMaxLevel-要清除的毒物的最大水平。
返回值：无。
--*/
void PAL_CurePoisonByLevel(uint16_t wPlayerRole, uint16_t wMaxLevel) {
    int i, index;
    uint16_t w;

    for (index = 0; index <= gpGlobals->wMaxPartyMemberIndex; index++) {
        if (gpGlobals->rgParty[index].wPlayerRole == wPlayerRole) {
            break;
        }
    }

    if (index > gpGlobals->wMaxPartyMemberIndex) {
        return; // don't go further
    }

    for (i = 0; i < MAX_POISONS; i++) {
        w = gpGlobals->rgPoisonStatus[i][index].wPoisonID;

        if (PAL_New_IsAnItemInArray(w, ExcludePoisonIDAfterRevive)) {
            continue;
        }
        if (gpGlobals->g.rgObject[w].poison.wPoisonLevel <= wMaxLevel) {
#ifdef POISON_STATUS_EXPAND
            memset(&gpGlobals->rgPoisonStatus[i][index], 0, sizeof(gpGlobals->rgPoisonStatus[i][index]));
#else
            gpGlobals->rgPoisonStatus[i][index].wPoisonID = 0;
            gpGlobals->rgPoisonStatus[i][index].wPoisonScript = 0;
#endif
        }
    }
}

bool PAL_New_IsAnItemInArray(uint16_t item, const uint16_t items[]) {
    int i = 0;
    int length = sizeof(items) / sizeof(uint16_t);
    bool result = false;

    for (i = 0; i < length; i++) {
        if (item == items[i]) {
            result = true;
            break;
        }
    }
    return result;
}

/*++
目的：免费全球数据。
参数：无。
返回值：无。
--*/
void PAL_FreeGlobals(void) {
    if (gpGlobals != NULL) {
        //
        // Close all opened files
        //
        UTIL_CloseFile(gpGlobals->f.fpFBP);
        UTIL_CloseFile(gpGlobals->f.fpMGO);
        UTIL_CloseFile(gpGlobals->f.fpBALL);
        UTIL_CloseFile(gpGlobals->f.fpDATA);
        UTIL_CloseFile(gpGlobals->f.fpF);
        UTIL_CloseFile(gpGlobals->f.fpFIRE);
        UTIL_CloseFile(gpGlobals->f.fpRGM);
        UTIL_CloseFile(gpGlobals->f.fpSSS);

        //
        // Free the game data
        //
        free(gpGlobals->g.lprgEventObject);
        free(gpGlobals->g.lprgScriptEntry);
        free(gpGlobals->g.lprgStore);
        free(gpGlobals->g.lprgEnemy);
        free(gpGlobals->g.lprgEnemyTeam);
        free(gpGlobals->g.lprgMagic);
        free(gpGlobals->g.lprgBattleField);
        free(gpGlobals->g.lprgLevelUpMagic);

        //
        // Free the object description data
        //
#ifndef PAL_WIN95
        PAL_FreeObjectDesc(gpGlobals->lpObjectDesc);
#endif
        PAL_New_FreeNewText(gpGlobals->lpObjectNewMsg);
        //
        // Delete the instance
        //
        free(gpGlobals);
    }

    gpGlobals = NULL;
}

/*++
目的：获取库存中指定项目的金额。
参数：[IN]wItem-项目的对象ID。
返回值：物料在库存中的金额。
--*/
int PAL_GetItemAmount(uint16_t wItem) {
    int i;

    for (i = 0; i < MAX_INVENTORY; i++) {
        if (gpGlobals->rgInventory[i].wItem == 0) {
            break;
        }

        if (gpGlobals->rgInventory[i].wItem == wItem) {
            return gpGlobals->rgInventory[i].nAmount;
        }
    }

    return 0;
}

/*++
目的：
获取玩家的攻击强度，计入装备的效果。
参数：
[IN]wPlayerRole-玩家角色ID。
返回值：
球员的总攻击力。
--*/
uint16_t PAL_GetPlayerAttackStrength(uint16_t wPlayerRole) {
    uint16_t w;
    int i;

    w = gpGlobals->g.PlayerRoles.rgwAttackStrength[wPlayerRole];

    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        w += gpGlobals->rgEquipmentEffect[i].rgwAttackStrength[wPlayerRole];
    }

    return w;
}

/*++
目的：
获取玩家的战斗精灵。
参数：
[IN]wPlayerRole-玩家角色ID。
返回值：
玩家战斗角色的数量。
--*/
uint16_t PAL_GetPlayerBattleSprite(uint16_t wPlayerRole) {
    int i;
    uint16_t w;

    w = gpGlobals->g.PlayerRoles.rgwSpriteNumInBattle[wPlayerRole];

    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        if (gpGlobals->rgEquipmentEffect[i].rgwSpriteNumInBattle[wPlayerRole] != 0) {
            w = gpGlobals->rgEquipmentEffect[i].rgwSpriteNumInBattle[wPlayerRole];
        }
    }

    return w;
}

/*++
目的：
获得玩家的合作魔法。
参数：
[IN]wPlayerRole-玩家角色ID。
返回值：
玩家合作魔法的对象ID。
--*/
uint16_t PAL_GetPlayerCooperativeMagic(uint16_t wPlayerRole) {
    int i;
    uint16_t w;

    w = gpGlobals->g.PlayerRoles.rgwCooperativeMagic[wPlayerRole];

    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        if (gpGlobals->rgEquipmentEffect[i].rgwCooperativeMagic[wPlayerRole] != 0) {
            w = gpGlobals->rgEquipmentEffect[i].rgwCooperativeMagic[wPlayerRole];
        }
    }

    return w;
}

/*++
目的：
获取玩家的防御值，计入装备的效果。
参数：
[IN]wPlayerRole-玩家角色ID。
返回值：
球员的总防守价值。
--*/
uint16_t PAL_GetPlayerDefense(uint16_t wPlayerRole) {
    uint16_t w;
    int i;

    w = gpGlobals->g.PlayerRoles.rgwDefense[wPlayerRole];

    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        w += gpGlobals->rgEquipmentEffect[i].rgwDefense[wPlayerRole];
    }

    return w;
}
/*++
目的：
获得玩家的灵巧度，计入装备的效果。
参数：
[IN]wPlayerRole-玩家角色ID。
返回值：
运动员的完全灵巧。
--*/
uint16_t PAL_GetPlayerDexterity(uint16_t wPlayerRole) {
    uint16_t w;
    int i;

    w = gpGlobals->g.PlayerRoles.rgwDexterity[wPlayerRole];

#ifdef PAL_CLASSIC
    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++)
#else
    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS - 1; i++)
#endif
    {
        w += gpGlobals->rgEquipmentEffect[i].rgwDexterity[wPlayerRole];
    }

    return w;
}

/*++
目的：
获取玩家对归因魔法的抵抗力，计入效果设备。
参数：
[IN]wPlayerRole-玩家角色ID。
[IN]iAttrib-魔法的属性。
返回值：
玩家对魔法的总抵抗力。
--*/
uint16_t PAL_GetPlayerElementalResistance(uint16_t wPlayerRole, int iAttrib) {
    uint16_t w;
    int i;

    w = gpGlobals->g.PlayerRoles.rgwElementalResistance[iAttrib][wPlayerRole];

    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        w += gpGlobals->rgEquipmentEffect[i].rgwElementalResistance[iAttrib][wPlayerRole];
    }

    return min(w, 100);
}

/*++
目的：
获取玩家的逃跑率，计入装备效果。
参数：
[IN]wPlayerRole-玩家角色ID。
返回值：
玩家的总逃跑率。
--*/
uint16_t PAL_GetPlayerFleeRate(uint16_t wPlayerRole) {
    uint16_t w;
    int i;

    w = gpGlobals->g.PlayerRoles.rgwFleeRate[wPlayerRole];

    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        w += gpGlobals->rgEquipmentEffect[i].rgwFleeRate[wPlayerRole];
    }

    return w;
}

/*++
目的：
获取玩家的魔法力量，计入装备的效果。参数：
[IN]wPlayerRole-玩家角色ID。
返回值：
玩家的总魔法力量。
--*/
uint16_t PAL_GetPlayerMagicStrength(uint16_t wPlayerRole) {
    uint16_t w;
    int i;

    w = gpGlobals->g.PlayerRoles.rgwMagicStrength[wPlayerRole];

    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        w += gpGlobals->rgEquipmentEffect[i].rgwMagicStrength[wPlayerRole];
    }

    return w;
}

/*++
目的：
获得玩家对毒药的抵抗力，计入装备的效果。
参数：
[IN]wPlayerRole-玩家角色ID。
返回值：
玩家对毒药的总抵抗力。
--*/
uint16_t PAL_GetPlayerPoisonResistance(uint16_t wPlayerRole) {
    uint16_t w;
    int i;

    w = gpGlobals->g.PlayerRoles.rgwPoisonResistance[wPlayerRole];

    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        w += gpGlobals->rgEquipmentEffect[i].rgwPoisonResistance[wPlayerRole];
    }

    return min(w, 100);
}

/*++
目的：
增加或减少玩家的HP和/或MP。
参数：
[IN]wPlayerRole-玩家角色的数量。
[IN]sHP-要增加（正值）或减少的HP数
（负值）。
[IN]sMP-要增加（正值）或减少的MP数量
（负值）。
返回值：
如果操作成功，则为TRUE，否则为FALSE。
--*/
bool PAL_IncreaseHPMP(uint16_t wPlayerRole, short sHP, short sMP) {
    int iHP, iMP = 0;

#ifdef INCREASE_EXTRA_PLAYER_HPMP
    uint16_t extraLevel = 0;
    uint16_t levelDifference = 0;
    float times = 1;
#endif

    //
    // Only care about alive players
    //
    if (gpGlobals->g.PlayerRoles.rgwHP[wPlayerRole] == 0) {
        return false;
    }

    iHP = gpGlobals->g.PlayerRoles.rgwHP[wPlayerRole];
    iMP = gpGlobals->g.PlayerRoles.rgwMP[wPlayerRole];
    //
    // change HP
    //
    iHP += sHP;

#ifdef INCREASE_EXTRA_PLAYER_HPMP
    if (gpGlobals->g.PlayerRoles.rgwLevel[wPlayerRole] >= INCREASE_EXTRA_HPMP_MIN_LEVEL && sHP > 0) {
        levelDifference = INCREASE_EXTRA_HPMP_MAX_LEVEL - INCREASE_EXTRA_HPMP_MIN_LEVEL;
        levelDifference = max(levelDifference, 1);
        extraLevel = gpGlobals->g.PlayerRoles.rgwLevel[wPlayerRole] - INCREASE_EXTRA_HPMP_MIN_LEVEL;
        extraLevel = min(levelDifference, extraLevel);
        times = ((float)max(max(gpGlobals->g.PlayerRoles.rgwMaxHP[wPlayerRole], MAX_PARAMETER) - 1000, 0) / 1000.0) *
                ((float)extraLevel / (float)levelDifference);
#ifdef FINISH_GAME_MORE_ONE_TIME
        times = min(times, gpGlobals->bFinishGameTime + 1);
#endif
        iHP += sHP * times;
    }
#endif

    iHP = max(iHP, 0);
    iHP = min(gpGlobals->g.PlayerRoles.rgwMaxHP[wPlayerRole], iHP);
    gpGlobals->g.PlayerRoles.rgwHP[wPlayerRole] = iHP;

    //
    // Change MP
    //
    iMP += sMP;

#ifdef INCREASE_EXTRA_PLAYER_HPMP
    if (gpGlobals->g.PlayerRoles.rgwLevel[wPlayerRole] >= INCREASE_EXTRA_HPMP_MIN_LEVEL && sMP > 0) {
        levelDifference = INCREASE_EXTRA_HPMP_MAX_LEVEL - INCREASE_EXTRA_HPMP_MIN_LEVEL;
        levelDifference = max(levelDifference, 1);
        extraLevel = gpGlobals->g.PlayerRoles.rgwLevel[wPlayerRole] - INCREASE_EXTRA_HPMP_MIN_LEVEL;
        extraLevel = min(levelDifference, extraLevel);
        times = ((float)max(max(gpGlobals->g.PlayerRoles.rgwMaxMP[wPlayerRole], MAX_PARAMETER) - 1000, 0) / 1000.0) *
                ((float)extraLevel / (float)levelDifference);
#ifdef FINISH_GAME_MORE_ONE_TIME
        times = min(times, gpGlobals->bFinishGameTime + 1);
#endif
        iMP += sMP * times;
    }
#endif

    iMP = max(iMP, 0);
    iMP = min(iMP, gpGlobals->g.PlayerRoles.rgwMaxMP[wPlayerRole]);
    gpGlobals->g.PlayerRoles.rgwMP[wPlayerRole] = iMP;

    return true;
}

/*++
目的：
检查玩家是否被最低wMinLevel级别的毒药毒害。
参数：
[IN]wPlayerRole-玩家角色ID。
[IN]wMinLevel-毒物的最低水平。
返回值：
如果玩家被最低级别为wMinLevel的毒药毒害，则为TRUE；
如果不是，则返回FALSE。
--*/
bool PAL_IsPlayerPoisonedByLevel(uint16_t wPlayerRole, uint16_t wMinLevel) {
    int i, index;
    uint16_t w;

    for (index = 0; index <= gpGlobals->wMaxPartyMemberIndex; index++) {
        if (gpGlobals->rgParty[index].wPlayerRole == wPlayerRole) {
            break;
        }
    }

    if (index > gpGlobals->wMaxPartyMemberIndex) {
        return false; // don't go further
    }

    for (i = 0; i < MAX_POISONS; i++) {
        w = gpGlobals->rgPoisonStatus[i][index].wPoisonID;
        w = gpGlobals->g.rgObject[w].poison.wPoisonLevel;

        if (w >= 99) {
            //
            // Ignore poisons which has a level of 99 (usually effect of equipment)
            //
            continue;
        }

        if (w >= wMinLevel) {
            return true;
        }
    }

    return false;
}

uint16_t PAL_New_GetPlayerPhysicalResistance(uint16_t wPlayerRole) {
    uint16_t w;
    int i;

    w = gpGlobals->g.PlayerRoles.rgwPhysicalResistance[wPlayerRole];

    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        w += gpGlobals->rgEquipmentEffect[i].rgwPhysicalResistance[wPlayerRole];
    }

    return min(100, w);
}

/*++
目的：获得玩家对巫术的抵抗力，计算装备的效果。
参数：[IN]wPlayerRole-玩家角色ID。
返回值：玩家对魔法的总抵抗力。
--*/
uint16_t PAL_New_GetPlayerSorceryResistance(uint16_t wPlayerRole) {
    uint16_t w;
    int i;

    w = gpGlobals->g.PlayerRoles.rgwSorceryResistance[wPlayerRole];

    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        w += gpGlobals->rgEquipmentEffect[i].rgwSorceryResistance[wPlayerRole];
    }

    return min(100, w);
}

/*++
目的：获得玩家对巫术的抵抗力，计算装备的效果。
参数：[IN]wPlayerRole-玩家角色ID。
返回值：玩家对魔法的总抵抗力。
--*/
uint16_t PAL_New_GetPlayerSorceryStrength(uint16_t wPlayerRole) {
    uint16_t w;
    int i;

    w = gpGlobals->g.PlayerRoles.rgwSorceryStrength[wPlayerRole];

    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        w += gpGlobals->rgEquipmentEffect[i].rgwSorceryStrength[wPlayerRole];
    }

    return min(100, w);
}

void PAL_New_SortInventory() {
    int i, j;
    uint16_t ItemID1, ItemID2;
    uint16_t ItemNum;
    INVENTORY TempItem;
    INVENTORY TempInventory[MAX_INVENTORY];

    memset(TempInventory, 0, sizeof(TempInventory));

    for (i = 0, j = 0; i < MAX_INVENTORY; i++) {
        TempItem = gpGlobals->rgInventory[i];
        if (TempItem.wItem != 0 && TempItem.nAmount != 0) {
            TempInventory[j] = TempItem;
            j++;
        }
    }
    ItemNum = j;

    for (i = 0; i < ItemNum; i++) {
        for (j = 0; j < ItemNum - i - 1; j++) {
            ItemID1 = TempInventory[j].wItem;
            ItemID2 = TempInventory[j + 1].wItem;


            if (ItemID1 > ItemID2) {
                TempItem = TempInventory[j];
                TempInventory[j] = TempInventory[j + 1];
                TempInventory[j + 1] = TempItem;
            }
        }
    }

    for (i = 0; i < MAX_INVENTORY; i++) {
        gpGlobals->rgInventory[i] = TempInventory[i];
    }

    return;
}

void PAL_New_SortPoisonsForPlayerByLevel(uint16_t wPlayerRole) {
    int i, j, index, PoisonNum;
    uint16_t wPoisonID1, wPoisonID2;
    uint16_t wPoisonLevel1, wPoisonLevel2;
    POISONSTATUS tempPoison;

    for (index = 0; index <= gpGlobals->wMaxPartyMemberIndex; index++) {
        if (gpGlobals->rgParty[index].wPlayerRole == wPlayerRole)
            break;
    }

    if (index > gpGlobals->wMaxPartyMemberIndex)
        return; // don't go further

    for (j = 0, PoisonNum = 0; j < MAX_POISONS; j++) {
        wPoisonID1 = gpGlobals->rgPoisonStatus[j][index].wPoisonID;
        if (wPoisonID1 == 0)
            gpGlobals->rgPoisonStatus[j][index].wPoisonScript = 0;
        else
            PoisonNum++;
    }

    if (PoisonNum < 2)
        return; // 中毒数目小于2不用排序


    for (i = 0; i < MAX_POISONS - 1; i++) {
        for (j = 0; j < MAX_POISONS - i - 1; j++) {
            wPoisonID1 = gpGlobals->rgPoisonStatus[j][index].wPoisonID;
            wPoisonLevel1 = gpGlobals->g.rgObject[wPoisonID1].poison.wPoisonLevel;
            wPoisonID2 = gpGlobals->rgPoisonStatus[j + 1][index].wPoisonID;
            wPoisonLevel2 = gpGlobals->g.rgObject[wPoisonID2].poison.wPoisonLevel;

            if (wPoisonLevel1 < wPoisonLevel2) {
                tempPoison = gpGlobals->rgPoisonStatus[j][index];
                gpGlobals->rgPoisonStatus[j][index] = gpGlobals->rgPoisonStatus[j + 1][index];
                gpGlobals->rgPoisonStatus[j + 1][index] = tempPoison;
            }
        }
    }
}

/*++
目的：
检查玩家是否可以在一个动作中攻击所有敌人。
参数：
[IN]wPlayerRole-玩家角色ID。
返回值：
如果玩家可以在一个动作中攻击所有敌人，则为TRUE，否则为FALSE。
--*/
bool PAL_PlayerCanAttackAll(uint16_t wPlayerRole) {
    int i;
    bool f;

    f = false;

    for (i = 0; i <= MAX_PLAYER_EQUIPMENTS; i++) {
        if (gpGlobals->rgEquipmentEffect[i].rgwAttackAll[wPlayerRole] != 0) {
            f = true;
            break;
        }
    }

    return f;
}

/*++
目的：
移除设备对玩家的所有影响。
参数：
[IN]wPlayerRole-玩家角色。
[IN]wEquipPart-设备的一部分。
返回值：
没有。
--*/
void PAL_RemoveEquipmentEffect(uint16_t wPlayerRole, uint16_t wEquipPart) {
    uint16_t *p;
    int i;

    p = (uint16_t *)(&gpGlobals->rgEquipmentEffect[wEquipPart]); // HACKHACK

    for (i = 0; i < sizeof(PLAYERROLES) / sizeof(PLAYERS); i++) {
        p[i * MAX_PLAYER_ROLES + wPlayerRole] = 0;
    }

    //
    // Reset some parameters to default when appropriate
    //
    if (wEquipPart == kBodyPartHand) {
        //
        // reset the dual attack status
        //
        gpGlobals->rgPlayerStatus[wPlayerRole][kStatusDualAttack] = 0;
    } else if (wEquipPart == kBodyPartWear) { // 解除寿葫芦毒
        PAL_CurePoisonByKind(wPlayerRole, 0x0233);
    }
}

/*++
目的：
为所有玩家更新所有装备物品的效果。
参数：
没有。
返回值：
没有。
--*/
void PAL_UpdateEquipments(void) {
    int i, j;
    uint16_t w;

    memset(&(gpGlobals->rgEquipmentEffect), 0, sizeof(gpGlobals->rgEquipmentEffect));

    for (i = 0; i < MAX_PLAYER_ROLES; i++) {
        for (j = 0; j < MAX_PLAYER_EQUIPMENTS; j++) {
            w = gpGlobals->g.PlayerRoles.rgwEquipment[j][i];

            if (w != 0) {
                gpGlobals->g.rgObject[w].item.wScriptOnEquip =
                    PAL_RunTriggerScript(gpGlobals->g.rgObject[w].item.wScriptOnEquip, (uint16_t)i);
            }
        }
    }
}
/*++
Purpose:根据百分比返回真值
Parameters:	[IN]  wPercentage - 百分数
Return value:有（输入%）的可能返回真值，其余返回假
--*/
bool PAL_New_GetTrueByPercentage(uint16_t wPercentage) {
    if (RandomLong(0, 99) < wPercentage) {
        return true;
    } else {
        return false;
    }
}

/*++
目的：检查玩家是否中毒。
参数：[IN]wPlayerRole-玩家角色ID。
返回值：如果玩家中毒，则返回TRUE；
如果不是，则返回FALSE。
--*/
bool PAL_New_IsPlayerPoisoned(uint16_t wPlayerRole) {
    int i, index;

    index = PAL_New_GetPlayerIndex(wPlayerRole);
    if (index == -1) {
        return false;
    }

    for (i = 0; i < MAX_POISONS; i++) {
        if (gpGlobals->rgPoisonStatus[i][index].wPoisonID != 0) {
            return true;
        }
    }
    return false;
}
