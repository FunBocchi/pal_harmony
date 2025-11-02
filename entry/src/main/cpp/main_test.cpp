//
// Created on 2025/10/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".
#include "main_test.h"
#include "font.h"
#include "game.h"
#include "input.h"
#include "itemmenu.h"
#include "res.h"
#include "rngplay.h"
#include "sound.h"
#include "uigame.h"
#include <cstdint>

#define BITMAPNUM_SPLASH_UP 0x26
#define BITMAPNUM_SPLASH_DOWN 0x27
#define SPRITENUM_SPLASH_TITLE 0x47
#define SPRITENUM_SPLASH_CRANE 0x49
#define NUM_RIX_TITLE 0x5
void init_main() {
    // 原版初始化函数
    PAL_Init();
    // 移植添加的初始函数
}

void tall_main() {
//    SAMPLE_LOGI("帧刷新开始");
    VIDEO_UpdateScreen(NULL);
}
// 原版初始化函数
static void PAL_Init() {
    if (VIDEO_Init(window_width, window_height, true) == 0) {
        SAMPLE_LOGI("0图像系统初始化成功！！");
        int e;
        e = PAL_InitGlobals(); // 已添加
        if (e == 0) {
            SAMPLE_LOGI("1PAL_InitGlobals初始化成功: %{public}d.", e);
        }
        // 加载字体
        e = PAL_InitFont(); // 已添加
        if (e == 0) {
            SAMPLE_LOGI("2PAL_InitFont初始化成功: %{public}d.", e);
        }
        // 初始化UI
        e = PAL_InitUI(); // 已添加
        if (e == 0) {
            SAMPLE_LOGI("3PAL_InitUI初始化成功: %{public}d.", e);
        }
        // 初始化游戏中的文本
        e = PAL_InitText(); // 已添加
        if (e == 0) {
            SAMPLE_LOGI("4PAL_InitText初始化成功 %{public}d.", e);
        }
        e = PAL_New_InitNewText();
        if (e == 0) {
            SAMPLE_LOGI("5PAL_New_InitNewText初始化成功 %{public}d.", e);
        }
        SAMPLE_LOGI("=======共5个函数初始化成功");
        PAL_InitInput();
        PAL_InitResources();
    }
}
// 移植添加的初始函数
void PAL_Init_01() {
    init_sound();
//        PAL_OpeningMenu();

    // 显示商标屏幕
    PAL_TrademarkScreen();
    // 游戏启动画面
    PAL_SplashScreen();
    //
    // Run the main game routine
    // 游戏启动画面
    //
    PAL_GameMain();

}


/*++
目的：
免费游戏所需的一切。
参数：
没有。
返回值：
没有。
--*/
void PAL_Shutdown(void) {
//	SOUND_CloseAudio();
    PAL_FreeFont();
    PAL_FreeResources();
    PAL_FreeGlobals();
    PAL_FreeUI();
    PAL_FreeText();
//	PAL_ShutdownInput();
    VIDEO_Shutdown();

//	UTIL_CloseLog();
//
//	SDL_Quit();
#if defined(GPH)
    chdir("/usr/gp2x");
    execl("./gp2xmenu", "./gp2xmenu", NULL);
#endif
}


/*++
目的：
显示商标屏幕。
参数：
没有。
返回值：
没有。
--*/
void PAL_TrademarkScreen(void) {
    PAL_SetPalette(3, false);
    PAL_RNGPlay(6, 0, 1000, 25);
    UTIL_Delay(1000);
    PAL_FadeOut(1);
}

/*++
目的：
显示启动画面。
参数：
没有。
返回值：
没有。
--*/
void PAL_SplashScreen(void) {
    SDL_Color *palette = PAL_GetPalette(1, false);
    SDL_Color rgCurrentPalette[256];
    SDL_Surface *lpBitmapDown, *lpBitmapUp;
#ifdef BIG_RESOLUTION
    // SDL_Surface   *surBitmapCrane, *surBitmapTitle;
#endif
    SDL_Rect srcrect, dstrect;
    unsigned char *lpSpriteCrane;
    unsigned char *lpBitmapTitle;
    unsigned char *buf, *buf2;
    int cranepos[9][3], i, iImgPos = 200, iCraneFrame = 0, iTitleHeight;
    uint32_t dwTime, dwBeginTime;
    bool fUseCD = true;

    if (palette == NULL) {
        fprintf(stderr, "ERROR: PAL_SplashScreen(): palette == NULL\n");
        return;
    }

    //
    // Allocate all the needed memory at once for simplification
    //
    buf = (unsigned char *)UTIL_calloc(1, 320 * 200 * 2);
    buf2 = (unsigned char *)(buf + 320 * 200);
    lpSpriteCrane = (unsigned char *)buf2 + 32000;

    //
    // Create the surfaces
    //
    lpBitmapDown = SDL_CreateRGBSurface(0, 320, 200, 8, 0, 0, 0, 0);
    lpBitmapUp = SDL_CreateRGBSurface(0, 320, 200, 8, 0, 0, 0, 0);

#ifdef BIG_RESOLUTION
// 	surBitmapCrane = SDL_CreateRGBSurface(gpScreen->flags, 320, 200, 8,
// 		gpScreen->format->Rmask, gpScreen->format->Gmask, gpScreen->format->Bmask,
// 		gpScreen->format->Amask);
// 	surBitmapTitle = SDL_CreateRGBSurface(gpScreen->flags, 320, 200, 8,
// 		gpScreen->format->Rmask, gpScreen->format->Gmask, gpScreen->format->Bmask,
// 		gpScreen->format->Amask);
#endif

#if 1
    SDL_SetSurfacePalette(lpBitmapDown, gpScreen->Palette_);
    SDL_SetSurfacePalette(lpBitmapUp, gpScreen->Palette_);
#ifdef BIG_RESOLUTION
    // SDL_SetSurfacePalette(surBitmapCrane, gpScreen->format->palette);
    // SDL_SetSurfacePalette(surBitmapTitle, gpScreen->format->palette);
#endif
#else
    SDL_SetPalette(lpBitmapDown, SDL_LOGPAL | SDL_PHYSPAL, VIDEO_GetPalette(), 0, 256);
    SDL_SetPalette(lpBitmapUp, SDL_LOGPAL | SDL_PHYSPAL, VIDEO_GetPalette(), 0, 256);
#endif

    //
    // Read the bitmaps
    //
    PAL_MKFReadChunk(buf, 320 * 200, BITMAPNUM_SPLASH_UP, gpGlobals->f.fpFBP);
    Decompress(buf, buf2, 320 * 200);
    PAL_FBPBlitToSurface(buf2, lpBitmapUp);
    PAL_MKFReadChunk(buf, 320 * 200, BITMAPNUM_SPLASH_DOWN, gpGlobals->f.fpFBP);
    Decompress(buf, buf2, 320 * 200);
    PAL_FBPBlitToSurface(buf2, lpBitmapDown);
    PAL_MKFReadChunk(buf, 32000, SPRITENUM_SPLASH_TITLE, gpGlobals->f.fpMGO);
    Decompress(buf, buf2, 32000);
    lpBitmapTitle = (unsigned char *)PAL_SpriteGetFrame(buf2, 0);
    PAL_MKFReadChunk(buf, 32000, SPRITENUM_SPLASH_CRANE, gpGlobals->f.fpMGO);
    Decompress(buf, lpSpriteCrane, 32000);

    iTitleHeight = PAL_RLEGetHeight(lpBitmapTitle);
    lpBitmapTitle[2] = 0;
    lpBitmapTitle[3] = 0; // HACKHACK

    //
    // Generate the positions of the cranes
    //
    for (i = 0; i < 9; i++) {
        cranepos[i][0] = RandomLong(300, 600);
        cranepos[i][1] = RandomLong(0, 80);
        cranepos[i][2] = RandomLong(0, 8);
    }

    //
    // Play the title music
    //
//    if (!SOUND_PlayCDA(7)) {
    fUseCD = false;
    PAL_PlayMUS(NUM_RIX_TITLE, true, 2);
//    }

    //
    // Clear all of the events and key states
    //

    PAL_ClearKeyState();

    dwBeginTime = SDL_GetTicks();

    srcrect.x = 0;
    srcrect.w = 320;
    dstrect.x = 0;
    dstrect.w = 320;

    while (true) {
        dwTime = SDL_GetTicks() - dwBeginTime;

        //
        // Set the palette
        //
        if (dwTime < 15000) {
            for (i = 0; i < 256; i++) {
                rgCurrentPalette[i].r = (uint8_t)(palette[i].r * ((float)dwTime / 15000));
                rgCurrentPalette[i].g = (uint8_t)(palette[i].g * ((float)dwTime / 15000));
                rgCurrentPalette[i].b = (uint8_t)(palette[i].b * ((float)dwTime / 15000));
            }
        }

        VIDEO_SetPalette(rgCurrentPalette);
#if 1
        SDL_SetSurfacePalette(lpBitmapDown, gpScreen->Palette_);
        SDL_SetSurfacePalette(lpBitmapUp, gpScreen->Palette_);
#ifdef BIG_RESOLUTION
        // SDL_SetSurfacePalette(surBitmapCrane, gpScreen->format->palette);
        // SDL_SetSurfacePalette(surBitmapTitle, gpScreen->format->palette);
#endif
#else
        SDL_SetPalette(lpBitmapDown, SDL_LOGPAL | SDL_PHYSPAL, VIDEO_GetPalette(), 0, 256);
        SDL_SetPalette(lpBitmapUp, SDL_LOGPAL | SDL_PHYSPAL, VIDEO_GetPalette(), 0, 256);
#endif

        //
        // Draw the screen
        //
        if (iImgPos > 1) {
            iImgPos--;
        }

        //
        // The upper part...
        //
        srcrect.y = iImgPos;
        srcrect.h = 200 - iImgPos;

        dstrect.y = 0;
        dstrect.h = srcrect.h;

#ifdef BIG_RESOLUTION
// 		dstrect.x = 0;
// 		dstrect.y = 0;
// 		dstrect.h = g_iSurfaceHeight;
// 		dstrect.w = g_iSurfaceWidth;
// 		SDL_SoftStretch(lpBitmapUp, NULL, gpScreen, &dstrect);
        SDL_BlitSurface(lpBitmapUp, &srcrect, gpScreen, &dstrect);
#else
        SDL_BlitSurface(lpBitmapUp, &srcrect, gpScreen, &dstrect);
#endif
        //
        // The lower part...
        //
        srcrect.y = 0;
        srcrect.h = iImgPos;

        dstrect.y = 200 - iImgPos;
        dstrect.h = srcrect.h;

#ifdef BIG_RESOLUTION
// 		dstrect.x = 0;
// 		dstrect.y = (200 - iImgPos) * g_iSurfaceHeight / 200;
// 		dstrect.h = g_iSurfaceHeight;
// 		dstrect.w = g_iSurfaceWidth;
// 		SDL_SoftStretch(lpBitmapDown, NULL, gpScreen, &dstrect);
        SDL_BlitSurface(lpBitmapDown, &srcrect, gpScreen, &dstrect);
#else
        SDL_BlitSurface(lpBitmapDown, &srcrect, gpScreen, &dstrect);
#endif
        //
        // Draw the cranes...
        // 仙鹤
        for (i = 0; i < 9; i++) {
            const unsigned char *lpFrame =
                PAL_SpriteGetFrame(lpSpriteCrane, cranepos[i][2] = (cranepos[i][2] + (iCraneFrame & 1)) % 8);
            cranepos[i][1] += ((iImgPos > 1) && (iImgPos & 1)) ? 1 : 0;
            PAL_RLEBlitToSurface(lpFrame, gpScreen, PAL_XY(cranepos[i][0], cranepos[i][1]));
            cranepos[i][0]--;
        }
        iCraneFrame++;

        //
        // Draw the title...
        //
        if (PAL_RLEGetHeight(lpBitmapTitle) < iTitleHeight) {
            //
            // HACKHACK
            //
            uint16_t w = lpBitmapTitle[2] | (lpBitmapTitle[3] << 8);
            w++;
            lpBitmapTitle[2] = (w & 0xFF);
            lpBitmapTitle[3] = (w >> 8);
        }

#ifdef BIG_RESOLUTION
        PAL_RLEBlitToSurface(lpBitmapTitle, gpScreen, PAL_XY(255, 10));
#else
        PAL_RLEBlitToSurface(lpBitmapTitle, gpScreen, PAL_XY(255, 10));
#endif
        VIDEO_UpdateScreen(NULL);

        //
        // Check for keypress...
        //
        if (g_InputState.dwKeyPress & (kKeyMenu | kKeySearch)) {
            //
            // User has pressed a key...
            //
            lpBitmapTitle[2] = iTitleHeight & 0xFF;
            lpBitmapTitle[3] = iTitleHeight >> 8; // HACKHACK

#ifdef BIG_RESOLUTION
            PAL_RLEBlitToSurface(lpBitmapTitle, gpScreen, PAL_XY(255, 10));
#else
            PAL_RLEBlitToSurface(lpBitmapTitle, gpScreen, PAL_XY(255, 10));
#endif
            VIDEO_UpdateScreen(NULL);

            if (dwTime < 15000) {
                //
                // If the picture has not completed fading in, complete the rest
                //
                while (dwTime < 15000) {
                    for (i = 0; i < 256; i++) {
                        rgCurrentPalette[i].r = (uint8_t)(palette[i].r * ((float)dwTime / 15000));
                        rgCurrentPalette[i].g = (uint8_t)(palette[i].g * ((float)dwTime / 15000));
                        rgCurrentPalette[i].b = (uint8_t)(palette[i].b * ((float)dwTime / 15000));
                    }
                    VIDEO_SetPalette(rgCurrentPalette);
#if 1
                    SDL_SetSurfacePalette(lpBitmapDown, gpScreen->Palette_);
                    SDL_SetSurfacePalette(lpBitmapUp, gpScreen->Palette_);
#else
                    SDL_SetPalette(lpBitmapDown, SDL_PHYSPAL | SDL_LOGPAL, VIDEO_GetPalette(), 0, 256);
                    SDL_SetPalette(lpBitmapUp, SDL_PHYSPAL | SDL_LOGPAL, VIDEO_GetPalette(), 0, 256);
#endif
                    UTIL_Delay(8);
                    dwTime += 250;
                }
                UTIL_Delay(500);
            }

            //
            // Quit the splash screen
            //
            break;
        }

        //
        // Delay a while...
        //
        while (SDL_GetTicks() - dwBeginTime < dwTime + 85) {
            SDL_Delay(5);
        }
    }

    SDL_FreeSurface(lpBitmapDown);
    SDL_FreeSurface(lpBitmapUp);
    free(buf);

    if (!fUseCD) {
        PAL_PlayMUS(0, false, 1);
    }

    PAL_FadeOut(1);
}