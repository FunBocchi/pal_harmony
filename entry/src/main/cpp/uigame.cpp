//
// Created on 2025/10/13.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "uigame.h"
#include "input.h"
#include "itemmenu.h"
#include "magicmenu.h"
#include "main_test.h"
#include "play.h"
#include "script.h"
#include "sound.h"
#include "ui.h"
#include "uibattle.h"
#include <cstdint>

/*++
目的：
绘制主菜单的背景。
参数：没有。
返回值：
没有。
--*/
void PAL_DrawOpeningMenuBackground(void) {
    unsigned char *buf;
    SDL_Surface *lpBitmapDown;

    buf = (unsigned char *)malloc(320 * 200);
    if (buf == NULL) {
        return;
    }

    //
    // Read the picture from fbp.mkf.
    //
    PAL_MKFDecompressChunk(buf, 320 * 200, MAINMENU_BACKGROUND_FBPNUM, gpGlobals->f.fpFBP);

    lpBitmapDown = SDL_CreateRGBSurface(SDL_SWSURFACE, 320, 200, 8, 0, 0, 0, 0);


    //
    // ...and blit it to the screen buffer.
    //
    PAL_FBPBlitToSurface(buf, lpBitmapDown);
    SDL_BlitSurface(lpBitmapDown, NULL, gpScreen, NULL);
    VIDEO_UpdateScreen(NULL);

    free(buf);
}


/*++
目的：
当玩家选择另一个项目时调用的回调函数
在销售项目菜单中。
参数：
[IN]wCurrentItem-菜单上的当前项目，表示对象ID
当前选中的项目。
返回值：
没有。
--*/
static void PAL_SellMenu_OnItemChange(uint16_t wCurrentItem) {
    //
    // Draw the cash amount
    //
    PAL_CreateSingleLineBox(PAL_XY(100, 150), 5, false);
    PAL_DrawText(PAL_GetWord(CASH_LABEL), PAL_XY(110, 160), 0, false, false);
    PAL_DrawNumber(gpGlobals->dwCash, 6, PAL_XY(149, 164), kNumColorYellow, kNumAlignRight);

    //
    // Draw the price
    //
    PAL_CreateSingleLineBox(PAL_XY(220, 150), 5, false);

    if (gpGlobals->g.rgObject[wCurrentItem].item.wFlags & kItemFlagSellable) {
        PAL_DrawText(PAL_GetWord(SELLMENU_LABEL_PRICE), PAL_XY(230, 160), 0, false, false);
        PAL_DrawNumber(gpGlobals->g.rgObject[wCurrentItem].item.wPrice / 2, 6, PAL_XY(269, 164), kNumColorYellow,
                       kNumAlignRight);
    }
}
/*++
目的：
当玩家选择另一个项目时调用的回调函数
在购买菜单中。
参数：
[IN]wCurrentItem-菜单上的当前项目，表示对象ID
当前选中的项目。
返回值：
没有。
--*/
static void PAL_BuyMenu_OnItemChange(uint16_t wCurrentItem) {
    const SDL_Rect rect = {20, 8, 128, 175};
    int i, n;
    uint8_t bufImage[2048];

    //
    // Draw the picture of current selected item
    //
    PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_ITEMBOX), gpScreen, PAL_XY(35, 8));

    if (PAL_MKFReadChunk(bufImage, 2048, gpGlobals->g.rgObject[wCurrentItem].item.wBitmap, gpGlobals->f.fpBALL) > 0) {
        PAL_RLEBlitToSurface(bufImage, gpScreen, PAL_XY(42, 16));
    }

    //
    // See how many of this item we have in the inventory
    //
    n = 0;

    for (i = 0; i < MAX_INVENTORY; i++) {
        if (gpGlobals->rgInventory[i].wItem == 0) {
            break;
        } else if (gpGlobals->rgInventory[i].wItem == wCurrentItem) {
            n = gpGlobals->rgInventory[i].nAmount;
            break;
        }
    }

    //
    // Draw the amount of this item in the inventory
    //
    PAL_CreateSingleLineBox(PAL_XY(20, 105), 5, false);
    PAL_DrawText(PAL_GetWord(BUYMENU_LABEL_CURRENT), PAL_XY(30, 115), 0, false, false);
    PAL_DrawNumber(n, 6, PAL_XY(69, 119), kNumColorYellow, kNumAlignRight);

    //
    // Draw the cash amount
    //
    PAL_CreateSingleLineBox(PAL_XY(20, 145), 5, false);
    PAL_DrawText(PAL_GetWord(CASH_LABEL), PAL_XY(30, 155), 0, false, false);
    PAL_DrawNumber(gpGlobals->dwCash, 6, PAL_XY(69, 159), kNumColorYellow, kNumAlignRight);

    VIDEO_UpdateScreen(&rect);
}
/*++
目的：
显示购买项目菜单。
参数：
[IN]wStoreNum-要从中购买商品的商店编号。
返回值：
没有。
--*/
void PAL_BuyMenu(uint16_t wStoreNum) {
    MENUITEM rgMenuItem[MAX_STORE_ITEM];
    int i, y;
    uint16_t w;
    SDL_Rect rect = {125, 8, 190, 190};

    //
    // create the menu items
    //
    y = 22;

    for (i = 0; i < MAX_STORE_ITEM; i++) {
        if (gpGlobals->g.lprgStore[wStoreNum].rgwItems[i] == 0) {
            break;
        }

        rgMenuItem[i].wValue = gpGlobals->g.lprgStore[wStoreNum].rgwItems[i];
        rgMenuItem[i].wNumWord = gpGlobals->g.lprgStore[wStoreNum].rgwItems[i];
        rgMenuItem[i].fEnabled = true;
        rgMenuItem[i].pos = PAL_XY(150, y);

        y += 18;
    }

    //
    // Draw the box
    //
    PAL_CreateBox(PAL_XY(125, 8), 8, 8, 1, false);

    //
    // Draw the number of prices
    //
    for (y = 0; y < i; y++) {
        w = gpGlobals->g.rgObject[rgMenuItem[y].wValue].item.wPrice;
        PAL_DrawNumber(w, 6, PAL_XY(235, 25 + y * 18), kNumColorCyan, kNumAlignRight);
    }

    VIDEO_UpdateScreen(&rect);

    w = 0;

    while (true) {
        w = PAL_ReadMenu(PAL_BuyMenu_OnItemChange, rgMenuItem, i, w, MENUITEM_COLOR);

        if (w == MENUITEM_VALUE_CANCELLED) {
            break;
        }

        if (gpGlobals->g.rgObject[w].item.wPrice <= gpGlobals->dwCash) {
            if (PAL_ConfirmMenu()) {
                //
                // Player bought an item
                //
                gpGlobals->dwCash -= gpGlobals->g.rgObject[w].item.wPrice;
                PAL_AddItemToInventory(w, 1);
            }
        }

        //
        // Place the cursor to the current item on next loop
        //
        for (y = 0; y < i; y++) {
            if (w == rgMenuItem[y].wValue) {
                w = y;
                break;
            }
        }
    }
}

/*++
目的：
显示打开菜单。
参数：
没有。
返回值：
这节省了从（1-5）加载的插槽。0开始新游戏。
--*/
int PAL_OpeningMenu(void) {
    uint16_t wItemSelected;
    uint16_t wDefaultItem = 0;

    MENUITEM rgMainMenuItem[2] = {// value   label                     enabled   position
                                  {0, MAINMENU_LABEL_NEWGAME, true, PAL_XY(125, 95)},
                                  {1, MAINMENU_LABEL_LOADGAME, true, PAL_XY(125, 112)}};

    //
    // Play the background music
    //
    PAL_PlayMUS(RIX_NUM_OPENINGMENU, true, 1);

    //
    // Draw the background
    //
    PAL_DrawOpeningMenuBackground();
    PAL_FadeIn(0, false, 1);

    while (true) {
        //
        // Activate the menu
        //
        wItemSelected = PAL_ReadMenu(NULL, rgMainMenuItem, 2, wDefaultItem, MENUITEM_COLOR);

        if (wItemSelected == 0 || wItemSelected == MENUITEM_VALUE_CANCELLED) {
            //
            // Start a new game
            //
            wItemSelected = 0;
            break;
        } else {
            //
            // Load game
            //
            wItemSelected = PAL_SaveSlotMenu(1);
            if (wItemSelected != MENUITEM_VALUE_CANCELLED) {
                break;
            }
            wDefaultItem = 1;
        }
    }

    //
    // Fade out the screen and the music
    //
    PAL_PlayMUS(0, false, 1);
    PAL_FadeOut(1);

#ifdef PAL_HAS_AVI
    if (access(va("%s/avi/3.AVI", PAL_PREFIX), 0) == 0 && wItemSelected == 0) {
        PAL_PlayAVI(va("%s/avi/3.AVI", PAL_PREFIX), true);
    }
#endif

    return (int)wItemSelected;
}

/*++
目的：
显示加载游戏菜单。
参数：
[IN]wDefaultSlot-默认存储槽编号（1-5）。
返回值：
这节省了从（1-5）加载的插槽。MENUITEM_VALUE_CANCELED（如果取消）。
--*/
int PAL_SaveSlotMenu(uint16_t wDefaultSlot) {
    LPBOX rgpBox[5];
    int i;
    FILE *fp;
    uint16_t wItemSelected;
    uint16_t wSavedTimes;

    MENUITEM rgMenuItem[5];

    const SDL_Rect rect = {195, 7, 120, 190};

    //
    // Create the boxes and create the menu items
    //
    for (i = 0; i < 5; i++) {
        rgpBox[i] = PAL_CreateSingleLineBox(PAL_XY(195, 7 + 38 * i), 6, true);

        rgMenuItem[i].wValue = i + 1;
        rgMenuItem[i].fEnabled = true;
        rgMenuItem[i].wNumWord = LOADMENU_LABEL_SLOT_FIRST + i;
        rgMenuItem[i].pos = PAL_XY(210, 17 + 38 * i);
    }

    //
    // Draw the numbers of saved times
    //
    for (i = 1; i <= 5; i++) {
        fp = fopen(va("%s/%d%s", pathBuf, i, ".rpg"), "rb");
//		fp = fopen(va("%s%d%s", PAL_SAVE_PREFIX, i, ".rpg"), "rb");
        if (fp == NULL) {
            wSavedTimes = 0;
        } else {
            fread(&wSavedTimes, sizeof(uint16_t), 1, fp);
            wSavedTimes = SWAP16(wSavedTimes);
            fclose(fp);
        }

        //
        // Draw the number
        //
        PAL_DrawNumber((unsigned int)wSavedTimes, 4, PAL_XY(270, 38 * i - 17), kNumColorYellow, kNumAlignRight);
    }

    VIDEO_UpdateScreen(&rect);

    //
    // Activate the menu
    //
    wItemSelected = PAL_ReadMenu(NULL, rgMenuItem, 5, wDefaultSlot - 1, MENUITEM_COLOR);

    //
    // Delete the boxes
    //
    for (i = 0; i < 5; i++) {
        PAL_DeleteBox(rgpBox[i]);
    }

    VIDEO_UpdateScreen(&rect);

    return wItemSelected;
}

/*++
目的：
显示销售项目菜单。
参数：
没有。
返回值：
没有。
--*/
void PAL_SellMenu(void) {
    uint16_t w;

    while (true) {
        w = PAL_ItemSelectMenu(PAL_SellMenu_OnItemChange, kItemFlagSellable);
        if (w == 0) {
            break;
        }

        if (PAL_ConfirmMenu()) {
            if (PAL_AddItemToInventory(w, -1)) {
                gpGlobals->dwCash += gpGlobals->g.rgObject[w].item.wPrice / 2;
            }
        }
    }
}

/*++
目的：
显示“是或否？”确认框。
参数：
没有。
返回值：
如果用户选择是，则为true；如果选择否，则为false。
--*/
bool PAL_ConfirmMenu(void) {
    LPBOX rgpBox[2];
    MENUITEM rgMenuItem[2];
    int i;
    uint16_t wReturnValue;

    const SDL_Rect rect = {130, 100, 125, 50};

    //
    // Create menu items
    //
    rgMenuItem[0].fEnabled = true;
    rgMenuItem[0].pos = PAL_XY(145, 110);
    rgMenuItem[0].wValue = 0;
    rgMenuItem[0].wNumWord = CONFIRMMENU_LABEL_NO;

    rgMenuItem[1].fEnabled = true;
    rgMenuItem[1].pos = PAL_XY(220, 110);
    rgMenuItem[1].wValue = 1;
    rgMenuItem[1].wNumWord = CONFIRMMENU_LABEL_YES;

    //
    // Create the boxes
    //
    for (i = 0; i < 2; i++) {
        rgpBox[i] = PAL_CreateSingleLineBox(PAL_XY(130 + 75 * i, 100), 2, true);
    }

    VIDEO_UpdateScreen(&rect);

    //
    // Activate the menu
    //
    wReturnValue = PAL_ReadMenu(NULL, rgMenuItem, 2, 0, MENUITEM_COLOR);

    //
    // Delete the boxes
    //
    for (i = 0; i < 2; i++) {
        PAL_DeleteBox(rgpBox[i]);
    }

    VIDEO_UpdateScreen(&rect);

    return (wReturnValue == MENUITEM_VALUE_CANCELLED || wReturnValue == 0) ? false : true;
}

/*++
目的：
显示允许玩家装备指定项目的菜单。
参数：
[IN]wItem-项目的对象ID。
返回值：
没有。
--*/
void PAL_EquipItemMenu(uint16_t wItem) {
    uint8_t bufBackground[320 * 200];
    uint8_t bufImage[2048];
    uint16_t w;
    int iCurrentPlayer, i;
    uint8_t bColor, bSelectedColor;
    uint32_t dwColorChangeTime;

    gpGlobals->wLastUnequippedItem = wItem;

    PAL_MKFDecompressChunk(bufBackground, 320 * 200, EQUIPMENU_BACKGROUND_FBPNUM, gpGlobals->f.fpFBP);

    iCurrentPlayer = 0;
    bSelectedColor = MENUITEM_COLOR_SELECTED_FIRST;
    dwColorChangeTime = SDL_GetTicks() + (600 / MENUITEM_COLOR_SELECTED_TOTALNUM);

    while (true) {
        wItem = gpGlobals->wLastUnequippedItem;

        //
        // Draw the background
        //
        PAL_FBPBlitToSurface(bufBackground, gpScreen);

        //
        // Draw the item picture
        //
        if (PAL_MKFReadChunk(bufImage, 2048, gpGlobals->g.rgObject[wItem].item.wBitmap, gpGlobals->f.fpBALL) > 0) {
            PAL_RLEBlitToSurface(bufImage, gpScreen, PAL_XY(16, 16));
        }

        //
        // Draw the current equipment of the selected player
        //
        w = gpGlobals->rgParty[iCurrentPlayer].wPlayerRole;
        for (i = 0; i < MAX_PLAYER_EQUIPMENTS; i++) {
            if (gpGlobals->g.PlayerRoles.rgwEquipment[i][w] != 0) {
                PAL_DrawText(PAL_GetWord(gpGlobals->g.PlayerRoles.rgwEquipment[i][w]), PAL_XY(130, 11 + i * 22),
                             MENUITEM_COLOR, true, false);
            }
        }

        //
        // Draw the stats of the currently selected player
        //
        PAL_DrawNumber(PAL_GetPlayerAttackStrength(w), 4, PAL_XY(260, 14), kNumColorCyan, kNumAlignRight);
        PAL_DrawNumber(PAL_GetPlayerMagicStrength(w), 4, PAL_XY(260, 36), kNumColorCyan, kNumAlignRight);
        PAL_DrawNumber(PAL_GetPlayerDefense(w), 4, PAL_XY(260, 58), kNumColorCyan, kNumAlignRight);
        PAL_DrawNumber(PAL_GetPlayerDexterity(w), 4, PAL_XY(260, 80), kNumColorCyan, kNumAlignRight);
        PAL_DrawNumber(PAL_GetPlayerFleeRate(w), 4, PAL_XY(260, 102), kNumColorCyan, kNumAlignRight);

        //
        // Draw a box for player selection
        //
        PAL_CreateBox(PAL_XY(2, 95), gpGlobals->wMaxPartyMemberIndex, 2, 0, false);

        //
        // Draw the label of players
        //
        for (i = 0; i <= gpGlobals->wMaxPartyMemberIndex; i++) {
            w = gpGlobals->rgParty[i].wPlayerRole;

            if (iCurrentPlayer == i) {
                if (gpGlobals->g.rgObject[wItem].item.wFlags & (kItemFlagEquipableByPlayerRole_First << w)) {
                    bColor = bSelectedColor;
                } else {
                    bColor = MENUITEM_COLOR_SELECTED_INACTIVE;
                }
            } else {
                if (gpGlobals->g.rgObject[wItem].item.wFlags & (kItemFlagEquipableByPlayerRole_First << w)) {
                    bColor = MENUITEM_COLOR;
                } else {
                    bColor = MENUITEM_COLOR_INACTIVE;
                }
            }

            PAL_DrawText(PAL_GetWord(gpGlobals->g.PlayerRoles.rgwName[w]), PAL_XY(15, 108 + 18 * i), bColor, true,
                         false);
        }

        //
        // Draw the text label and amount of the item
        //
        if (wItem != 0) {
            PAL_DrawText(PAL_GetWord(wItem), PAL_XY(5, 70), MENUITEM_COLOR_CONFIRMED, true, false);
            PAL_DrawNumber(PAL_GetItemAmount(wItem), 2, PAL_XY(65, 73), kNumColorCyan, kNumAlignRight);
        }

        //
        // Update the screen
        //
        VIDEO_UpdateScreen(NULL);

        //
        // Accept input
        //
        PAL_ClearKeyState();

        while (true) {


            //
            // See if we should change the highlight color
            //
            if (SDL_GetTicks() > dwColorChangeTime) {
                if ((uint16_t)bSelectedColor + 1 >=
                    (uint16_t)MENUITEM_COLOR_SELECTED_FIRST + MENUITEM_COLOR_SELECTED_TOTALNUM) {
                    bSelectedColor = MENUITEM_COLOR_SELECTED_FIRST;
                } else {
                    bSelectedColor++;
                }

                dwColorChangeTime = SDL_GetTicks() + (600 / MENUITEM_COLOR_SELECTED_TOTALNUM);

                //
                // Redraw the selected item if needed.
                //
                w = gpGlobals->rgParty[iCurrentPlayer].wPlayerRole;

                if (gpGlobals->g.rgObject[wItem].item.wFlags & (kItemFlagEquipableByPlayerRole_First << w)) {
                    PAL_DrawText(PAL_GetWord(gpGlobals->g.PlayerRoles.rgwName[w]),
                                 PAL_XY(15, 108 + 18 * iCurrentPlayer), bSelectedColor, true, true);
                }
            }

            if (g_InputState.dwKeyPress != 0) {
                break;
            }

            SDL_Delay(5);
        }

        if (wItem == 0) {
            return;
        }

        if (g_InputState.dwKeyPress & (kKeyUp | kKeyLeft)) {
            iCurrentPlayer--;
            if (iCurrentPlayer < 0) {
                iCurrentPlayer = 0;
            }
        } else if (g_InputState.dwKeyPress & (kKeyDown | kKeyRight)) {
            iCurrentPlayer++;
            if (iCurrentPlayer > gpGlobals->wMaxPartyMemberIndex) {
                iCurrentPlayer = gpGlobals->wMaxPartyMemberIndex;
            }
        } else if (g_InputState.dwKeyPress & kKeyMenu) {
            return;
        } else if (g_InputState.dwKeyPress & kKeySearch) {
            w = gpGlobals->rgParty[iCurrentPlayer].wPlayerRole;

            if (gpGlobals->g.rgObject[wItem].item.wFlags & (kItemFlagEquipableByPlayerRole_First << w)) {
                //
                // Run the equip script
                //
                gpGlobals->g.rgObject[wItem].item.wScriptOnEquip = PAL_RunTriggerScript(
                    gpGlobals->g.rgObject[wItem].item.wScriptOnEquip, gpGlobals->rgParty[iCurrentPlayer].wPlayerRole);
            }
        }
    }
}

/*++
目的：
展示魔法菜单。
参数：
没有。
返回值：
没有。
--*/
void PAL_InGameMagicMenu(void) {
    MENUITEM rgMenuItem[MAX_PLAYERS_IN_PARTY];
    int i, y;
    static uint16_t w;
    uint16_t wMagic;
    const SDL_Rect rect = {35, 62, 95, 90};

    //
    // Draw the player info boxes
    //
    y = 45;

    if (gpGlobals->wMaxPartyMemberIndex >= 3) {
        y = 10;
    }

    for (i = 0; i <= gpGlobals->wMaxPartyMemberIndex; i++) {
        PAL_PlayerInfoBox(PAL_XY(y, 165), gpGlobals->rgParty[i].wPlayerRole, 100, TIMEMETER_COLOR_DEFAULT, true);
        y += 78;
    }

    y = 75;

    //
    // Generate one menu items for each player in the party
    //
    for (i = 0; i <= gpGlobals->wMaxPartyMemberIndex; i++) {
        assert(i <= MAX_PLAYERS_IN_PARTY);

        rgMenuItem[i].wValue = i;
        rgMenuItem[i].wNumWord = gpGlobals->g.PlayerRoles.rgwName[gpGlobals->rgParty[i].wPlayerRole];
        rgMenuItem[i].fEnabled = (gpGlobals->g.PlayerRoles.rgwHP[gpGlobals->rgParty[i].wPlayerRole] > 0);
        rgMenuItem[i].pos = PAL_XY(48, y);

        y += 18;
    }

    //
    // Draw the box
    //
    PAL_CreateBox(PAL_XY(35, 62), gpGlobals->wMaxPartyMemberIndex, 2, 0, false);
    VIDEO_UpdateScreen(&rect);

    w = PAL_ReadMenu(NULL, rgMenuItem, gpGlobals->wMaxPartyMemberIndex + 1, w, MENUITEM_COLOR);

    if (w == MENUITEM_VALUE_CANCELLED) {
        return;
    }

    wMagic = 0;

    while (true) {
        wMagic = PAL_MagicSelectionMenu(gpGlobals->rgParty[w].wPlayerRole, false, wMagic);
        if (wMagic == 0) {
            break;
        }

        if (gpGlobals->g.rgObject[wMagic].magic.wFlags & kMagicFlagApplyToAll) {
            gpGlobals->g.rgObject[wMagic].magic.wScriptOnUse =
                PAL_RunTriggerScript(gpGlobals->g.rgObject[wMagic].magic.wScriptOnUse, 0);

            if (g_fScriptSuccess) {
                gpGlobals->g.rgObject[wMagic].magic.wScriptOnSuccess =
                    PAL_RunTriggerScript(gpGlobals->g.rgObject[wMagic].magic.wScriptOnSuccess, 0);

                gpGlobals->g.PlayerRoles.rgwMP[gpGlobals->rgParty[w].wPlayerRole] -=
                    gpGlobals->g.lprgMagic[gpGlobals->g.rgObject[wMagic].magic.wMagicNumber].wCostMP;
            }

            if (gpGlobals->fNeedToFadeIn) {
                PAL_FadeIn(gpGlobals->wNumPalette, gpGlobals->fNightPalette, 1);
                gpGlobals->fNeedToFadeIn = false;
            }
        } else {
            //
            // Need to select which player to use the magic on.
            //
            uint16_t wPlayer = 0;
            SDL_Rect rect;

            while (wPlayer != MENUITEM_VALUE_CANCELLED) {
                //
                // Redraw the player info boxes first
                //
                y = 45;

                for (i = 0; i <= gpGlobals->wMaxPartyMemberIndex; i++) {
                    PAL_PlayerInfoBox(PAL_XY(y, 165), gpGlobals->rgParty[i].wPlayerRole, 100, TIMEMETER_COLOR_DEFAULT,
                                      true);
                    y += 78;
                }

                //
                // Draw the cursor on the selected item
                //
                rect.x = 70 + 78 * wPlayer;
                rect.y = 193;
                rect.w = 9;
                rect.h = 6;

                PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_CURSOR), gpScreen,
                                     PAL_XY(rect.x, rect.y));

                VIDEO_UpdateScreen(&rect);

                while (true) {
                    PAL_ClearKeyState();

                    if (g_InputState.dwKeyPress & kKeyMenu) {
                        wPlayer = MENUITEM_VALUE_CANCELLED;
                        break;
                    } else if (g_InputState.dwKeyPress & kKeySearch) {
                        gpGlobals->g.rgObject[wMagic].magic.wScriptOnUse = PAL_RunTriggerScript(
                            gpGlobals->g.rgObject[wMagic].magic.wScriptOnUse, gpGlobals->rgParty[wPlayer].wPlayerRole);

                        if (g_fScriptSuccess) {
                            gpGlobals->g.rgObject[wMagic].magic.wScriptOnSuccess =
                                PAL_RunTriggerScript(gpGlobals->g.rgObject[wMagic].magic.wScriptOnSuccess,
                                                     gpGlobals->rgParty[wPlayer].wPlayerRole);

                            if (g_fScriptSuccess) {
                                gpGlobals->g.PlayerRoles.rgwMP[gpGlobals->rgParty[w].wPlayerRole] -=
                                    gpGlobals->g.lprgMagic[gpGlobals->g.rgObject[wMagic].magic.wMagicNumber].wCostMP;

                                //
                                // Check if we have run out of MP
                                //
                                if (gpGlobals->g.PlayerRoles.rgwMP[gpGlobals->rgParty[w].wPlayerRole] <
                                    gpGlobals->g.lprgMagic[gpGlobals->g.rgObject[wMagic].magic.wMagicNumber].wCostMP) {
                                    //
                                    // Don't go further if run out of MP
                                    //
                                    wPlayer = MENUITEM_VALUE_CANCELLED;
                                }
                            }
                        }

                        break;
                    } else if (g_InputState.dwKeyPress & (kKeyLeft | kKeyUp)) {
                        if (wPlayer > 0) {
                            wPlayer--;
                            break;
                        }
                    } else if (g_InputState.dwKeyPress & (kKeyRight | kKeyDown)) {
                        if (wPlayer < gpGlobals->wMaxPartyMemberIndex) {
                            wPlayer++;
                            break;
                        }
                    }

                    SDL_Delay(5);
                }
            }
        }

        //
        // Redraw the player info boxes
        //
        y = 45;

        for (i = 0; i <= gpGlobals->wMaxPartyMemberIndex; i++) {
            PAL_PlayerInfoBox(PAL_XY(y, 165), gpGlobals->rgParty[i].wPlayerRole, 100, TIMEMETER_COLOR_DEFAULT, true);
            y += 78;
        }
    }
}

/*++
目的：
显示游戏内主菜单。
参数：
没有。
返回值：
没有。
--*/
void PAL_InGameMenu(void) {
    LPBOX lpCashBox, lpMenuBox;
    uint16_t wReturnValue;
    const SDL_Rect rect = {0, 0, 150, 185};

    //
    // Create menu items
    //
    MENUITEM rgMainMenuItem[4] = {
        // value  label                      enabled   pos
        {1, GAMEMENU_LABEL_STATUS, true, PAL_XY(16, 50)},
        {2, GAMEMENU_LABEL_MAGIC, true, PAL_XY(16, 50 + 18)},
        {3, GAMEMENU_LABEL_INVENTORY, true, PAL_XY(16, 50 + 36)},
        {4, GAMEMENU_LABEL_SYSTEM, true, PAL_XY(16, 50 + 54)},
    };

    //
    // Display the cash amount.
    //
    lpCashBox = PAL_ShowCash(gpGlobals->dwCash);

    //
    // Create the menu box.
    //
    lpMenuBox = PAL_CreateBox(PAL_XY(3, 37), 3, 1, 0, true);
    VIDEO_UpdateScreen(&rect);

    //
    // Process the menu
    //
    while (true) {
        wReturnValue =
            PAL_ReadMenu(PAL_InGameMenu_OnItemChange, rgMainMenuItem, 4, gpGlobals->iCurMainMenuItem, MENUITEM_COLOR);

        if (wReturnValue == MENUITEM_VALUE_CANCELLED) {
            break;
        }

        switch (wReturnValue) {
        case 1:
            //
            // Status
            //
            PAL_PlayerStatus();
            goto out;

        case 2:
            //
            // Magic
            //
            PAL_InGameMagicMenu();
            goto out;

        case 3:
            //
            // Inventory
            //
            PAL_InventoryMenu();
            goto out;

        case 4:
            //
            // System
            //
            if (PAL_SystemMenu()) {
                goto out;
            }
            break;
        }
    }

out:
    //
    // Remove the boxes.
    //
    PAL_DeleteBox(lpCashBox);
    PAL_DeleteBox(lpMenuBox);

    VIDEO_UpdateScreen(&rect);
}

/*++
目的：
在屏幕左上角显示现金金额。
参数：
[IN]dwCash-现金金额。
返回值：
指向已保存屏幕部分的指针。
--*/
LPBOX
PAL_ShowCash(uint32_t dwCash) {
    LPBOX lpBox;

    //
    // Create the box.
    //
    lpBox = PAL_CreateSingleLineBox(PAL_XY(0, 0), 5, true);
    if (lpBox == NULL) {
        return NULL;
    }

    //
    // Draw the text label.
    //
    PAL_DrawText(PAL_GetWord(CASH_LABEL), PAL_XY(10, 10), 0, false, false);

    //
    // Draw the cash amount.
    //
    PAL_DrawNumber(dwCash, 6, PAL_XY(49, 14), kNumColorYellow, kNumAlignRight);

    return lpBox;
}

/*++
目的：
当用户在游戏菜单中选择另一个项目时，具有回调功能。
参数：
[IN]wCurrentItem-当前选定的项目。
返回值：
没有。
--*/
static void PAL_InGameMenu_OnItemChange(uint16_t wCurrentItem) { gpGlobals->iCurMainMenuItem = wCurrentItem - 1; }

/*++
目的：
显示玩家状态。
参数：
没有。
返回值：
没有。
--*/
void PAL_PlayerStatus(void) {
    uint8_t bufBackground[320 * 200];
    uint8_t bufImage[16384];
    int iCurrent;
    int iPlayerRole;
    int i, y;
    uint16_t w;

    const int rgEquipPos[MAX_PLAYER_EQUIPMENTS][2] = {{190, 0},   {248, 40},  {252, 102},
                                                      {202, 134}, {142, 142}, {82, 126}};

    PAL_MKFDecompressChunk(bufBackground, 320 * 200, STATUS_BACKGROUND_FBPNUM, gpGlobals->f.fpFBP);
    iCurrent = 0;

    while (iCurrent >= 0 && iCurrent <= gpGlobals->wMaxPartyMemberIndex) {
        iPlayerRole = gpGlobals->rgParty[iCurrent].wPlayerRole;

        //
        // Draw the background image
        //
        PAL_FBPBlitToSurface(bufBackground, gpScreen);

        //
        // Draw the text labels
        //
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_EXP), PAL_XY(6, 6), MENUITEM_COLOR, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_LEVEL), PAL_XY(6, 32), MENUITEM_COLOR, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_HP), PAL_XY(6, 54), MENUITEM_COLOR, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_MP), PAL_XY(6, 76), MENUITEM_COLOR, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_ATTACKPOWER), PAL_XY(6, 98), MENUITEM_COLOR, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_MAGICPOWER), PAL_XY(6, 118), MENUITEM_COLOR, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_RESISTANCE), PAL_XY(6, 138), MENUITEM_COLOR, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_DEXTERITY), PAL_XY(6, 158), MENUITEM_COLOR, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_FLEERATE), PAL_XY(6, 178), MENUITEM_COLOR, true, false);

        PAL_DrawText(PAL_GetWord(gpGlobals->g.PlayerRoles.rgwName[iPlayerRole]), PAL_XY(110, 8),
                     MENUITEM_COLOR_CONFIRMED, true, false);

        //
        // Draw the stats
        //
        PAL_DrawNumber(gpGlobals->Exp.rgPrimaryExp[iPlayerRole].wExp, 5, PAL_XY(58, 6), kNumColorYellow,
                       kNumAlignRight);

        PAL_DrawNumber(PAL_New_GetLevelUpExp(gpGlobals->g.PlayerRoles.rgwLevel[iPlayerRole]), 5, PAL_XY(58, 15),
                       kNumColorCyan, kNumAlignRight);
        PAL_DrawNumber(gpGlobals->g.PlayerRoles.rgwLevel[iPlayerRole], 3, PAL_XY(48, 35), kNumColorYellow,
                       kNumAlignRight);

        PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_SLASH), gpScreen, PAL_XY(65, 58));
        PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_SLASH), gpScreen, PAL_XY(65, 80));
        PAL_DrawNumber(gpGlobals->g.PlayerRoles.rgwHP[iPlayerRole], 4, PAL_XY(42, 56), kNumColorYellow, kNumAlignRight);
        PAL_DrawNumber(gpGlobals->g.PlayerRoles.rgwMaxHP[iPlayerRole], 4, PAL_XY(63, 61), kNumColorBlue,
                       kNumAlignRight);
        PAL_DrawNumber(gpGlobals->g.PlayerRoles.rgwMP[iPlayerRole], 4, PAL_XY(42, 78), kNumColorYellow, kNumAlignRight);
        PAL_DrawNumber(gpGlobals->g.PlayerRoles.rgwMaxMP[iPlayerRole], 4, PAL_XY(63, 83), kNumColorBlue,
                       kNumAlignRight);

        PAL_DrawNumber(PAL_GetPlayerAttackStrength(iPlayerRole), 4, PAL_XY(42, 102), kNumColorYellow, kNumAlignRight);
        PAL_DrawNumber(PAL_GetPlayerMagicStrength(iPlayerRole), 4, PAL_XY(42, 122), kNumColorYellow, kNumAlignRight);
        PAL_DrawNumber(PAL_GetPlayerDefense(iPlayerRole), 4, PAL_XY(42, 142), kNumColorYellow, kNumAlignRight);
        PAL_DrawNumber(PAL_GetPlayerDexterity(iPlayerRole), 4, PAL_XY(42, 162), kNumColorYellow, kNumAlignRight);
        PAL_DrawNumber(PAL_GetPlayerFleeRate(iPlayerRole), 4, PAL_XY(42, 182), kNumColorYellow, kNumAlignRight);

        //
        // Draw the equipments
        //
        for (i = 0; i < MAX_PLAYER_EQUIPMENTS; i++) {
            w = gpGlobals->g.PlayerRoles.rgwEquipment[i][iPlayerRole];

            if (w == 0) {
                continue;
            }

            //
            // Draw the image
            //
            if (PAL_MKFReadChunk(bufImage, 16384, gpGlobals->g.rgObject[w].item.wBitmap, gpGlobals->f.fpBALL) > 0) {
                PAL_RLEBlitToSurface(bufImage, gpScreen, PAL_XY(rgEquipPos[i][0], rgEquipPos[i][1]));
            }

            //
            // Draw the text label
            //
            PAL_DrawText(PAL_GetWord(w), PAL_XY(rgEquipPos[i][0] + 5, rgEquipPos[i][1] + 38), STATUS_COLOR_EQUIPMENT,
                         true, false);
        }

        //
        // Draw the image of player role
        //
        if (PAL_MKFReadChunk(bufImage, 16384, gpGlobals->g.PlayerRoles.rgwAvatar[iPlayerRole], gpGlobals->f.fpRGM) >
            0) {
            PAL_RLEBlitToSurface(bufImage, gpScreen, PAL_XY(110, 30));
        }

        //
        // Draw all poisons
        // 将毒的名称写在状态栏里
        y = 58;

#ifdef POISON_STATUS_EXPAND
        int wPoisonIntensity = 0;
#endif

        for (i = 0; i < MAX_POISONS; i++) {
            w = gpGlobals->rgPoisonStatus[i][iCurrent].wPoisonID;

            if (w != 0 && gpGlobals->g.rgObject[w].poison.wPoisonLevel <= MAX_POISON_LEVEL) {
                if (i > 7) {
                    if (i == 8) {
                        y = 58;
                    }
                    PAL_DrawText(PAL_GetWord(w), PAL_XY(260, y), (uint8_t)(gpGlobals->g.rgObject[w].poison.wColor + 10),
                                 true, false);

#ifdef POISON_STATUS_EXPAND
                    wPoisonIntensity = gpGlobals->rgPoisonStatus[i][iCurrent].wPoisonIntensity;
                    if (wPoisonIntensity != 0) {
                        PAL_DrawNumber(wPoisonIntensity, 2, PAL_XY(310, y + 4), kNumColorYellow, kNumAlignRight);
                    }
#endif

                    y += 18;
                } else {
                    PAL_DrawText(PAL_GetWord(w), PAL_XY(185, y), (uint8_t)(gpGlobals->g.rgObject[w].poison.wColor + 10),
                                 true, false);

#ifdef POISON_STATUS_EXPAND
                    wPoisonIntensity = gpGlobals->rgPoisonStatus[i][iCurrent].wPoisonIntensity;
                    if (wPoisonIntensity != 0) {
                        PAL_DrawNumber(wPoisonIntensity, 2, PAL_XY(235, y + 4), kNumColorYellow, kNumAlignRight);
                    }
#endif
                    y += 18;
                }
            }
        }

        //
        // Update the screen
        //
        VIDEO_UpdateScreen(NULL);

        //
        // Wait for input
        //
        PAL_ClearKeyState();

        while (true) {
            UTIL_Delay(5);

            if (g_InputState.dwKeyPress & kKeyMenu) {
                iCurrent = -1;
                break;
            } else if (g_InputState.dwKeyPress & (kKeyLeft | kKeyUp)) {
                iCurrent--;
                break;
            } else if (g_InputState.dwKeyPress & (kKeyRight | kKeyDown | kKeySearch)) {
                iCurrent++;
                break;
            }
        }
    }
}

/*++
目的：

显示库存菜单。

参数：

没有。

返回值：

没有。

--*/
static void PAL_InventoryMenu(void) {
    static uint16_t w = 0;
    const SDL_Rect rect = {30, 60, 75, 60};

    MENUITEM rgMenuItem[2] = {
        // value  label                     enabled   pos
        {1, INVMENU_LABEL_USE, true, PAL_XY(43, 73)},
        {2, INVMENU_LABEL_EQUIP, true, PAL_XY(43, 73 + 18)},
    };

    PAL_CreateBox(PAL_XY(30, 60), 1, 1, 0, false);
    VIDEO_UpdateScreen(&rect);

    w = PAL_ReadMenu(NULL, rgMenuItem, 2, w - 1, MENUITEM_COLOR);

#ifdef SORT_INVENTORY
    PAL_New_SortInventory();
#endif

    switch (w) {
    case 1:
        PAL_GameUseItem();
        break;

    case 2:
        PAL_GameEquipItem();
        break;
    }
}

/*++
目的：

显示使用项目菜单。

参数：

[IN]wItemToUse-要使用的项的对象ID。

返回值：

要在其上使用该项目的选定玩家。
如果用户取消，则MENUITEM_VALUE_CANCELLED。

--*/
uint16_t PAL_ItemUseMenu(uint16_t wItemToUse) {
    uint8_t bColor, bSelectedColor;
    uint8_t bufImage[2048];
    uint32_t dwColorChangeTime;
    static uint16_t wSelectedPlayer = 0;
    SDL_Rect rect = {110, 2, 200, 180};
    int i;

    bSelectedColor = MENUITEM_COLOR_SELECTED_FIRST;
    dwColorChangeTime = 0;

    while (true) {
        if (wSelectedPlayer > gpGlobals->wMaxPartyMemberIndex) {
            wSelectedPlayer = 0;
        }

        //
        // Draw the box
        //
        PAL_CreateBox(PAL_XY(110, 2), 7, 9, 0, false);

        //
        // Draw the stats of the selected player
        //
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_LEVEL), PAL_XY(200, 16), ITEMUSEMENU_COLOR_STATLABEL, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_HP), PAL_XY(200, 34), ITEMUSEMENU_COLOR_STATLABEL, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_MP), PAL_XY(200, 52), ITEMUSEMENU_COLOR_STATLABEL, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_ATTACKPOWER), PAL_XY(200, 70), ITEMUSEMENU_COLOR_STATLABEL, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_MAGICPOWER), PAL_XY(200, 88), ITEMUSEMENU_COLOR_STATLABEL, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_RESISTANCE), PAL_XY(200, 106), ITEMUSEMENU_COLOR_STATLABEL, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_DEXTERITY), PAL_XY(200, 124), ITEMUSEMENU_COLOR_STATLABEL, true, false);
        PAL_DrawText(PAL_GetWord(STATUS_LABEL_FLEERATE), PAL_XY(200, 142), ITEMUSEMENU_COLOR_STATLABEL, true, false);

        i = gpGlobals->rgParty[wSelectedPlayer].wPlayerRole;

        PAL_DrawNumber(gpGlobals->g.PlayerRoles.rgwLevel[i], 4, PAL_XY(240, 20), kNumColorYellow, kNumAlignRight);

        PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_SLASH), gpScreen, PAL_XY(263, 38));
        PAL_DrawNumber(gpGlobals->g.PlayerRoles.rgwMaxHP[i], 4, PAL_XY(261, 40), kNumColorBlue, kNumAlignRight);
        PAL_DrawNumber(gpGlobals->g.PlayerRoles.rgwHP[i], 4, PAL_XY(240, 37), kNumColorYellow, kNumAlignRight);

        PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_SLASH), gpScreen, PAL_XY(263, 56));
        PAL_DrawNumber(gpGlobals->g.PlayerRoles.rgwMaxMP[i], 4, PAL_XY(261, 58), kNumColorBlue, kNumAlignRight);
        PAL_DrawNumber(gpGlobals->g.PlayerRoles.rgwMP[i], 4, PAL_XY(240, 55), kNumColorYellow, kNumAlignRight);

        PAL_DrawNumber(PAL_GetPlayerAttackStrength(i), 4, PAL_XY(240, 74), kNumColorYellow, kNumAlignRight);
        PAL_DrawNumber(PAL_GetPlayerMagicStrength(i), 4, PAL_XY(240, 92), kNumColorYellow, kNumAlignRight);
        PAL_DrawNumber(PAL_GetPlayerDefense(i), 4, PAL_XY(240, 110), kNumColorYellow, kNumAlignRight);
        PAL_DrawNumber(PAL_GetPlayerDexterity(i), 4, PAL_XY(240, 128), kNumColorYellow, kNumAlignRight);
        PAL_DrawNumber(PAL_GetPlayerFleeRate(i), 4, PAL_XY(240, 146), kNumColorYellow, kNumAlignRight);

        //
        // Draw the names of the players in the party
        //
        for (i = 0; i <= gpGlobals->wMaxPartyMemberIndex; i++) {
            if (i == wSelectedPlayer) {
                bColor = bSelectedColor;
            } else {
                bColor = MENUITEM_COLOR;
            }

            PAL_DrawText(PAL_GetWord(gpGlobals->g.PlayerRoles.rgwName[gpGlobals->rgParty[i].wPlayerRole]),
                         PAL_XY(125, 16 + 20 * i), bColor, true, false);
        }

        PAL_RLEBlitToSurface(PAL_SpriteGetFrame(gpSpriteUI, SPRITENUM_ITEMBOX), gpScreen, PAL_XY(120, 80));

        i = PAL_GetItemAmount(wItemToUse);

        if (i > 0) {
            //
            // Draw the picture of the item
            //
            if (PAL_MKFReadChunk(bufImage, 2048, gpGlobals->g.rgObject[wItemToUse].item.wBitmap, gpGlobals->f.fpBALL) >
                0) {
                PAL_RLEBlitToSurface(bufImage, gpScreen, PAL_XY(127, 88));
            }

            //
            // Draw the amount and label of the item
            //
            PAL_DrawText(PAL_GetWord(wItemToUse), PAL_XY(116, 143), STATUS_COLOR_EQUIPMENT, true, false);
            PAL_DrawNumber(i, 2, PAL_XY(170, 133), kNumColorCyan, kNumAlignRight);
        }

        //
        // Update the screen area
        //
        VIDEO_UpdateScreen(&rect);

        //
        // Wait for key
        //
        PAL_ClearKeyState();

        while (true) {
            //
            // See if we should change the highlight color
            //
            if (SDL_GetTicks() > dwColorChangeTime) {
                if ((uint16_t)bSelectedColor + 1 >=
                    (uint16_t)MENUITEM_COLOR_SELECTED_FIRST + MENUITEM_COLOR_SELECTED_TOTALNUM) {
                    bSelectedColor = MENUITEM_COLOR_SELECTED_FIRST;
                } else {
                    bSelectedColor++;
                }

                dwColorChangeTime = SDL_GetTicks() + (600 / MENUITEM_COLOR_SELECTED_TOTALNUM);

                //
                // Redraw the selected item.
                //
                PAL_DrawText(
                    PAL_GetWord(gpGlobals->g.PlayerRoles.rgwName[gpGlobals->rgParty[wSelectedPlayer].wPlayerRole]),
                    PAL_XY(125, 16 + 20 * wSelectedPlayer), bSelectedColor, false, true);
            }


            if (g_InputState.dwKeyPress != 0) {
                break;
            }

            SDL_Delay(5);
        }

        if (i <= 0) {
            return MENUITEM_VALUE_CANCELLED;
        }

        if (g_InputState.dwKeyPress & (kKeyUp | kKeyLeft)) {
            wSelectedPlayer--;
        } else if (g_InputState.dwKeyPress & (kKeyDown | kKeyRight)) {
            if (wSelectedPlayer < gpGlobals->wMaxPartyMemberIndex) {
                wSelectedPlayer++;
            }
        } else if (g_InputState.dwKeyPress & kKeyMenu) {
            break;
        } else if (g_InputState.dwKeyPress & kKeySearch) {
            return gpGlobals->rgParty[wSelectedPlayer].wPlayerRole;
        }
    }

    return MENUITEM_VALUE_CANCELLED;
}

/*++
目的：
当用户在系统菜单中选择另一个项目时，具有回调功能。
参数：
[IN]wCurrentItem-当前选定的项目。
返回值：
没有。
--*/
static void PAL_SystemMenu_OnItemChange(uint16_t wCurrentItem) { gpGlobals->iCurSystemMenuItem = wCurrentItem - 1; }
/*++
目的：
显示系统菜单。
参数：
没有。
返回值：
如果用户在菜单中进行了某些操作，则为true，如果用户取消，则为false。
--*/
static bool PAL_SystemMenu(void) {
    LPBOX lpMenuBox;
    uint16_t wReturnValue;
    int iSlot, i, iSavedTimes;
    FILE *fp;
    const SDL_Rect rect = {40, 60, 100, 135};

    //
    // Create menu items
    //
#ifdef PAL_CLASSIC
    MENUITEM rgSystemMenuItem[5] = {
        // value  label                      enabled   pos
        {1, SYSMENU_LABEL_SAVE, true, PAL_XY(53, 72)},       {2, SYSMENU_LABEL_LOAD, true, PAL_XY(53, 72 + 18)},
        {3, SYSMENU_LABEL_MUSIC, true, PAL_XY(53, 72 + 36)}, {4, SYSMENU_LABEL_SOUND, true, PAL_XY(53, 72 + 54)},
        {5, SYSMENU_LABEL_QUIT, true, PAL_XY(53, 72 + 72)},
    };
#else
    MENUITEM rgSystemMenuItem[6] = {
        // value  label                      enabled   pos
        {1, SYSMENU_LABEL_SAVE, true, PAL_XY(53, 72)},
        {2, SYSMENU_LABEL_LOAD, true, PAL_XY(53, 72 + 18)},
        {3, SYSMENU_LABEL_MUSIC, true, PAL_XY(53, 72 + 36)},
        {4, SYSMENU_LABEL_SOUND, true, PAL_XY(53, 72 + 54)},
        {5, SYSMENU_LABEL_BATTLEMODE, true, PAL_XY(53, 72 + 72)},
        {6, SYSMENU_LABEL_QUIT, true, PAL_XY(53, 72 + 90)},
    };
#endif

    //
    // Create the menu box.
    //
#ifdef PAL_CLASSIC
    lpMenuBox = PAL_CreateBox(PAL_XY(40, 60), 4, 3, 0, true);
#else
    lpMenuBox = PAL_CreateBox(PAL_XY(40, 60), 5, 3, 0, true);
#endif
    VIDEO_UpdateScreen(&rect);

    //
    // Perform the menu.
    //
#ifdef PAL_CLASSIC
    wReturnValue =
        PAL_ReadMenu(PAL_SystemMenu_OnItemChange, rgSystemMenuItem, 5, gpGlobals->iCurSystemMenuItem, MENUITEM_COLOR);
#else
    wReturnValue =
        PAL_ReadMenu(PAL_SystemMenu_OnItemChange, rgSystemMenuItem, 6, gpGlobals->iCurSystemMenuItem, MENUITEM_COLOR);
#endif

    if (wReturnValue == MENUITEM_VALUE_CANCELLED) {
        //
        // User cancelled the menu
        //
        PAL_DeleteBox(lpMenuBox);
        VIDEO_UpdateScreen(&rect);
        return false;
    }

    switch (wReturnValue) {
    case 1:
        //
        // Save game
        //
        iSlot = PAL_SaveSlotMenu(gpGlobals->bCurrentSaveSlot);

        if (iSlot != MENUITEM_VALUE_CANCELLED) {
            gpGlobals->bCurrentSaveSlot = (uint8_t)iSlot;

            iSavedTimes = 0;
            for (i = 1; i <= 5; i++) {
                fp = fopen(va("%s/%d%s", pathBuf, i, ".rpg"), "rb");
//					fp = fopen(va("%s%d%s", PAL_SAVE_PREFIX, i, ".rpg"), "rb");
                if (fp != NULL) {
                    uint16_t wSavedTimes;
                    fread(&wSavedTimes, sizeof(uint16_t), 1, fp);
                    fclose(fp);
                    wSavedTimes = SWAP16(wSavedTimes);
                    if ((int)wSavedTimes > iSavedTimes) {
                        iSavedTimes = wSavedTimes;
                    }
                }
            }
            PAL_SaveGame(va("%s/%d%s", pathBuf, iSlot, ".rpg"), iSavedTimes + 1);
        }
        break;

    case 2:
        //
        // Load game
        //
        iSlot = PAL_SaveSlotMenu(gpGlobals->bCurrentSaveSlot);
        if (iSlot != MENUITEM_VALUE_CANCELLED) {
            PAL_PlayMUS(0, false, 1);
            PAL_FadeOut(1);
            PAL_InitGameData(iSlot);
        }
        break;

    case 3:
        //
        // Music
        //
        g_fNoMusic = !PAL_SwitchMenu(!g_fNoMusic);
#ifdef PAL_HAS_NATIVEMIDI
        if (g_fUseMidi) {
            if (g_fNoMusic) {
                PAL_PlayMUS(0, false, 0);
            } else {
                PAL_PlayMUS(gpGlobals->wNumMusic, true, 0);
            }
        }
#endif
        break;

    case 4:
        //
        // Sound
        //
        g_fNoSound = !PAL_SwitchMenu(!g_fNoSound);
        break;

#ifndef PAL_CLASSIC
    case 5:
        //
        // Battle Mode
        //
        PAL_BattleSpeedMenu();
        break;

    case 6:
#else
    case 5:
#endif
        //
        // Quit
        //
        if (PAL_ConfirmMenu()) {
            PAL_PlayMUS(0, false, 2);
            PAL_FadeOut(2);
//            PAL_Shutdown();
            exit(0);
        }
        break;
    }

    PAL_DeleteBox(lpMenuBox);
    return true;
}

/*++
目的：
显示“启用/禁用”选择框。
参数：
[IN]fEnabled-该选项最初是否启用。
返回值：
如果用户选择“启用”，则为true，如果选择“禁用”，则是false。
--*/
bool PAL_SwitchMenu(bool fEnabled) {
    LPBOX rgpBox[2];
    MENUITEM rgMenuItem[2];
    int i;
    uint16_t wReturnValue;
    const SDL_Rect rect = {130, 100, 125, 50};

    //
    // Create menu items
    //
    rgMenuItem[0].fEnabled = true;
    rgMenuItem[0].pos = PAL_XY(145, 110);
    rgMenuItem[0].wValue = 0;
    rgMenuItem[0].wNumWord = SWITCHMENU_LABEL_DISABLE;

    rgMenuItem[1].fEnabled = true;
    rgMenuItem[1].pos = PAL_XY(220, 110);
    rgMenuItem[1].wValue = 1;
    rgMenuItem[1].wNumWord = SWITCHMENU_LABEL_ENABLE;

    //
    // Create the boxes
    //
    for (i = 0; i < 2; i++) {
        rgpBox[i] = PAL_CreateSingleLineBox(PAL_XY(130 + 75 * i, 100), 2, true);
    }

    VIDEO_UpdateScreen(&rect);

    //
    // Activate the menu
    //
    wReturnValue = PAL_ReadMenu(NULL, rgMenuItem, 2, fEnabled ? 1 : 0, MENUITEM_COLOR);

    //
    // Delete the boxes
    //
    for (i = 0; i < 2; i++) {
        PAL_DeleteBox(rgpBox[i]);
    }

    VIDEO_UpdateScreen(&rect);

    if (wReturnValue == MENUITEM_VALUE_CANCELLED) {
        return fEnabled;
    }

    return (wReturnValue == 0) ? false : true;
}