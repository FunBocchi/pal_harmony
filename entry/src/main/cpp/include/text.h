//
// Created on 2025/10/13.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_TEXT_H
#define PAL_HARMONY_1_0_TEXT_H
#include "My_SDL.h"
#include "video.h"


typedef struct tagOBJECTNEWMSG {
    char *lpMsg;
    struct tagOBJECTNEWMSG *next;
} OBJECTNEWMSG, *LPOBJECTNEWMSG;


typedef enum tagDIALOGPOSITION { kDialogUpper = 0, kDialogCenter, kDialogLower, kDialogCenterWindow } DIALOGLOCATION;

#define PAL_ADDITIONAL_WORD_FIRST 10000


#define PAL_ADDITIONAL_WORD_SECOND 20001
#define PAL_ADDITIONAL_MSG_SECOND 20001

const char *PAL_GetWord(uint16_t wNumWord);
const char *PAL_New_GetNewWord(uint16_t wNumWord);
void PAL_DrawText(const char *lpszText, uint32_t pos, char bColor, bool fShadow, bool fUpdate);
int PAL_InitText(void);
void PAL_StartDialog(uint8_t bDialogLocation, uint8_t bFontColor, int iNumCharFace, bool fPlayingRNG);
void PAL_EndDialog(void);
void PAL_ClearDialog(bool fWaitForKey);
void PAL_DialogWaitForKey(void);
int PAL_New_InitNewText(void);
void PAL_New_FreeNewText(LPOBJECTNEWMSG lpObjectNewMsg);
void PAL_DialogSetDelayTime(int iDelayTime);
void PAL_ShowDialogText(const char *lpszText);
bool PAL_DialogIsPlayingRNG(void);
void PAL_FreeText(void);
const char *PAL_GetMsg(uint16_t wNumMsg);
const char *PAL_NEW_GetNewMsg(LPOBJECTNEWMSG lpObjectNewMsg, uint16_t wNumMsg);
bool PAL_IsInDialog(void) ;
#endif // PAL_HARMONY_1_0_TEXT_H
