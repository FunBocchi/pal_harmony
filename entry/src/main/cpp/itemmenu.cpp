//
// Created on 2025/10/22.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".


#include "itemmenu.h"
#include "palette.h"
static int g_iNumInventory = 0;
static uint16_t g_wItemFlags = 0;
static bool g_fNoDesc = false;
// LPITEMCHANGED_CALLBACK lpfnMenuItemChanged_;
/*++
目的：
显示项目选择菜单。
参数：
[IN]lpfnMenuItemChanged-回调函数，当用户
更改了当前菜单项。
[IN]wItemFlags-可用项目的标志。
返回值：
所选项目的对象ID。如果取消，则为0。
--*/
uint16_t PAL_ItemSelectMenu(LPITEMCHANGED_CALLBACK lpfnMenuItemChanged, uint16_t wItemFlags)

{
    int iPrevIndex;
    uint16_t w;
    u_int32_t dwTime;

    PAL_ItemSelectMenuInit(wItemFlags);
    iPrevIndex = gpGlobals->iCurInvMenuItem;

    PAL_ClearKeyState();

    if (lpfnMenuItemChanged != NULL) {
        g_fNoDesc = true;
        (*lpfnMenuItemChanged)(gpGlobals->rgInventory[gpGlobals->iCurInvMenuItem].wItem);
    }

    dwTime = SDL_GetTicks();

    while (true) {
        if (lpfnMenuItemChanged == NULL) {
            PAL_MakeScene();
        }

        w = PAL_ItemSelectMenuUpdate();
        VIDEO_UpdateScreen(NULL);

        PAL_ClearKeyState();


        while (SDL_GetTicks() < dwTime) {

            if (g_InputState.dwKeyPress != 0) {
                break;
            }
            SDL_Delay(5);
        }

        dwTime = SDL_GetTicks() + FRAME_TIME;

        if (w != 0xFFFF) {
            g_fNoDesc = false;
            return w;
        }

        if (iPrevIndex != gpGlobals->iCurInvMenuItem) {
            if (gpGlobals->iCurInvMenuItem >= 0 && gpGlobals->iCurInvMenuItem < MAX_INVENTORY) {
                if (lpfnMenuItemChanged != NULL) {
                    (*lpfnMenuItemChanged)(gpGlobals->rgInventory[gpGlobals->iCurInvMenuItem].wItem);
                }
            }

            iPrevIndex = gpGlobals->iCurInvMenuItem;
        }
    }

    assert(false);
    return 0; // should not really reach here
}
/*++
目的：
初始化项目选择菜单。
参数：
[IN]wItemFlags-可用项目的标志。
返回值：
没有。
--*/
void PAL_ItemSelectMenuInit(uint16_t wItemFlags) {
    int i, j;
    uint16_t w;

    g_wItemFlags = wItemFlags;

    //
    // Compress the inventory
    //
    PAL_CompressInventory();

    //
    // Count the total number of items in inventory
    //
    g_iNumInventory = 0;
    while (g_iNumInventory < MAX_INVENTORY && gpGlobals->rgInventory[g_iNumInventory].wItem != 0) {
        g_iNumInventory++;
    }

    //
    // Also add usable equipped items to the list
    //
    if ((wItemFlags & kItemFlagUsable) && !gpGlobals->fInBattle) {
        for (i = 0; i <= gpGlobals->wMaxPartyMemberIndex; i++) {
            w = gpGlobals->rgParty[i].wPlayerRole;

            for (j = 0; j < MAX_PLAYER_EQUIPMENTS; j++) {
                if (gpGlobals->g.rgObject[gpGlobals->g.PlayerRoles.rgwEquipment[j][w]].item.wFlags & kItemFlagUsable) {
                    if (g_iNumInventory < MAX_INVENTORY) {
                        gpGlobals->rgInventory[g_iNumInventory].wItem = gpGlobals->g.PlayerRoles.rgwEquipment[j][w];
                        gpGlobals->rgInventory[g_iNumInventory].nAmount = 0;
                        gpGlobals->rgInventory[g_iNumInventory].nAmountInUse = (uint16_t)-1;

                        g_iNumInventory++;
                    }
                }
            }
        }
    }
}


/*++
目的：
初始化项目选择菜单。
参数：
没有。
返回值：
所选项目的对象ID。如果取消，则为0；如果未确认，则为0xFFFF。
--*/
uint16_t PAL_ItemSelectMenuUpdate(void) {
#ifndef PAL_WIN95
    int i, j, k;
    uint16_t wObject;
#else
    int i, j, k, line;
    WORD wObject, wScript;
#endif
    uint8_t bColor;
    static uint8_t bufImage[2048];
    static uint16_t wPrevImageIndex = 0xFFFF;
    //
    // Process input
    //
    if (g_InputState.dwKeyPress & kKeyUp) {

        gpGlobals->iCurInvMenuItem -= 3;
    } else if (g_InputState.dwKeyPress & kKeyDown) {
        gpGlobals->iCurInvMenuItem += 3;
    } else if (g_InputState.dwKeyPress & kKeyLeft) {
        gpGlobals->iCurInvMenuItem--;
    } else if (g_InputState.dwKeyPress & kKeyRight) {
        gpGlobals->iCurInvMenuItem++;
    } else if (g_InputState.dwKeyPress & kKeyPgUp) {
        gpGlobals->iCurInvMenuItem -= 3 * 7;
    } else if (g_InputState.dwKeyPress & kKeyPgDn) {
        gpGlobals->iCurInvMenuItem += 3 * 7;
    } else if (g_InputState.dwKeyPress & kKeyMenu) {
        return 0;
    }
    //
    // Make sure the current menu item index is in bound
    //
    if (gpGlobals->iCurInvMenuItem < 0) {
        gpGlobals->iCurInvMenuItem = 0;
    } else if (gpGlobals->iCurInvMenuItem >= g_iNumInventory) {
        gpGlobals->iCurInvMenuItem = g_iNumInventory - 1;
    }

    //
    // Redraw the box
    //
    PAL_CreateBox(PAL_XY(2, 0), 6, 17, 1, false);

    //
    // Draw the texts in the current page
    //
    i = gpGlobals->iCurInvMenuItem / 3 * 3 - 3 * 4;
    if (i < 0) {
        i = 0;
    }

    for (j = 0; j < 7; j++) {
        for (k = 0; k < 3; k++) {
            wObject = gpGlobals->rgInventory[i].wItem;
            bColor = MENUITEM_COLOR;

            if (i >= MAX_INVENTORY || wObject == 0) {
                //
                // End of the list reached
                //
                j = 7;
                break;
            }

            if (i == gpGlobals->iCurInvMenuItem) {
                if (!(gpGlobals->g.rgObject[wObject].item.wFlags & g_wItemFlags) ||
                    (short)gpGlobals->rgInventory[i].nAmount <= (short)gpGlobals->rgInventory[i].nAmountInUse) {
                    //
                    // This item is not selectable
                    //
                    bColor = MENUITEM_COLOR_SELECTED_INACTIVE;
                } else {
                    //
                    // This item is selectable
                    //
                    if (gpGlobals->rgInventory[i].nAmount == 0) {
                        bColor = MENUITEM_COLOR_EQUIPPEDITEM;
                    } else {
                        bColor = MENUITEM_COLOR_SELECTED;
                    }
                }
            } else if (!(gpGlobals->g.rgObject[wObject].item.wFlags & g_wItemFlags) ||
                       (short)gpGlobals->rgInventory[i].nAmount <= (short)gpGlobals->rgInventory[i].nAmountInUse) {
                //
                // This item is not selectable
                //
                bColor = MENUITEM_COLOR_INACTIVE;
            } else if (gpGlobals->rgInventory[i].nAmount == 0) {
                bColor = MENUITEM_COLOR_EQUIPPEDITEM;
            }

            //
            // Draw the text
            //
            PAL_DrawText(PAL_GetWord(wObject), PAL_XY(15 + k * 100, 12 + j * 18), bColor, true, false);

            //
            // Draw the cursor on the current selected item
            //
            if (i == gpGlobals->iCurInvMenuItem) {
                PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_CURSOR), gpScreen,
                                     PAL_XY(40 + k * 100, 22 + j * 18));
            }

            //
            // Draw the amount of this item
            //
            if ((short)gpGlobals->rgInventory[i].nAmount - (short)gpGlobals->rgInventory[i].nAmountInUse > 1) {
                PAL_DrawNumber(gpGlobals->rgInventory[i].nAmount - gpGlobals->rgInventory[i].nAmountInUse, 2,
                               PAL_XY(96 + k * 100, 17 + j * 18), kNumColorCyan, kNumAlignRight);
            }

            i++;
        }
    }

    //
    // Draw the picture of current selected item
    //
    PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_ITEMBOX), gpScreen, PAL_XY(5, 140));

    wObject = gpGlobals->rgInventory[gpGlobals->iCurInvMenuItem].wItem;

    if (gpGlobals->g.rgObject[wObject].item.wBitmap != wPrevImageIndex) {
        if (PAL_MKFReadChunk(bufImage, 2048, gpGlobals->g.rgObject[wObject].item.wBitmap, gpGlobals->f.fpBALL) > 0) {
            wPrevImageIndex = gpGlobals->g.rgObject[wObject].item.wBitmap;
        } else {
            wPrevImageIndex = 0xFFFF;
        }
    }

    if (wPrevImageIndex != 0xFFFF) {
        PAL_RLEBlitToSurface(bufImage, gpScreen, PAL_XY(12, 148));
    }

    //
    // Draw the description of the selected item
    //
#ifndef PAL_WIN95
    if (!g_fNoDesc && gpGlobals->lpObjectDesc != NULL) {
        char szDesc[512], *next;
        const char *d = PAL_GetObjectDesc(gpGlobals->lpObjectDesc, wObject);

        if (d != NULL) {
            k = 150;
            strcpy(szDesc, d);
            d = szDesc;

            while (true) {
                next = (char *)strchr(d, '*');
                if (next != NULL) {
                    *next = '\0';
                    next++;
                }

                PAL_DrawText(d, PAL_XY(75, k), DESCTEXT_COLOR, true, false);
                k += 16;

                if (next == NULL) {
                    break;
                }

                d = next;
            }
        }
    }
#else
    if (!g_fNoDesc) {
        wScript = gpGlobals->g.rgObject[wObject].item.wScriptDesc;
        line = 0;
        while (wScript && gpGlobals->g.lprgScriptEntry[wScript].wOperation != 0) {
            if (gpGlobals->g.lprgScriptEntry[wScript].wOperation == 0xFFFF) {
                wScript = PAL_RunAutoScript(wScript, (1 << 15) | line);
                line++;
            } else {
                wScript = PAL_RunAutoScript(wScript, 0);
            }
        }
    }
#endif

    if (g_InputState.dwKeyPress & kKeySearch) {
        if ((gpGlobals->g.rgObject[wObject].item.wFlags & g_wItemFlags) &&
            (short)gpGlobals->rgInventory[gpGlobals->iCurInvMenuItem].nAmount >
                (short)gpGlobals->rgInventory[gpGlobals->iCurInvMenuItem].nAmountInUse) {
            if (gpGlobals->rgInventory[gpGlobals->iCurInvMenuItem].nAmount > 0) {
                j = (gpGlobals->iCurInvMenuItem < 3 * 4) ? (gpGlobals->iCurInvMenuItem / 3) : 4;
                k = gpGlobals->iCurInvMenuItem % 3;

                PAL_DrawText(PAL_GetWord(wObject), PAL_XY(15 + k * 100, 12 + j * 18), MENUITEM_COLOR_CONFIRMED, false,
                             false);
            }

            return wObject;
        }
    }

    return 0xFFFF;
}