//
// Created on 2025/10/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_VIDEO_H
#define PAL_HARMONY_1_VIDEO_H
#include "My_SDL.h"

extern SDL_Surface *gpScreen;
extern SDL_Surface *gpScreenBak;
extern SDL_Surface *gpScreenReal;
extern volatile bool g_bRenderPaused;

// 更新图像区域
void VIDEO_UpdateScreen(const SDL_Rect *lpRect);
// 初始化视频子系统。
int VIDEO_Init(unsigned short wScreenWidth, unsigned short wScreenHeight, bool fFullScreen);

void VIDEO_SetPalette(SDL_Color *p);
SDL_Color *VIDEO_GetPalette(void);
void VIDEO_BackupScreen(void);
void VIDEO_RestoreScreen(void);
void VIDEO_ShakeScreen(uint16_t, uint16_t);
void VIDEO_FadeScreen(uint16_t wSpeed);
void VIDEO_Shutdown(void);
//需要解决延时函数如何在运行环境解决问题 20251013 朝闻
void VIDEO_SwitchScreen(uint16_t wSpeed);
#endif // PAL_HARMONY_1_VIDEO_H
