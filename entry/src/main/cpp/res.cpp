//
// Created on 2025/10/18.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "res.h"
#include "palette.h"
#include <cstdint>
typedef struct tagRESOURCES {
    uint8_t bLoadFlags;
    LPPALMAP lpMap;                                            // current loaded map 当前加载的地图
    unsigned char **lppEventObjectSprites;                     // event object sprites 事件对象精灵
    int nEventObject;                                          // number of event objects 事件对象的数值
    unsigned char *rglpPlayerSprite[MAX_PLAYERS_IN_PARTY + 1]; // player sprites 玩家精灵
} RESOURCES, *LPRESOURCES;

static LPRESOURCES gpResources = NULL;
/*++
目的：
获取当前加载的地图。
参数：
没有。
返回值：
指向当前加载的映射的指针。如果未加载映射，则为NULL。
--*/

LPPALMAP
PAL_GetCurrentMap(void) {
    if (gpResources == NULL) {
        return NULL;
    }

    return gpResources->lpMap;
}

/*++
目的：

获取指定事件对象的精灵。

参数：

[IN]wEventObjectID-事件对象的ID。

返回值：

指向精灵的指针。

--*/
unsigned char *PAL_GetEventObjectSprite(uint16_t wEventObjectID) {
    wEventObjectID -= gpGlobals->g.rgScene[gpGlobals->wNumScene - 1].wEventObjectIndex;
    wEventObjectID--;

    if (gpResources == NULL || wEventObjectID >= gpResources->nEventObject) {
        return NULL;
    }

    return gpResources->lppEventObjectSprites[wEventObjectID];
}

/*++
目的：
获取玩家角色。
参数：
[IN]bPlayerIndex-队伍中玩家的索引（从0开始）。
返回值：
指向玩家角色的指针。
--*/
unsigned char *PAL_GetPlayerSprite(uint8_t bPlayerIndex) {
    if (gpResources == NULL || bPlayerIndex > MAX_PLAYERS_IN_PARTY) {
        return NULL;
    }

    return gpResources->rglpPlayerSprite[bPlayerIndex];
}

/*++
目的：
释放场景中事件对象的所有精灵。
参数：
没有。
返回值：
没有。
--*/
static void PAL_FreeEventObjectSprites(void) {
    int i;

    if (gpResources->lppEventObjectSprites != NULL) {
        for (i = 0; i < gpResources->nEventObject; i++) {
            free(gpResources->lppEventObjectSprites[i]);
        }

        free(gpResources->lppEventObjectSprites);

        gpResources->lppEventObjectSprites = NULL;
        gpResources->nEventObject = 0;
    }
}
/*++
目的：
释放所有玩家精灵。
参数：
没有。
返回值：
没有。
--*/
static void PAL_FreePlayerSprites(void) {
    int i;

    for (i = 0; i < MAX_PLAYERS_IN_PARTY + 1; i++) {
        free(gpResources->rglpPlayerSprite[i]);
        gpResources->rglpPlayerSprite[i] = NULL;
    }
}

/*++
目的：
释放所有加载的资源。
参数：
没有。
返回值：
没有。
--*/
void PAL_FreeResources(void) {
    if (gpResources != NULL) {
        //
        // Free all loaded sprites
        //
        PAL_FreePlayerSprites();
        PAL_FreeEventObjectSprites();

        //
        // Free map
        //
        PAL_FreeMap(gpResources->lpMap);

        //
        // Delete the instance
        //
        free(gpResources);
    }

    gpResources = NULL;
}

/*++
目的：
初始化资源管理器。
参数：
没有。
返回值：
没有。
--*/
void PAL_InitResources(void) {
    gpResources = (LPRESOURCES)UTIL_calloc(1, sizeof(RESOURCES));
//    gpResources->lpMap = (LPPALMAP)UTIL_calloc(1, sizeof(PALMAP));
}

/*++
目的：
如果需要，加载游戏资源。
参数：
没有。
返回值：
没有。
--*/
void PAL_LoadResources(void) {
    int i, index, l, n;
    uint16_t wPlayerID, wSpriteNum;

    if (gpResources == NULL || gpResources->bLoadFlags == 0) {
        return;
    }
    SAMPLE_LOGI("加载场景");
    //
    // Load scene
    // 加载场景
    //
    if (gpResources->bLoadFlags & kLoadScene) {
        RawFile *fpMAP, *fpGOP;

        fpMAP = UTIL_OpenRequiredFile("MAP.MKF");
        fpGOP = UTIL_OpenRequiredFile("GOP.MKF");

        if (gpGlobals->fEnteringScene) {
            gpGlobals->wScreenWave = 0;
            gpGlobals->sWaveProgression = 0;
        }
        SAMPLE_LOGI("加载场景");
        //
        // Free previous loaded scene (sprites and map)
        //
        PAL_FreeEventObjectSprites();
        PAL_FreeMap(gpResources->lpMap);

        //
        // Load map
        //
        i = gpGlobals->wNumScene - 1;

        gpResources->lpMap = PAL_LoadMap(gpGlobals->g.rgScene[i].wMapNum, fpMAP, fpGOP);

        if (gpResources->lpMap == NULL) {
            fclose(fpMAP);
            fclose(fpGOP);
        }
        SAMPLE_LOGI("加载场景 地图 %{public}d", gpGlobals->g.rgScene[i].wMapNum);
        //
        // Load sprites
        //
        index = gpGlobals->g.rgScene[i].wEventObjectIndex;
        gpResources->nEventObject = gpGlobals->g.rgScene[i + 1].wEventObjectIndex;
        gpResources->nEventObject -= index;

        if (gpResources->nEventObject > 0) {
            gpResources->lppEventObjectSprites =
                (unsigned char **)UTIL_calloc(gpResources->nEventObject, sizeof(unsigned char *));
        }

        for (i = 0; i < gpResources->nEventObject; i++, index++) {
            n = gpGlobals->g.lprgEventObject[index].wSpriteNum;
            if (n == 0) {
                //
                // this event object has no sprite
                //
                gpResources->lppEventObjectSprites[i] = NULL;
                continue;
            }

            l = PAL_MKFGetDecompressedSize(n, gpGlobals->f.fpMGO);

            gpResources->lppEventObjectSprites[i] = (unsigned char *)UTIL_malloc(l);
            // 将MKF存档中的压缩块解压缩到lpBuffer中
            if (PAL_MKFDecompressChunk(gpResources->lppEventObjectSprites[i], l, n, gpGlobals->f.fpMGO) > 0) {
                gpGlobals->g.lprgEventObject[index].nSpriteFramesAuto =
                    PAL_SpriteGetNumFrames(gpResources->lppEventObjectSprites[i]);
            }
        }


#ifdef BIG_RESOLUTION
        gpGlobals->partyoffset = PAL_XY(0.5 * g_iTextureWidth, 0.56 * g_iTextureHeight);
#else
        gpGlobals->partyoffset = PAL_XY(160, 112);
#endif
        fclose(fpGOP);
        fclose(fpMAP);
    }

    //
    // Load player sprites
    //
    if (gpResources->bLoadFlags & kLoadPlayerSprite) {
        //
        // Free previous loaded player sprites
        //
        PAL_FreePlayerSprites();

        for (i = 0; i <= (short)gpGlobals->wMaxPartyMemberIndex; i++) {
            wPlayerID = gpGlobals->rgParty[i].wPlayerRole;
            assert(wPlayerID < MAX_PLAYER_ROLES);

            //
            // Load player sprite
            //
            wSpriteNum = gpGlobals->g.PlayerRoles.rgwSpriteNum[wPlayerID];

            l = PAL_MKFGetDecompressedSize(wSpriteNum, gpGlobals->f.fpMGO);

            gpResources->rglpPlayerSprite[i] = (unsigned char *)UTIL_malloc(l);

            PAL_MKFDecompressChunk(gpResources->rglpPlayerSprite[i], l, wSpriteNum, gpGlobals->f.fpMGO);
        }

        if (gpGlobals->nFollower > 0) {
            //
            // Load the follower sprite
            //
            wSpriteNum = gpGlobals->rgParty[i].wPlayerRole;

            l = PAL_MKFGetDecompressedSize(wSpriteNum, gpGlobals->f.fpMGO);

            gpResources->rglpPlayerSprite[i] = (unsigned char *)UTIL_malloc(l);

            PAL_MKFDecompressChunk(gpResources->rglpPlayerSprite[i], l, wSpriteNum, gpGlobals->f.fpMGO);
        }
    }

    //
    // Clear all of the load flags
    //
    gpResources->bLoadFlags = 0;
}

/*++
目的：设置加载资源的标志。
参数：[IN]bFlags-要设置的标志。
返回值：无。
--*/
void PAL_SetLoadFlags(uint8_t bFlags) {
    if (gpResources == NULL) {
        return;
    }

    gpResources->bLoadFlags |= bFlags;
}

void test_scene() {
    RawFile *fpMAP, *fpGOP;
    PAL_SetPalette(0, 0);

    fpMAP = UTIL_OpenRequiredFile("MAP.MKF");
    fpGOP = UTIL_OpenRequiredFile("GOP.MKF");

    gpResources->lpMap = PAL_LoadMap(12, fpMAP, fpGOP);

    static SDL_Rect rect = {0, 0, 320, 200};

    rect.x = 0x500;
    rect.y = 0xc0;

    
    PAL_MapBlitToSurface(PAL_GetCurrentMap(), gpScreen, &rect, 0);
    PAL_MapBlitToSurface(PAL_GetCurrentMap(), gpScreen, &rect, 1);

    VIDEO_UpdateScreen(NULL);
}