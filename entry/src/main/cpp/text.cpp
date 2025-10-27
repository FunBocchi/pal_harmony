//
// Created on 2025/10/14.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "text.h"
#include "font.h"
#include "global.h"
#include "input.h"
#include "palcommon.h"
#include "palette.h"
#include "util.h"
#include <cstdint>

#define WORD_LENGTH 10

#define FONT_COLOR_DEFAULT 0x4F
#define FONT_COLOR_YELLOW 0x2D
#define FONT_COLOR_RED 0x1A
#define FONT_COLOR_CYAN 0x8D
#define FONT_COLOR_CYAN_ALT 0x8C

bool g_fUpdatedInBattle = false;

static const unsigned char g_rgszAdditionalWords[][WORD_LENGTH + 1] = {
    {0xBE, 0xD4, 0xB0, 0xAB, 0xB3, 0x74, 0xAB, 0xD7, 0x00, 0x00, 0x00}, // Battle Speed
    {0xA4, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, // 1
    {0xA4, 0x47, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, // 2
    {0xA4, 0x54, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, // 3
    {0xA5, 0x7C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, // 4
    {0xA4, 0xAD, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, // 5
};

typedef struct tagTEXTLIB {
    unsigned char *lpWordBuf;
    unsigned char *lpMsgBuf;
    uint32_t *lpMsgOffset;

    int nWords;
    int nMsgs;

    int nCurrentDialogLine;
    char bCurrentFontColor;
    uint32_t posIcon;
    uint32_t posDialogTitle;
    uint32_t posDialogText;
    char bDialogPosition;
    char bIcon;
    int iDelayTime;
    bool fUserSkip;
    bool fPlayingRNG;

    char bufDialogIcons[282];
} TEXTLIB, *LPTEXTLIB;

static TEXTLIB g_TextLib;


static TEXTLIB g_NewTextLib;


/*++
目的：
获取指定的单词。
参数：
[IN]wNumWord-请求单词的编号。
返回值：
指向所请求单词的指针。如果未找到，则为NULL。
--*/
const char *PAL_GetWord(uint16_t wNumWord) {
    static char buf[WORD_LENGTH + 1];

    if (wNumWord >= PAL_ADDITIONAL_WORD_SECOND) {
        return PAL_New_GetNewWord(wNumWord - PAL_ADDITIONAL_WORD_SECOND);
    } else if (wNumWord >= PAL_ADDITIONAL_WORD_FIRST) {

        // 将unsigned char强制转换位char
        return (char *)g_rgszAdditionalWords[wNumWord - PAL_ADDITIONAL_WORD_FIRST];
    } else if (wNumWord >= g_TextLib.nWords) {
        return NULL;
    }

    memcpy(buf, &g_TextLib.lpWordBuf[wNumWord * WORD_LENGTH], WORD_LENGTH);
    buf[WORD_LENGTH] = '\0';

    //
    // Remove the trailing spaces
    //
    trim(buf);

    if ((strlen(buf) & 1) != 0 && buf[strlen(buf) - 1] == '1') {
        buf[strlen(buf) - 1] = '\0';
    }

    return buf;
}


const char *PAL_New_GetNewWord(uint16_t wNumWord) {
    static char buf[WORD_LENGTH + 1];

    if (wNumWord >= g_NewTextLib.nWords) {
        return NULL;
    }

    memcpy(buf, &g_NewTextLib.lpWordBuf[wNumWord * WORD_LENGTH], WORD_LENGTH);
    buf[WORD_LENGTH] = '\0';

    //
    // Remove the trailing spaces
    //
    trim(buf);

    if ((strlen(buf) & 1) != 0 && buf[strlen(buf) - 1] == '1') {
        buf[strlen(buf) - 1] = '\0';
    }

    return buf;
}

/*++
目的：
在屏幕上绘制文本。
参数：
[IN]lpszText-要绘制的文本。
[IN]pos-文本的位置。
[IN]bColor-文本的颜色。
[IN]fShadow-如果文本有阴影或没有阴影，则为true。
[IN]fUpdate-如果更新屏幕区域，则为true。
返回值：
没有。
--*/
void PAL_DrawText(const char *lpszText, uint32_t pos, char bColor, bool fShadow, bool fUpdate) {
    SDL_Rect rect, urect;
    uint16_t wChar;

    if (lpszText == NULL) {
        return;
    }

    rect.x = PAL_X(pos);
    rect.y = PAL_Y(pos);

    urect.x = rect.x;
    urect.y = rect.y;

    urect.h = 16;
    urect.w = 0;

    while (*lpszText) {
        //
        // Draw the character
        //
        if (*lpszText & 0x80) {
            //
            // Chinese Character
            //
            wChar = SWAP16(((unsigned char *)lpszText)[0] | (((unsigned char *)lpszText)[1] << 8));
            if (fShadow) {
                PAL_DrawCharOnSurface(wChar, gpScreen, PAL_XY(rect.x + 1, rect.y + 1), 0);
                PAL_DrawCharOnSurface(wChar, gpScreen, PAL_XY(rect.x + 1, rect.y), 0);
            }
            PAL_DrawCharOnSurface(wChar, gpScreen, PAL_XY(rect.x, rect.y), bColor);
            lpszText += 2;
            rect.x += 16;
            urect.w += 16;
        } else {
            //
            // ASCII character
            //
            if (fShadow) {
                PAL_DrawASCIICharOnSurface(*lpszText, gpScreen, PAL_XY(rect.x + 1, rect.y + 1), 0);
                PAL_DrawASCIICharOnSurface(*lpszText, gpScreen, PAL_XY(rect.x + 1, rect.y), 0);
            }
            PAL_DrawASCIICharOnSurface(*lpszText, gpScreen, PAL_XY(rect.x, rect.y), bColor);
            lpszText++;
            rect.x += 8;
            urect.w += 8;
        }
    }

    //
    // Update the screen area
    //
    if (fUpdate && urect.w > 0) {
#ifdef PAL_WIN95
        urect.w++;
        if (urect.x + urect.w > 320) {
            urect.w = 320 - urect.x;
        }
#endif
        VIDEO_UpdateScreen(&urect);
    }
}

/*++
目的：
初始化游戏中的文本。
参数：
没有。
返回值：
0=成功。
-1=内存分配错误。
--*/
int PAL_InitText(void) {
    RawFile *fpMsg, *fpWord;
    int i;

    //
    // Open the message and word data files.
    //
    fpMsg = UTIL_OpenRequiredFile("M.MSG");
    fpWord = UTIL_OpenRequiredFile("WORD.DAT");

    //
    // See how many words we have
    //
//	fseek(fpWord, 0, SEEK_END);
//	i = ftell(fpWord);
    i = OH_ResourceManager_GetRawFileSize(fpWord);

    //
    // Each word has 10 bytes
    //
    g_TextLib.nWords = (i + (WORD_LENGTH - 1)) / WORD_LENGTH;

    //
    // Read the words
    //
    g_TextLib.lpWordBuf = (unsigned char *)malloc(i);
    if (g_TextLib.lpWordBuf == NULL) {
        fclose(fpWord);
        fclose(fpMsg);
        return -1;
    }
    fseek(fpWord, 0, SEEK_SET);
    fread(g_TextLib.lpWordBuf, i, 1, fpWord);

    //
    // Close the words file
    //
    fclose(fpWord);

    //
    // Read the message offsets. The message offsets are in SSS.MKF #3
    //
    i = PAL_MKFGetChunkSize(3, gpGlobals->f.fpSSS) / sizeof(uint32_t);
    g_TextLib.nMsgs = i - 1;

    g_TextLib.lpMsgOffset = (uint32_t *)malloc(i * sizeof(uint32_t));
    if (g_TextLib.lpMsgOffset == NULL) {
        free(g_TextLib.lpWordBuf);
        fclose(fpMsg);
        return -1;
    }

    PAL_MKFReadChunk((unsigned char *)(g_TextLib.lpMsgOffset), i * sizeof(uint32_t), 3, gpGlobals->f.fpSSS);

    //
    // Read the messages.
    //
//	fseek(fpMsg, 0, SEEK_END);
//	i = ftell(fpMsg);
    i = OH_ResourceManager_GetRawFileSize(fpMsg);

    g_TextLib.lpMsgBuf = (unsigned char *)malloc(i);
    if (g_TextLib.lpMsgBuf == NULL) {
        free(g_TextLib.lpMsgOffset);
        free(g_TextLib.lpWordBuf);
        fclose(fpMsg);
        return -1;
    }

    fseek(fpMsg, 0, SEEK_SET);
    fread(g_TextLib.lpMsgBuf, 1, i, fpMsg);

    fclose(fpMsg);

    g_TextLib.bCurrentFontColor = FONT_COLOR_DEFAULT;
    g_TextLib.bIcon = 0;
    g_TextLib.posIcon = 0;
    g_TextLib.nCurrentDialogLine = 0;
    g_TextLib.iDelayTime = 3;
    g_TextLib.posDialogTitle = PAL_XY(12, 8);
    g_TextLib.posDialogText = PAL_XY(44, 26);
    g_TextLib.bDialogPosition = kDialogUpper;
    g_TextLib.fUserSkip = false;

    PAL_MKFReadChunk((unsigned char *)g_TextLib.bufDialogIcons, 282, 12, gpGlobals->f.fpDATA);

    return 0;
}

/*++
目的：
启动一个新对话框。
参数：
[IN]bDialogLocation-文本在屏幕上的位置。
[IN]bFontColor-文本的字体颜色。
[IN]iNumCharFace-RGM中角色脸的编号。MKF。
[IN]fPlayingRNG-无论我们是否在播放RNG视频。
返回值：
没有。
--*/
void PAL_StartDialog(uint8_t bDialogLocation, uint8_t bFontColor, int iNumCharFace, bool fPlayingRNG) {
    uint8_t buf[16384];
    SDL_Rect rect;

    if (gpGlobals->fInBattle && !g_fUpdatedInBattle) {
        //
        // Update the screen in battle, or the graphics may seem messed up
        //
        VIDEO_UpdateScreen(NULL);
        g_fUpdatedInBattle = true;
    }

    g_TextLib.bIcon = 0;
    g_TextLib.posIcon = 0;
    g_TextLib.nCurrentDialogLine = 0;
    g_TextLib.posDialogTitle = PAL_XY(12, 8);
    g_TextLib.fUserSkip = false;

    if (bFontColor != 0) {
        g_TextLib.bCurrentFontColor = bFontColor;
    }

    if (fPlayingRNG && iNumCharFace) {
        VIDEO_BackupScreen();
        g_TextLib.fPlayingRNG = true;
    }

    switch (bDialogLocation) {
    case kDialogUpper:
        if (iNumCharFace > 0) {
            //
            // Display the character face at the upper part of the screen
            //
            if (PAL_MKFReadChunk(buf, 16384, iNumCharFace, gpGlobals->f.fpRGM) > 0) {
                rect.w = PAL_RLEGetWidth((const unsigned char *)buf);
                rect.h = PAL_RLEGetHeight((const unsigned char *)buf);
                rect.x = 48 - rect.w / 2;
                rect.y = 55 - rect.h / 2;

                if (rect.x < 0) {
                    rect.x = 0;
                }

                if (rect.y < 0) {
                    rect.y = 0;
                }

                PAL_RLEBlitToSurface((const unsigned char *)buf, gpScreen, PAL_XY(rect.x, rect.y));

                if (rect.x < 0) {
                    rect.x = 0;
                }
                if (rect.y < 0) {
                    rect.y = 0;
                }

                VIDEO_UpdateScreen(&rect);
            }
        }
        g_TextLib.posDialogTitle = PAL_XY(iNumCharFace > 0 ? 80 : 12, 8);
        g_TextLib.posDialogText = PAL_XY(iNumCharFace > 0 ? 96 : 44, 26);
        break;

    case kDialogCenter:
        g_TextLib.posDialogText = PAL_XY(80, 40);
        break;

    case kDialogLower:
        if (iNumCharFace > 0) {
            //
            // Display the character face at the lower part of the screen
            //
            if (PAL_MKFReadChunk(buf, 16384, iNumCharFace, gpGlobals->f.fpRGM) > 0) {
                rect.x = 270 - PAL_RLEGetWidth((const unsigned char *)buf) / 2;
                rect.y = 144 - PAL_RLEGetHeight((const unsigned char *)buf) / 2;

                PAL_RLEBlitToSurface((const unsigned char *)buf, gpScreen, PAL_XY(rect.x, rect.y));

                VIDEO_UpdateScreen(NULL);
            }
        }
        g_TextLib.posDialogTitle = PAL_XY(iNumCharFace > 0 ? 4 : 12, 108);
        g_TextLib.posDialogText = PAL_XY(iNumCharFace > 0 ? 20 : 44, 126);
        break;

    case kDialogCenterWindow:
        g_TextLib.posDialogText = PAL_XY(160, 40);
        break;
    }

    g_TextLib.bDialogPosition = bDialogLocation;
}

/*++
目的：
结束对话。
参数：
没有。
返回值：
没有。
--*/
void PAL_EndDialog(void) {
    PAL_ClearDialog(true);

    //
    // Set some default parameters, as there are some parts of script
    // which doesn't have a "start dialog" instruction before showing the dialog.
    //
    g_TextLib.posDialogTitle = PAL_XY(12, 8);
    g_TextLib.posDialogText = PAL_XY(44, 26);
    g_TextLib.bCurrentFontColor = FONT_COLOR_DEFAULT;
    g_TextLib.bDialogPosition = kDialogUpper;
    g_TextLib.fUserSkip = false;
    g_TextLib.fPlayingRNG = false;
}

/*++
目的：
清除对话框的状态。
参数：
[IN]fWaitForKey-是否等待任何密钥。
返回值：
没有。
--*/
void PAL_ClearDialog(bool fWaitForKey) {
    if (g_TextLib.nCurrentDialogLine > 0 && fWaitForKey) {
        PAL_DialogWaitForKey();
    }

    g_TextLib.nCurrentDialogLine = 0;

    if (g_TextLib.bDialogPosition == kDialogCenter) {
        g_TextLib.posDialogTitle = PAL_XY(12, 8);
        g_TextLib.posDialogText = PAL_XY(44, 26);
        g_TextLib.bCurrentFontColor = FONT_COLOR_DEFAULT;
        g_TextLib.bDialogPosition = kDialogUpper;
    }
}
/*++
目的：
在显示对话框后等待玩家按键。
参数：
没有。
返回值：
没有。
--*/
void PAL_DialogWaitForKey(void) {
    SDL_Color palette[256];
    SDL_Color *pCurrentPalette, t;
    int i;

    //
    // get the current palette
    //
    pCurrentPalette = PAL_GetPalette(gpGlobals->wNumPalette, gpGlobals->fNightPalette);
    memcpy(palette, pCurrentPalette, sizeof(palette));

    if (g_TextLib.bDialogPosition != kDialogCenterWindow && g_TextLib.bDialogPosition != kDialogCenter) {
        //
        // show the icon
        //
        const unsigned char *p = PAL_SpriteGetFrame((const unsigned char *)g_TextLib.bufDialogIcons, g_TextLib.bIcon);
        if (p != NULL) {
            SDL_Rect rect;

            rect.x = PAL_X(g_TextLib.posIcon);
            rect.y = PAL_Y(g_TextLib.posIcon);
            rect.w = 16;
            rect.h = 16;

            PAL_RLEBlitToSurface(p, gpScreen, g_TextLib.posIcon);
            VIDEO_UpdateScreen(&rect);
        }
    }

    PAL_ClearKeyState();

    while (true) {
        UTIL_Delay(100);

        if (g_TextLib.bDialogPosition != kDialogCenterWindow && g_TextLib.bDialogPosition != kDialogCenter) {
            //
            // palette shift
            //
            t = palette[0xF9];
            for (i = 0xF9; i < 0xFE; i++) {
                palette[i] = palette[i + 1];
            }
            palette[0xFE] = t;

            VIDEO_SetPalette(palette);
        }

        if (g_InputState.dwKeyPress != 0) {
            break;
        }
    }

    if (g_TextLib.bDialogPosition != kDialogCenterWindow && g_TextLib.bDialogPosition != kDialogCenter) {
        PAL_SetPalette(gpGlobals->wNumPalette, gpGlobals->fNightPalette);
    }

    PAL_ClearKeyState();

    g_TextLib.fUserSkip = false;
}

int PAL_New_InitNewText(void) {
    RawFile *fpMsg, *fpWord;
    int i;
    char buf[512];
    char *p;
    LPOBJECTNEWMSG head = NULL, lp = NULL, node = NULL;

    memset(&g_NewTextLib, 0, sizeof(g_NewTextLib));

    fpMsg = UTIL_OpenFile("NEW_M.MSG");
    fpWord = UTIL_OpenFile("NEW_WORD.DAT");

    if (fpMsg == NULL || fpWord == NULL) {
        return -1;
    }

    //
    // See how many words we have
    //
//    fseek(fpWord, 0, SEEK_END);
//    i = ftell(fpWord);
    i = OH_ResourceManager_GetRawFileSize(fpWord);

    //
    // Each word has 10 bytes
    //
    g_NewTextLib.nWords = (i - 2) / WORD_LENGTH;

    //
    // Read the words
    //
    g_NewTextLib.lpWordBuf = (unsigned char *)malloc(i);
    if (g_NewTextLib.lpWordBuf == NULL) {
        fclose(fpWord);
        fclose(fpMsg);
        return -1;
    }
    fseek(fpWord, 0, SEEK_SET);
    fread(g_NewTextLib.lpWordBuf, i, 1, fpWord);

    //
    // Close the words file
    //
    fclose(fpWord);

    //
    // Read the message offsets. The message offsets are in SSS.MKF #3
    //


    //
    // Load the description data
    //
    char *tmp = buf;
    int filelong = OH_ResourceManager_GetRawFileSize(fpMsg);
    for (int i = 0; i < filelong; i++) {
        OH_ResourceManager_ReadRawFile(fpMsg, tmp, 1);
        if (*tmp != '\n') {
            tmp++;
        } else {
            // 查找字符串s中首次出现字符c的位置。
            p = strchr(buf, '\r');
            if (p == NULL) {
//                tmp = buf;
                continue;
            }
            *p = '\0';

            if (strlen(buf) == 0) {
                continue;
            }

            node = (OBJECTNEWMSG *)UTIL_calloc(1, sizeof(OBJECTNEWMSG));
            node->lpMsg = (char *)UTIL_calloc(1, strlen(buf) + 1);
            strcpy(node->lpMsg, buf);

            if (head == NULL) {
                head = node;
                lp = head;
            } else {
                lp->next = node;
                lp = lp->next;
            }
        }
    }


//    while (fgets(buf, 512, fpMsg) != NULL) {
//        // 查找字符串s中首次出现字符c的位置。
//        p = strchr(buf, '\r');
//        if (p == NULL) {
//            continue;
//        }
//        *p = '\0';
//
//        if (strlen(buf) == 0) {
//            continue;
//        }
//
//        node = (OBJECTNEWMSG *)UTIL_calloc(1, sizeof(OBJECTNEWMSG));
//        node->lpMsg = (char *)UTIL_calloc(1, strlen(buf) + 1);
//        strcpy(node->lpMsg, buf);
//
//        if (head == NULL) {
//            head = node;
//            lp = head;
//        } else {
//            lp->next = node;
//            lp = lp->next;
//        }
//    }

    fclose(fpMsg);

    g_NewTextLib.bCurrentFontColor = FONT_COLOR_DEFAULT;
    g_NewTextLib.bIcon = 0;
    g_NewTextLib.posIcon = 0;
    g_NewTextLib.nCurrentDialogLine = 0;
    g_NewTextLib.iDelayTime = 3;
    g_NewTextLib.posDialogTitle = PAL_XY(12, 8);
    g_NewTextLib.posDialogText = PAL_XY(44, 26);
    g_NewTextLib.bDialogPosition = kDialogUpper;
    g_NewTextLib.fUserSkip = false;

    gpGlobals->lpObjectNewMsg = head;

    return 0;
}

void PAL_New_FreeNewText(LPOBJECTNEWMSG lpObjectNewMsg) {
    if (g_NewTextLib.lpWordBuf != NULL) {
        free(g_NewTextLib.lpWordBuf);
        g_NewTextLib.lpWordBuf = NULL;
    }

    LPOBJECTNEWMSG p;

    while (lpObjectNewMsg != NULL) {
        p = lpObjectNewMsg->next;
        free(lpObjectNewMsg->lpMsg);
        free(lpObjectNewMsg);
        lpObjectNewMsg = p;
    }
}

/*++
目的：
设置对话的延迟时间。
参数：
[IN]iDelayTime-要设置的延迟时间。
返回值：
没有。
--*/
void PAL_DialogSetDelayTime(int iDelayTime) { g_TextLib.iDelayTime = iDelayTime; }

/*++
目的：
显示一行对话框文本。
参数
[IN] lpszText - 要显示的文本。
返回值：
不。
--*/
void PAL_ShowDialogText(const char *lpszText) {
    SDL_Rect rect;
    int x, y, len = strlen(lpszText);

    PAL_ClearKeyState();
    g_TextLib.bIcon = 0;

    if (gpGlobals->fInBattle && !g_fUpdatedInBattle) {
        //
        // Update the screen in battle, or the graphics may seem messed up
        //
        VIDEO_UpdateScreen(NULL);
        g_fUpdatedInBattle = true;
    }

    if (g_TextLib.nCurrentDialogLine > 3) {
        //
        // The rest dialogs should be shown in the next page.
        //
        PAL_DialogWaitForKey();
        g_TextLib.nCurrentDialogLine = 0;
        VIDEO_RestoreScreen();
        VIDEO_UpdateScreen(NULL);
    }

    x = PAL_X(g_TextLib.posDialogText);
    y = PAL_Y(g_TextLib.posDialogText) + g_TextLib.nCurrentDialogLine * 18;

    if (g_TextLib.bDialogPosition == kDialogCenterWindow) {
        //
        // The text should be shown in a small window at the center of the screen
        //
#ifndef PAL_CLASSIC
        if (gpGlobals->fInBattle && g_Battle.BattleResult == kBattleResultOnGoing) {
            PAL_BattleUIShowText(lpszText, 1400);
        } else
#endif
        {
            uint32_t pos;
            LPBOX lpBox;

            //
            // Create the window box
            //
            pos = PAL_XY(PAL_X(g_TextLib.posDialogText) - len * 4, PAL_Y(g_TextLib.posDialogText));
            lpBox = PAL_CreateSingleLineBox(pos, (len + 1) / 2, true);

            rect.x = PAL_X(pos);
            rect.y = PAL_Y(pos);
            rect.w = 320 - rect.x * 2 + 32;
            rect.h = 64;

            //
            // Show the text on the screen
            //
            pos = PAL_XY(PAL_X(pos) + 8 + ((len & 1) << 2), PAL_Y(pos) + 10);
            PAL_DrawText(lpszText, pos, 0, false, false);
            VIDEO_UpdateScreen(&rect);

            PAL_DialogWaitForKey();

            //
            // Delete the box
            //
            PAL_DeleteBox(lpBox);
            VIDEO_UpdateScreen(&rect);

            PAL_EndDialog();
        }
    } else {
        if (g_TextLib.nCurrentDialogLine == 0 && g_TextLib.bDialogPosition != kDialogCenter &&
            (((uint8_t)lpszText[len - 1] == 0x47 && (uint8_t)lpszText[len - 2] == 0xA1) ||
             ((uint8_t)lpszText[len - 1] == 0xBA && (uint8_t)lpszText[len - 2] == 0xA3) ||
             ((uint8_t)lpszText[len - 1] == 0xC3 && (uint8_t)lpszText[len - 2] == 0xA1) ||
             ((uint8_t)lpszText[len - 1] == ':'))) {
            //
            // name of character
            //
            PAL_DrawText(lpszText, g_TextLib.posDialogTitle, FONT_COLOR_CYAN_ALT, true, true);
        } else {
            //
            // normal texts
            //
            char text[3];

            if (!g_TextLib.fPlayingRNG && g_TextLib.nCurrentDialogLine == 0) {
                //
                // Save the screen before we show the first line of dialog
                //
                VIDEO_BackupScreen();
            }

            while (lpszText != NULL && *lpszText != '\0') {
                switch (*lpszText) {
                case '-':
                    //
                    // Set the font color to Cyan
                    //
                    if (g_TextLib.bCurrentFontColor == FONT_COLOR_CYAN) {
                        g_TextLib.bCurrentFontColor = FONT_COLOR_DEFAULT;
                    } else {
                        g_TextLib.bCurrentFontColor = FONT_COLOR_CYAN;
                    }
                    lpszText++;
                    break;
#ifndef PAL_WIN95
                case '\'':
                    //
                    // Set the font color to Red
                    //
                    if (g_TextLib.bCurrentFontColor == FONT_COLOR_RED) {
                        g_TextLib.bCurrentFontColor = FONT_COLOR_DEFAULT;
                    } else {
                        g_TextLib.bCurrentFontColor = FONT_COLOR_RED;
                    }
                    lpszText++;
                    break;
#endif
                case '\"':
                    //
                    // Set the font color to Yellow
                    //
                    if (g_TextLib.bCurrentFontColor == FONT_COLOR_YELLOW) {
                        g_TextLib.bCurrentFontColor = FONT_COLOR_DEFAULT;
                    } else {
                        g_TextLib.bCurrentFontColor = FONT_COLOR_YELLOW;
                    }
                    lpszText++;
                    break;

                case '$':
                    //
                    // Set the delay time of text-displaying
                    //
                    g_TextLib.iDelayTime = atoi(lpszText + 1) * 10 / 7;
                    lpszText += 3;
                    break;

                case '~':
                    //
                    // Delay for a period and quit
                    //
                    UTIL_Delay(atoi(lpszText + 1) * 80 / 7);
                    g_TextLib.nCurrentDialogLine = 0;
                    g_TextLib.fUserSkip = false;
                    return; // don't go further

                case ')':
                    //
                    // Set the waiting icon
                    //
                    g_TextLib.bIcon = 1;
                    lpszText++;
                    break;

                case '(':
                    //
                    // Set the waiting icon
                    //
                    g_TextLib.bIcon = 2;
                    lpszText++;
                    break;

                case '\\':
                    lpszText++;

                default:
                    if (*lpszText & 0x80) {
                        text[0] = lpszText[0];
                        text[1] = lpszText[1];
                        text[2] = '\0';
                        lpszText += 2;
                    } else {
                        text[0] = *lpszText;
                        text[1] = '\0';
                        lpszText++;
                    }

                    PAL_DrawText(text, PAL_XY(x, y), g_TextLib.bCurrentFontColor, true, true);
                    x += ((text[0] & 0x80) ? 16 : 8);

                    if (!g_TextLib.fUserSkip) {
                        PAL_ClearKeyState();
                        UTIL_Delay(g_TextLib.iDelayTime * 8);

                        if (g_InputState.dwKeyPress & (kKeySearch | kKeyMenu)) {
                            //
                            // User pressed a key to skip the dialog
                            //
                            g_TextLib.fUserSkip = true;
                        }
                    }
                }
            }

            g_TextLib.posIcon = PAL_XY(x, y);
            g_TextLib.nCurrentDialogLine++;
        }
    }
}

/*++
目的：
检查脚本在显示文本时是否使用了RNG播放参数。
参数：
没有。
返回值：
如果脚本使用RNG播放参数，则为TRUE，否则为FALSE。
--*/
bool PAL_DialogIsPlayingRNG(void) { return g_TextLib.fPlayingRNG; }

/*++
目的：
释放文本使用的内存。
参数：
没有。
返回值：
没有。
--*/
void PAL_FreeText(void) {
    if (g_TextLib.lpMsgBuf != NULL) {
        free(g_TextLib.lpMsgBuf);
        g_TextLib.lpMsgBuf = NULL;
    }

    if (g_TextLib.lpMsgOffset != NULL) {
        free(g_TextLib.lpMsgOffset);
        g_TextLib.lpMsgOffset = NULL;
    }

    if (g_TextLib.lpWordBuf != NULL) {
        free(g_TextLib.lpWordBuf);
        g_TextLib.lpWordBuf = NULL;
    }
}

/*++
目的：
获取指定的消息。
参数：
[IN]wNumMsg-请求消息的编号。
返回值：
指向所请求消息的指针。如果未找到，则为NULL。
--*/
const char *PAL_GetMsg(uint16_t wNumMsg) {
    static char buf[256];
    uint32_t dwOffset, dwSize;

    if (wNumMsg >= PAL_ADDITIONAL_MSG_SECOND) {
        return PAL_NEW_GetNewMsg(gpGlobals->lpObjectNewMsg, wNumMsg - PAL_ADDITIONAL_MSG_SECOND);
    }

    if (wNumMsg >= g_TextLib.nMsgs) {
        return NULL;
    }

    dwOffset = SWAP32(g_TextLib.lpMsgOffset[wNumMsg]);
    dwSize = SWAP32(g_TextLib.lpMsgOffset[wNumMsg + 1]) - dwOffset;
    assert(dwSize < 255);

    memcpy(buf, &g_TextLib.lpMsgBuf[dwOffset], dwSize);
    buf[dwSize] = '\0';

    return buf;
}

// C语言中,形参是实参的副本,包括指针，指针的内容也许会在调用函数后变化，但指针本身不会
const char *PAL_NEW_GetNewMsg(LPOBJECTNEWMSG lpObjectNewMsg, uint16_t wNumMsg) {
    int i = 0;
    while (lpObjectNewMsg != NULL) {
        if (i == wNumMsg) {
            return lpObjectNewMsg->lpMsg;
        } else {
            lpObjectNewMsg = lpObjectNewMsg->next;
            i++;
        }
    }
    return NULL;
}

/*++
目的：
检查屏幕上是否有对话文本。
参数：
没有。
返回值：
如果屏幕上有对话框文本，则为TRUE，否则为FALSE。
--*/
bool PAL_IsInDialog(void) { return (g_TextLib.nCurrentDialogLine != 0); }
