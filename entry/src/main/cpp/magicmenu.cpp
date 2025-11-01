//
// Created on 2025/10/24.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".
#include "magicmenu.h"
#include "input.h"
#include "palette.h"
#include "scene.h"
#include "uibattle.h"
#include <cstdint>

static struct MAGICITEM {
    uint16_t wMagic;
    uint16_t wMP;
    bool fEnabled;
} rgMagicItem[MAX_PLAYER_MAGICS];

static int g_iNumMagic = 0;
static int g_iCurrentItem = 0;
static uint16_t g_wPlayerMP = 0;
/*++
目的：
更新魔术选择菜单。
参数：
没有。
返回值：
选定的魔法。如果取消，则为0；如果未确认，则为0xFFFF。
--*/
uint16_t PAL_MagicSelectionMenuUpdate(void) {
#ifndef PAL_WIN95
    int i, j, k;
    uint8_t bColor;
#else
    int i, j, k, line;
    BYTE bColor;
    WORD wScript;
#endif

    //
    // Check for inputs
    //
    if (g_InputState.dwKeyPress & kKeyUp) {
        g_iCurrentItem -= 3;
    } else if (g_InputState.dwKeyPress & kKeyDown) {
        g_iCurrentItem += 3;
    } else if (g_InputState.dwKeyPress & kKeyLeft) {
        g_iCurrentItem--;
    } else if (g_InputState.dwKeyPress & kKeyRight) {
        g_iCurrentItem++;
    } else if (g_InputState.dwKeyPress & kKeyPgUp) {
        g_iCurrentItem -= 3 * 5;
    } else if (g_InputState.dwKeyPress & kKeyPgDn) {
        g_iCurrentItem += 3 * 5;
    } else if (g_InputState.dwKeyPress & kKeyMenu) {
        return 0;
    }

    //
    // Make sure the current menu item index is in bound
    //
    if (g_iCurrentItem < 0) {
        g_iCurrentItem = 0;
    } else if (g_iCurrentItem >= g_iNumMagic) {
        g_iCurrentItem = g_iNumMagic - 1;
    }

    //
    // Create the box.
    //
    PAL_CreateBox(PAL_XY(10, 42), 4, 16, 1, false);

#ifndef PAL_WIN95
    if (gpGlobals->lpObjectDesc == NULL) {
        //
        // Draw the cash amount.
        //
        PAL_CreateSingleLineBox(PAL_XY(0, 0), 5, false);
        PAL_DrawText(PAL_GetWord(CASH_LABEL), PAL_XY(10, 10), 0, false, false);
        PAL_DrawNumber(gpGlobals->dwCash, 6, PAL_XY(49, 14), kNumColorYellow, kNumAlignRight);

        //
        // Draw the MP of the selected magic.
        //
        PAL_CreateSingleLineBox(PAL_XY(215, 0), 5, false);
        PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_SLASH), gpScreen, PAL_XY(260, 14));
        PAL_DrawNumber(rgMagicItem[g_iCurrentItem].wMP, 4, PAL_XY(230, 14), kNumColorYellow, kNumAlignRight);
        PAL_DrawNumber(g_wPlayerMP, 4, PAL_XY(265, 14), kNumColorCyan, kNumAlignRight);
    } else {
        char szDesc[512], *next;
        const char *d = PAL_GetObjectDesc(gpGlobals->lpObjectDesc, rgMagicItem[g_iCurrentItem].wMagic);

        //
        // Draw the magic description.
        //
        if (d != NULL) {      
            k = 3;
            strcpy(szDesc, d);
            d = szDesc;

            while (true) {
                next = (char *)strchr(d, '*');
                if (next != NULL) {
                    *next = '\0';
                    next++;
                }                
                PAL_DrawText(d, PAL_XY(100, k), DESCTEXT_COLOR, true, false);
                k += 16;
                if (next == NULL) {
                    break;
                }
                d = next;
            }
        }

        //
        // Draw the MP of the selected magic.
        //
        PAL_CreateSingleLineBox(PAL_XY(0, 0), 5, false);
        PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_SLASH), gpScreen, PAL_XY(45, 14));
        PAL_DrawNumber(rgMagicItem[g_iCurrentItem].wMP, 4, PAL_XY(15, 14), kNumColorYellow, kNumAlignRight);
        PAL_DrawNumber(g_wPlayerMP, 4, PAL_XY(50, 14), kNumColorCyan, kNumAlignRight);
    }
#else
    wScript = gpGlobals->g.rgObject[rgMagicItem[g_iCurrentItem].wMagic].item.wScriptDesc;
    line = 0;
    while (wScript && gpGlobals->g.lprgScriptEntry[wScript].wOperation != 0) {
        if (gpGlobals->g.lprgScriptEntry[wScript].wOperation == 0xFFFF) {
            wScript = PAL_RunAutoScript(wScript, line);
            line++;
        } else {
            wScript = PAL_RunAutoScript(wScript, 0);
        }
    }

    //
    // Draw the MP of the selected magic.
    //
    PAL_CreateSingleLineBox(PAL_XY(0, 0), 5, false);
    PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_SLASH), gpScreen, PAL_XY(45, 14));
    PAL_DrawNumber(rgMagicItem[g_iCurrentItem].wMP, 4, PAL_XY(15, 14), kNumColorYellow, kNumAlignRight);
    PAL_DrawNumber(g_wPlayerMP, 4, PAL_XY(50, 14), kNumColorCyan, kNumAlignRight);
#endif


    //
    // Draw the texts of the current page
    //
    i = g_iCurrentItem / 3 * 3 - 3 * 2;
    if (i < 0) {
        i = 0;
    }

    for (j = 0; j < 5; j++) {
        for (k = 0; k < 3; k++) {
            bColor = MENUITEM_COLOR;

            if (i >= g_iNumMagic) {
                //
                // End of the list reached
                //
                j = 5;
                break;
            }

            if (i == g_iCurrentItem) {
                if (rgMagicItem[i].fEnabled) {
                    bColor = MENUITEM_COLOR_SELECTED;
                } else {
                    bColor = MENUITEM_COLOR_SELECTED_INACTIVE;
                }
            } else if (!rgMagicItem[i].fEnabled) {
                bColor = MENUITEM_COLOR_INACTIVE;
            }

            //
            // Draw the text
            //
            PAL_DrawText(PAL_GetWord(rgMagicItem[i].wMagic), PAL_XY(35 + k * 87, 54 + j * 18), bColor, true, false);

            //
            // Draw the cursor on the current selected item
            //
            if (i == g_iCurrentItem) {
                PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_CURSOR), gpScreen,
                                     PAL_XY(60 + k * 87, 64 + j * 18));
            }

            i++;
        }
    }

    if (g_InputState.dwKeyPress & kKeySearch) {
        if (rgMagicItem[g_iCurrentItem].fEnabled) {
            j = g_iCurrentItem % 3;
            k = (g_iCurrentItem < 3 * 2) ? (g_iCurrentItem / 3) : 2;

            j = 35 + j * 87;
            k = 54 + k * 18;

            PAL_DrawText(PAL_GetWord(rgMagicItem[g_iCurrentItem].wMagic), PAL_XY(j, k), MENUITEM_COLOR_CONFIRMED, false,
                         true);

            return rgMagicItem[g_iCurrentItem].wMagic;
        }
    }

    return 0xFFFF;
}

/*++
目的：
显示魔术选择菜单。
参数：
[IN]wPlayerRole-玩家ID。
[IN]fInBattle-在战斗中为真，否则为假。
[IN]wDefaultMagic-默认魔术项目。
返回值：
选定的魔法。如果取消，则为0。
--*/

uint16_t PAL_MagicSelectionMenu(uint16_t wPlayerRole, bool fInBattle, uint16_t wDefaultMagic) {
    uint16_t w;
    int i;
    uint32_t dwTime;

    PAL_MagicSelectionMenuInit(wPlayerRole, fInBattle, wDefaultMagic);
    PAL_ClearKeyState();

    dwTime = SDL_GetTicks();

    while (true) {
        PAL_MakeScene();

        w = 45;

        if (gpGlobals->wMaxPartyMemberIndex >= 3) {
            w = 10;
        }

        for (i = 0; i <= gpGlobals->wMaxPartyMemberIndex; i++) {
            PAL_PlayerInfoBox(PAL_XY(w, 165), gpGlobals->rgParty[i].wPlayerRole, 100, TIMEMETER_COLOR_DEFAULT, false);
            w += 78;
        }

        w = PAL_MagicSelectionMenuUpdate();
        VIDEO_UpdateScreen(NULL);

        PAL_ClearKeyState();

        if (w != 0xFFFF) {
            return w;
        }


        while (SDL_GetTicks() < dwTime) {

            if (g_InputState.dwKeyPress != 0) {
                break;
            }
            SDL_Delay(5);
        }

        dwTime = SDL_GetTicks() + FRAME_TIME;
    }

    return 0; // should not really reach here
}

/*++
目的：

初始化魔术选择菜单。

参数：

[IN]wPlayerRole-玩家ID。

[IN]fInBattle-在战斗中为真，否则为假。

[IN]wDefaultMagic-默认魔术项目。

返回值：

没有。

--*/
void PAL_MagicSelectionMenuInit(uint16_t wPlayerRole, bool fInBattle, uint16_t wDefaultMagic) {
    uint16_t w;
    int i, j;

    g_iCurrentItem = 0;
    g_iNumMagic = 0;

    g_wPlayerMP = gpGlobals->g.PlayerRoles.rgwMP[wPlayerRole];

    //
    // Put all magics of this player to the array
    //
    for (i = 0; i < MAX_PLAYER_MAGICS; i++) {
        w = gpGlobals->g.PlayerRoles.rgwMagic[i][wPlayerRole];
        if (w != 0) {
            rgMagicItem[g_iNumMagic].wMagic = w;

            w = gpGlobals->g.rgObject[w].magic.wMagicNumber;
            rgMagicItem[g_iNumMagic].wMP = gpGlobals->g.lprgMagic[w].wCostMP;

            rgMagicItem[g_iNumMagic].fEnabled = true;

            if (rgMagicItem[g_iNumMagic].wMP > g_wPlayerMP) {
                rgMagicItem[g_iNumMagic].fEnabled = false;
            }

            w = gpGlobals->g.rgObject[rgMagicItem[g_iNumMagic].wMagic].magic.wFlags;
            if (fInBattle) {
                if (!(w & kMagicFlagUsableInBattle)) {
                    rgMagicItem[g_iNumMagic].fEnabled = false;
                }
            } else {
                if (!(w & kMagicFlagUsableOutsideBattle)) {
                    rgMagicItem[g_iNumMagic].fEnabled = false;
                }
            }

            g_iNumMagic++;
        }
    }

    //
    // Sort the array
    //
    for (i = 0; i < g_iNumMagic - 1; i++) {
        bool fCompleted = true;

        for (j = 0; j < g_iNumMagic - 1 - i; j++) {
            if (rgMagicItem[j].wMagic > rgMagicItem[j + 1].wMagic) {
                struct MAGICITEM t = rgMagicItem[j];
                rgMagicItem[j] = rgMagicItem[j + 1];
                rgMagicItem[j + 1] = t;

                fCompleted = false;
            }
        }

        if (fCompleted) {
            break;
        }
    }

    //
    // Place the cursor to the default item
    //
    for (i = 0; i < g_iNumMagic; i++) {
        if (rgMagicItem[i].wMagic == wDefaultMagic) {
            g_iCurrentItem = i;
            break;
        }
    }
}
