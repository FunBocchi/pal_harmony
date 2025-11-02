//
// Created on 2025/10/13.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".
#include "ui.h"
#include "global.h"
#include "input.h"
#include "util.h"
#include <cstdint>


unsigned char *gpSpriteUI = NULL;
/*++
目的：
初始化UI子系统。
参数：

没有。

返回值：

0=成功，-1=失败。

--*/
int PAL_InitUI(void) {
    int iSize;

    //
    // Load the UI sprite.
    //
    iSize = PAL_MKFGetChunkSize(CHUNKNUM_SPRITEUI, gpGlobals->f.fpDATA);
    if (iSize < 0) {
        return -1;
    }

    gpSpriteUI = (unsigned char *)calloc(1, iSize);
    if (gpSpriteUI == NULL) {
        return -1;
    }

    PAL_MKFReadChunk(gpSpriteUI, iSize, CHUNKNUM_SPRITEUI, gpGlobals->f.fpDATA);

    return 0;
}
/*++
目的：
关闭UI子系统。
参数：
没有。
返回值：
没有。
--*/
void PAL_FreeUI(void) {
    if (gpSpriteUI != NULL) {
        free(gpSpriteUI);
        gpSpriteUI = NULL;
    }
}

/*++ 验证通过2025-10-18 朝闻
目的：
在屏幕上创建一个框。
参数：
[IN]位置-盒子的位置。
[IN]nRows-框的行数。
[IN]nColumns-框的列数。
[IN]iStyle-框的样式（0或1）。
[IN]fSaveScreen-是否保存已使用的屏幕区域。
返回值：
指向BOX结构的指针。如果失败，则返回NULL。
如果fSaveScreen为false，则始终返回NULL。
--*/
LPBOX
PAL_CreateBox(uint32_t pos, int nRows, int nColumns, int iStyle, bool fSaveScreen) {
    int i, j, x, m, n;
    const uint8_t *rglpBorderBitmap[3][3];
    LPBOX lpBox = NULL;
    SDL_Surface *save;
    SDL_Rect rect;

    //
    // Get the bitmaps
    //
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            rglpBorderBitmap[i][j] = PAL_SpriteGetFrame(gpSpriteUI, i * 3 + j + iStyle * 9);
        }
    }

    rect.x = PAL_X(pos);
    rect.y = PAL_Y(pos);
    rect.w = 0;
    rect.h = 0;

    //
    // Get the total width and total height of the box
    //
    for (i = 0; i < 3; i++) {
        if (i == 1) {
            rect.w += PAL_RLEGetWidth(rglpBorderBitmap[0][i]) * nColumns;
            rect.h += PAL_RLEGetHeight(rglpBorderBitmap[i][0]) * nRows;
        } else {
            rect.w += PAL_RLEGetWidth(rglpBorderBitmap[0][i]);
            rect.h += PAL_RLEGetHeight(rglpBorderBitmap[i][0]);
        }
    }

    if (fSaveScreen) {
        //
        // Save the used part of the screen
        //
        save = SDL_CreateRGBSurface(SDL_SWSURFACE, rect.w, rect.h, 8, 0, 0, 0, 0);

        if (save == NULL) {
            return NULL;
        }

        lpBox = (LPBOX)calloc(1, sizeof(BOX));
        if (lpBox == NULL) {
            SDL_FreeSurface(save);
            return NULL;
        }

// #if SDL_VERSION_ATLEAST(2,0,0)
        SDL_SetSurfacePalette(save, gpScreen->Palette_);
// #else
//       SDL_SetPalette(save, SDL_LOGPAL | SDL_PHYSPAL, VIDEO_GetPalette(), 0, 256);
// #endif
        SDL_BlitSurface(gpScreen, &rect, save, NULL);

        lpBox->lpSavedArea = save;
        lpBox->pos = pos;
        lpBox->wWidth = rect.w;
        lpBox->wHeight = rect.h;
    }

    //
    // Border takes 2 additional rows and columns...
    //
    nRows += 2;
    nColumns += 2;

    //
    // Draw the box
    //
    for (i = 0; i < nRows; i++) {
        x = rect.x;
        m = (i == 0) ? 0 : ((i == nRows - 1) ? 2 : 1);

        for (j = 0; j < nColumns; j++) {
            n = (j == 0) ? 0 : ((j == nColumns - 1) ? 2 : 1);
            PAL_RLEBlitToSurface(rglpBorderBitmap[m][n], gpScreen, PAL_XY(x, rect.y));
            x += PAL_RLEGetWidth(rglpBorderBitmap[m][n]);
        }

        rect.y += PAL_RLEGetHeight(rglpBorderBitmap[m][0]);
    }

    return lpBox;
}

/*++
目的：
从文件加载对象描述字符串。
参数：
[IN]lpszFileName-要加载的文件名。
返回值：
指向已加载数据的指针，采用链表形式。如果无法加载，则为NULL。
--*/
// LPOBJECTDESC
// PAL_LoadObjectDesc(const char *lpszFileName) {
//     RawFile *fp;
//     char buf[512];
//     char *p = NULL;
//     tagOBJECTDESC *lpDesc = NULL, *pNew = NULL;
//     unsigned int i_;
//     fp = OH_ResourceManager_OpenRawFile(mNativeResMgr, lpszFileName);
//     if (fp == NULL) {
//         return NULL;
//     }
//
//     long fileSize = OH_ResourceManager_GetRawFileSize(fp);
//     int bufIndex = 0; // 当前 buf 中写入位置
//     char ch;
//     for (int i = 0; i < fileSize; i++) {
//
//         // 一次读一个字节到临时变量
//         if (OH_ResourceManager_ReadRawFile(fp, &ch, 1) != 1) {
//             break; // 读取出错，提前退出
//         }
//         if (ch != '\n') {
//             if (bufIndex < sizeof(buf) - 1) {
//                 buf[bufIndex++] = ch;
//             }
//         } else {
//             // 遇到换行，结束当前行：添加 \0
//             buf[bufIndex] = '\0';
//             // 查找 '='
//             p = strchr(buf, '=');
//             if (p == NULL) {
//                 bufIndex = 0; // 清空缓冲区，继续下一行
//                 continue;
//             }
//             *p = '\0';
//             p++; // 指向 '=' 后的内容
//
//             pNew = (tagOBJECTDESC *)UTIL_calloc(1, sizeof(OBJECTDESC));
//             sscanf(buf, "%x", &i_);
//             pNew->wObjectID = i_;
//
//             pNew->lpDesc = (char *)UTIL_calloc(1, strlen(p) + 1);
//             strcpy(pNew->lpDesc, p);
//
//             pNew->next = lpDesc;
//             lpDesc = pNew;
//             // 开始下一个行
//             bufIndex = 0;
//         }
//     }
//
//     // 处理文件末尾没有 \n 的最后一行
//     if (bufIndex > 0) {
//         buf[bufIndex] = '\0';
//         p = strchr(buf, '=');
//         if (p != NULL) {
//             *p = '\0';
//             p++;
//             pNew = (tagOBJECTDESC *)UTIL_calloc(1, sizeof(OBJECTDESC));
//             if (sscanf(buf, "%x", &i_) == 1) {
//                 pNew->wObjectID = i_;
//                 pNew->lpDesc = (char *)UTIL_calloc(1, strlen(p) + 1);
//                 strcpy(pNew->lpDesc, p);
//                 pNew->next = lpDesc;
//                 lpDesc = pNew;
//             }
//         }
//     }
//
//     OH_ResourceManager_CloseRawFile(fp);
//     return lpDesc;
// }


LPOBJECTDESC
PAL_LoadObjectDesc(const char *lpszFileName) {
    RawFile *fp;
    char buf[512];
    char *p;
    LPOBJECTDESC lpDesc = NULL, pNew = NULL;
    unsigned int i;
    fp = OH_ResourceManager_OpenRawFile(mNativeResMgr, lpszFileName);
//    fp = fopen(lpszFileName);

    if (fp == NULL) {
        return NULL;
    }

    //
    // Load the description data
    //
    while (fgets(buf, 512, fp) != NULL) {
        p = strchr(buf, '=');
        if (p == NULL) {
            continue;
        }

        *p = '\0';
        p++;

        pNew = (LPOBJECTDESC)UTIL_calloc(1, sizeof(OBJECTDESC));

        sscanf(buf, "%x", &i);
        pNew->wObjectID = i;

#ifdef USE_STRCPY_INSTEAD_OF_STRDUP
        pNew->lpDesc = (char *)UTIL_calloc(1, strlen(p) + 1);
        strcpy(pNew->lpDesc, p);
#else
        pNew->lpDesc = strdup(p);
#endif

        pNew->next = lpDesc;
        lpDesc = pNew;
    }

    fclose(fp);
    return lpDesc;
}


/*++ 已验证 2025-10-18 朝闻
目的：
在屏幕上创建一个单行框。
参数：
[IN]位置-盒子的位置。
[IN]nLen-盒子的长度。
[IN]fSaveScreen-是否保存已使用的屏幕区域。
返回值：
指向BOX结构的指针。如果失败，则返回NULL。
如果fSaveScreen为false，则始终返回NULL。
--*/
LPBOX
PAL_CreateSingleLineBox(uint32_t pos, int nLen, bool fSaveScreen) {
    static const int iNumLeftSprite = 44;
    static const int iNumMidSprite = 45;
    static const int iNumRightSprite = 46;

    const unsigned char *lpBitmapLeft;
    const unsigned char *lpBitmapMid;
    const unsigned char *lpBitmapRight;
    SDL_Surface *save;
    SDL_Rect rect;
    LPBOX lpBox = NULL;
    int i;

    //
    // Get the bitmaps
    //
    lpBitmapLeft = PAL_SpriteGetFrame(gpSpriteUI, iNumLeftSprite);
    lpBitmapMid = PAL_SpriteGetFrame(gpSpriteUI, iNumMidSprite);
    lpBitmapRight = PAL_SpriteGetFrame(gpSpriteUI, iNumRightSprite);
    rect.x = PAL_X(pos);
    rect.y = PAL_Y(pos);

    //
    // Get the total width and total height of the box
    //
    rect.w = PAL_RLEGetWidth(lpBitmapLeft) + PAL_RLEGetWidth(lpBitmapRight);
    rect.w += PAL_RLEGetWidth(lpBitmapMid) * nLen;
    rect.h = PAL_RLEGetHeight(lpBitmapLeft);

    if (fSaveScreen) {
        //
        // Save the used part of the screen
        //
        save = SDL_CreateRGBSurface(1, rect.w, rect.h, 8, 0, 0, 0, 0);

        if (save == NULL) {
            return NULL;
        }

        lpBox = (LPBOX)calloc(1, sizeof(BOX));
        if (lpBox == NULL) {
            SDL_FreeSurface(gpScreen);
            return NULL;
        }


        SDL_SetSurfacePalette(save, gpScreen->Palette_);
        SDL_BlitSurface(gpScreen, &rect, save, NULL);

        lpBox->pos = pos;
        lpBox->lpSavedArea = save;
        lpBox->wWidth = (uint16_t)rect.w;
        lpBox->wHeight = (uint16_t)rect.h;
    }

    //
    // Draw the box
    //
    PAL_RLEBlitToSurface(lpBitmapLeft, gpScreen, pos);

    rect.x += PAL_RLEGetWidth(lpBitmapLeft);

    for (i = 0; i < nLen; i++) {
        PAL_RLEBlitToSurface(lpBitmapMid, gpScreen, PAL_XY(rect.x, rect.y));
        rect.x += PAL_RLEGetWidth(lpBitmapMid);
    }

    PAL_RLEBlitToSurface(lpBitmapRight, gpScreen, PAL_XY(rect.x, rect.y));

    return lpBox;
}

/*++ 已验证 2025-10-18 朝闻
目的：
删除一个框并恢复屏幕的已保存部分。
参数：
[IN]lpBox-指向BOX结构的指针。
返回值：
没有。
--*/
void PAL_DeleteBox(LPBOX lpBox) {
    SDL_Rect rect;

    //
    // Check for NULL pointer.
    //
    if (lpBox == NULL) {
        SAMPLE_LOGE("lpBox指针为空");
        return;
    }

    //
    // Restore the saved screen part
    //
    rect.x = PAL_X(lpBox->pos);
    rect.y = PAL_Y(lpBox->pos);
    rect.w = lpBox->wWidth;
    rect.h = lpBox->wHeight;
    SDL_BlitSurface(lpBox->lpSavedArea, NULL, gpScreen, &rect);

    //
    // Free the memory used by the box
    //
    SDL_FreeSurface(lpBox->lpSavedArea);
    free(lpBox);
}

/*++ 已验证 2025-10-18 朝闻
目的：
使用UI子画面中的位图绘制指定的数字。
参数：
[IN]iNum-要绘制的数字。
[IN]nLength-数字的最大长度。
[IN]屏幕上的位置。
[IN]颜色-数字的颜色（黄色或蓝色）。
[IN]align-数字的对齐模式。
返回值：
没有。
--*/
void PAL_DrawNumber(unsigned int iNum, unsigned int nLength, uint32_t pos, NUMCOLOR color, NUMALIGN align) {
    unsigned int nActualLength, i;
    int x, y;
    const unsigned char *rglpBitmap[10];

    //
    // Get the bitmaps. Blue starts from 29, Cyan from 56, Yellow from 19.
    //
    x = (color == kNumColorBlue) ? 29 : ((color == kNumColorCyan) ? 56 : 19);

    for (i = 0; i < 10; i++) {
        rglpBitmap[i] = PAL_SpriteGetFrame(gpSpriteUI, (unsigned int)x + i);
    }

    i = iNum;
    nActualLength = 0;

    //
    // Calculate the actual length of the number.
    //
    while (i > 0) {
        i /= 10;
        nActualLength++;
    }

    if (nActualLength > nLength) {
        nActualLength = nLength;
    } else if (nActualLength == 0) {
        nActualLength = 1;
    }

    x = PAL_X(pos) - 6;
    y = PAL_Y(pos);

    switch (align) {
    case kNumAlignLeft:
        x += 6 * nActualLength;
        break;

    case kNumAlignMid:
        x += 3 * (nLength + nActualLength);
        break;

    case kNumAlignRight:
        x += 6 * nLength;
        break;
    }

    //
    // Draw the number.
    //
    while (nActualLength-- > 0) {
        PAL_RLEBlitToSurface(rglpBitmap[iNum % 10], gpScreen, PAL_XY(x, y));
        x -= 6;
        iNum /= 10;
    }
}

/*++
目的：
释放对象描述数据。
参数：
[IN]lpObjectDesc-要释放的描述数据。
返回值：
没有。
--*/
void PAL_FreeObjectDesc(LPOBJECTDESC lpObjectDesc) {
    LPOBJECTDESC p;

    while (lpObjectDesc != NULL) {
        p = lpObjectDesc->next;
        free(lpObjectDesc->lpDesc);
        free(lpObjectDesc);
        lpObjectDesc = p;
    }
}
/*++
目的：
从链接列表中获取对象描述字符串。
参数：
[IN]lpObjectDesc-描述数据链接列表。
[IN]wObjectID-对象ID。
返回值：
描述字符串。如果指定的对象ID为NULL
未找到。
--*/
char *PAL_GetObjectDesc(LPOBJECTDESC lpObjectDesc, uint16_t wObjectID) {
    while (lpObjectDesc != NULL) {
        if (lpObjectDesc->wObjectID == wObjectID) {
            return lpObjectDesc->lpDesc;
        }

        lpObjectDesc = lpObjectDesc->next;
    }

    return NULL;
}

/*++
目的：
执行菜单。
参数：
[IN]lpfnMenuItemChanged-回调函数，当用户
更改了当前菜单项。
[IN]rgMenuItem-菜单项的数组。
[IN]nMenuItem-菜单项的数量。
[IN]wDefaultItem-默认项目索引。
[IN]bLabelColor-标签的颜色。
返回值：
所选菜单项的返回值。MENUITEM_VALUE_CANCELED（如果取消）。
--*/
void PAL_ReadMenu1(LPITEMCHANGED_CALLBACK lpfnMenuItemChanged, LPMENUITEM rgMenuItem, int nMenuItem, int *wDefaultItem,
                   char bLabelColor) {
    *wDefaultItem = (*wDefaultItem < nMenuItem) ? *wDefaultItem : 0;
    //
    // Draw all the menu texts.
    //
    for (int i = 0; i < nMenuItem; i++) {
        char bColor = bLabelColor;

        if (!rgMenuItem[i].fEnabled) {
            if (i == *wDefaultItem) {
                bColor = MENUITEM_COLOR_SELECTED_INACTIVE;
            } else {
                bColor = MENUITEM_COLOR_INACTIVE;
            }
        }

        PAL_DrawText(PAL_GetWord(rgMenuItem[i].wNumWord), rgMenuItem[i].pos, bColor, true, true);
    }

    if (lpfnMenuItemChanged != NULL) {
        (*lpfnMenuItemChanged)(rgMenuItem[*wDefaultItem].wValue);
    }
}

/*++
目的：
执行菜单。
参数：
[IN]lpfnMenuItemChanged-回调函数，当用户
更改了当前菜单项。
[IN]rgMenuItem-菜单项的数组。
[IN]nMenuItem-菜单项的数量。
[IN]wDefaultItem-默认项目索引。
[IN]bLabelColor-标签的颜色。
返回值：
所选菜单项的返回值。MENUITEM_VALUE_CANCELED（如果取消）。
--*/
uint16_t PAL_ReadMenu(LPITEMCHANGED_CALLBACK lpfnMenuItemChanged, LPMENUITEM rgMenuItem, int nMenuItem,
                      uint16_t wDefaultItem, uint8_t bLabelColor) {

    int i;
    uint16_t wCurrentItem = (wDefaultItem < nMenuItem) ? wDefaultItem : 0;
    PAL_ClearKeyStateAll();
    //
    // Draw all the menu texts.
    //
    for (i = 0; i < nMenuItem; i++) {
        uint8_t bColor = bLabelColor;

        if (!rgMenuItem[i].fEnabled) {
            if (i == wCurrentItem) {
                bColor = MENUITEM_COLOR_SELECTED_INACTIVE;
            } else {
                bColor = MENUITEM_COLOR_INACTIVE;
            }
        }

        PAL_DrawText(PAL_GetWord(rgMenuItem[i].wNumWord), rgMenuItem[i].pos, bColor, true, true);
    }

    if (lpfnMenuItemChanged != NULL) {
        (*lpfnMenuItemChanged)(rgMenuItem[wDefaultItem].wValue);
    }

    while (true) {


        //
        // Redraw the selected item if needed.
        //
        if (rgMenuItem[wCurrentItem].fEnabled) {
            PAL_DrawText(PAL_GetWord(rgMenuItem[wCurrentItem].wNumWord), rgMenuItem[wCurrentItem].pos,
                         MENUITEM_COLOR_SELECTED, false, true);
        }

//      PAL_ProcessEvent();

        if (g_InputState.dwKeyPress & (kKeyDown | kKeyRight)) {
            //
            // User pressed the down or right arrow key
            //
            if (rgMenuItem[wCurrentItem].fEnabled) {
                //
                // Dehighlight the unselected item.
                //
                PAL_DrawText(PAL_GetWord(rgMenuItem[wCurrentItem].wNumWord), rgMenuItem[wCurrentItem].pos, bLabelColor,
                             false, true);
            } else {
                PAL_DrawText(PAL_GetWord(rgMenuItem[wCurrentItem].wNumWord), rgMenuItem[wCurrentItem].pos,
                             MENUITEM_COLOR_INACTIVE, false, true);
            }

            wCurrentItem++;

            if (wCurrentItem >= nMenuItem) {
                wCurrentItem = 0;
            }

            //
            // Highlight the selected item.
            //
            if (rgMenuItem[wCurrentItem].fEnabled) {
                PAL_DrawText(PAL_GetWord(rgMenuItem[wCurrentItem].wNumWord), rgMenuItem[wCurrentItem].pos,
                             MENUITEM_COLOR_SELECTED, false, true);
            } else {
                PAL_DrawText(PAL_GetWord(rgMenuItem[wCurrentItem].wNumWord), rgMenuItem[wCurrentItem].pos,
                             MENUITEM_COLOR_SELECTED_INACTIVE, false, true);
            }

            if (lpfnMenuItemChanged != NULL) {
                (*lpfnMenuItemChanged)(rgMenuItem[wCurrentItem].wValue);
            }
        } else if (g_InputState.dwKeyPress & (kKeyUp | kKeyLeft)) {
            //
            // User pressed the up or left arrow key
            //
            SAMPLE_LOGI("按键1：下");
            if (rgMenuItem[wCurrentItem].fEnabled) {
                //
                // Dehighlight the unselected item.
                //
                PAL_DrawText(PAL_GetWord(rgMenuItem[wCurrentItem].wNumWord), rgMenuItem[wCurrentItem].pos, bLabelColor,
                             false, true);
            } else {
                PAL_DrawText(PAL_GetWord(rgMenuItem[wCurrentItem].wNumWord), rgMenuItem[wCurrentItem].pos,
                             MENUITEM_COLOR_INACTIVE, false, true);
            }

            if (wCurrentItem > 0) {
                wCurrentItem--;
            } else {
                wCurrentItem = nMenuItem - 1;
            }

            //
            // Highlight the selected item.
            //
            if (rgMenuItem[wCurrentItem].fEnabled) {
                PAL_DrawText(PAL_GetWord(rgMenuItem[wCurrentItem].wNumWord), rgMenuItem[wCurrentItem].pos,
                             MENUITEM_COLOR_SELECTED, false, true);
            } else {
                PAL_DrawText(PAL_GetWord(rgMenuItem[wCurrentItem].wNumWord), rgMenuItem[wCurrentItem].pos,
                             MENUITEM_COLOR_SELECTED_INACTIVE, false, true);
            }

            if (lpfnMenuItemChanged != NULL) {
                (*lpfnMenuItemChanged)(rgMenuItem[wCurrentItem].wValue);
            }
        } else if (g_InputState.dwKeyPress & kKeyMenu) {
            //
            // User cancelled
            //
            if (rgMenuItem[wCurrentItem].fEnabled) {
                PAL_DrawText(PAL_GetWord(rgMenuItem[wCurrentItem].wNumWord), rgMenuItem[wCurrentItem].pos, bLabelColor,
                             false, true);
            } else {
                PAL_DrawText(PAL_GetWord(rgMenuItem[wCurrentItem].wNumWord), rgMenuItem[wCurrentItem].pos,
                             MENUITEM_COLOR_INACTIVE, false, true);
            }

            break;
        } else if (g_InputState.dwKeyPress & kKeySearch) {
            //
            // User pressed Enter
            //
            SAMPLE_LOGI("按键1：确定");
            if (rgMenuItem[wCurrentItem].fEnabled) {
                PAL_DrawText(PAL_GetWord(rgMenuItem[wCurrentItem].wNumWord), rgMenuItem[wCurrentItem].pos,
                             MENUITEM_COLOR_CONFIRMED, false, true);
                PAL_ClearKeyStateAll();
                return rgMenuItem[wCurrentItem].wValue;
            }
        }

        //
        // Use delay function to avoid high CPU usage.
        //
        VIDEO_UpdateScreen(NULL);
        PAL_ClearKeyStateAll();
        SDL_Delay(50);
    }

    return MENUITEM_VALUE_CANCELLED;
}


/*++
目的：
监听菜单回执
参数：
[IN]lpfnMenuItemChanged-回调函数，当用户
更改了当前菜单项。
[IN]rgMenuItem-菜单项的数组。
[IN]nMenuItem-菜单项的数量。
[IN]wDefaultItem-默认项目索引。
[IN]bLabelColor-标签的颜色。
返回值：
bool true为 有结果返回
--*/
bool PAL_ReadMenu_(LPITEMCHANGED_CALLBACK lpfnMenuItemChanged, LPMENUITEM rgMenuItem, int nMenuItem, int *wCurrentItem,
                   char bLabelColor) {
    //
    // Redraw the selected item if needed.
    // 如果需要，重新绘制所选项目。
    if (rgMenuItem[*wCurrentItem].fEnabled) {
        PAL_DrawText(PAL_GetWord(rgMenuItem[*wCurrentItem].wNumWord), rgMenuItem[*wCurrentItem].pos,
                     MENUITEM_COLOR_SELECTED, false, true);
    }

    if (g_InputState.dwKeyPress & (kKeyDown | kKeyRight)) {
        //
        // User pressed the down or right arrow key
        //
        if (rgMenuItem[*wCurrentItem].fEnabled) {
            //
            // Dehighlight the unselected item.
            //
            PAL_DrawText(PAL_GetWord(rgMenuItem[*wCurrentItem].wNumWord), rgMenuItem[*wCurrentItem].pos, bLabelColor,
                         false, true);
        } else {
            PAL_DrawText(PAL_GetWord(rgMenuItem[*wCurrentItem].wNumWord), rgMenuItem[*wCurrentItem].pos,
                         MENUITEM_COLOR_INACTIVE, false, true);
        }

        *wCurrentItem = (*wCurrentItem) + 1;

        if (*wCurrentItem >= nMenuItem) {
            *wCurrentItem = 0;
        }

        //
        // Highlight the selected item.
        //
        if (rgMenuItem[*wCurrentItem].fEnabled) {
            PAL_DrawText(PAL_GetWord(rgMenuItem[*wCurrentItem].wNumWord), rgMenuItem[*wCurrentItem].pos,
                         MENUITEM_COLOR_SELECTED, false, true);
        } else {
            PAL_DrawText(PAL_GetWord(rgMenuItem[*wCurrentItem].wNumWord), rgMenuItem[*wCurrentItem].pos,
                         MENUITEM_COLOR_SELECTED_INACTIVE, false, true);
        }

        if (lpfnMenuItemChanged != NULL) {
            (*lpfnMenuItemChanged)(rgMenuItem[*wCurrentItem].wValue);
        }
    } else if (g_InputState.dwKeyPress & (kKeyUp | kKeyLeft)) {
        //
        // User pressed the up or left arrow key
        //
        if (rgMenuItem[*wCurrentItem].fEnabled) {
            //
            // Dehighlight the unselected item.
            //
            PAL_DrawText(PAL_GetWord(rgMenuItem[*wCurrentItem].wNumWord), rgMenuItem[*wCurrentItem].pos, bLabelColor,
                         false, true);
        } else {
            PAL_DrawText(PAL_GetWord(rgMenuItem[*wCurrentItem].wNumWord), rgMenuItem[*wCurrentItem].pos,
                         MENUITEM_COLOR_INACTIVE, false, true);
        }

        if (*wCurrentItem > 0) {
            (*wCurrentItem)--;
        } else {
            *wCurrentItem = nMenuItem - 1;
        }

        //
        // Highlight the selected item.
        //
        if (rgMenuItem[*wCurrentItem].fEnabled) {
            PAL_DrawText(PAL_GetWord(rgMenuItem[*wCurrentItem].wNumWord), rgMenuItem[*wCurrentItem].pos,
                         MENUITEM_COLOR_SELECTED, false, true);
        } else {
            PAL_DrawText(PAL_GetWord(rgMenuItem[*wCurrentItem].wNumWord), rgMenuItem[*wCurrentItem].pos,
                         MENUITEM_COLOR_SELECTED_INACTIVE, false, true);
        }

        if (lpfnMenuItemChanged != NULL) {
            (*lpfnMenuItemChanged)(rgMenuItem[*wCurrentItem].wValue);
        }
    } else if (g_InputState.dwKeyPress & kKeyMenu) {
        //
        // User cancelled 取消键
        //
        if (rgMenuItem[*wCurrentItem].fEnabled) {
            PAL_DrawText(PAL_GetWord(rgMenuItem[*wCurrentItem].wNumWord), rgMenuItem[*wCurrentItem].pos, bLabelColor,
                         false, true);
        } else {
            PAL_DrawText(PAL_GetWord(rgMenuItem[*wCurrentItem].wNumWord), rgMenuItem[*wCurrentItem].pos,
                         MENUITEM_COLOR_INACTIVE, false, true);
        }
        *wCurrentItem = -1;

        return true;


    } else if (g_InputState.dwKeyPress & kKeySearch) {
        //
        // User pressed Enter 确定键
        //
        if (rgMenuItem[*wCurrentItem].fEnabled) {
            PAL_DrawText(PAL_GetWord(rgMenuItem[*wCurrentItem].wNumWord), rgMenuItem[*wCurrentItem].pos,
                         MENUITEM_COLOR_CONFIRMED, false, true);
        }
        SAMPLE_LOGI("打开 wCurrentItem 为%{public}d", *wCurrentItem);
        return true;
    }

    return false;
}
