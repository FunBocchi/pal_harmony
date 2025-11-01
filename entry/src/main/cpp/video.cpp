//
// Created on 2025/10/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

/*++
目的：
更新lpRect指定的屏幕区域。
参数：
[IN]lpRect-要更新的屏幕区域。
返回值：
没有。
--*/
#include "video.h"
#include "util.h"
#include <cstddef>
#include <cstdint>

// Screen buffer
SDL_Surface *gpScreen = NULL;

// Backup screen buffer
SDL_Surface *gpScreenBak = NULL;

// The real screen surface
SDL_Surface *gpScreenReal = NULL;

static bool bScaleScreen = true;
// Shake times and level
static unsigned short g_wShakeTime = 0;
static unsigned short g_wShakeLevel = 0;

// Initial screen size
static unsigned short g_wInitialWidth = 320;
static unsigned short g_wInitialHeight = 200;

volatile bool g_bRenderPaused = false;
//20251013 朝闻验证通过
void VIDEO_UpdateScreen(const SDL_Rect *lpRect) {

    SDL_Rect srcrect, dstrect;
    short offset = 240 - 200;
    short screenRealHeight = gpScreenReal->h;
    short screenRealY = 0;


    if (g_bRenderPaused) {
        return;
    }
    //
    // Lock surface if needed
    //
    if (SDL_MUSTLOCK(gpScreenReal)) {
        if (SDL_LockSurface(gpScreenReal) < 0)
            return;
    }

    if (!bScaleScreen) {
        screenRealHeight -= offset;
        screenRealY = offset / 2;
    }

    if (lpRect != NULL) {
        dstrect.x = (short)((int)(lpRect->x) * gpScreenReal->w / gpScreen->w);
        dstrect.y = (short)((int)(screenRealY + lpRect->y) * screenRealHeight / gpScreen->h);
        dstrect.w = (unsigned short)((uint32_t)(lpRect->w) * gpScreenReal->w / gpScreen->w);
        dstrect.h = (unsigned short)((uint32_t)(lpRect->h) * screenRealHeight / gpScreen->h);


        // 缩放画面尺寸使其与实际显示区域匹配 未完成该方法 替换为将源图像直接粘贴在指定位置，不进行缩放
        SDL_SoftStretch(gpScreen, (SDL_Rect *)lpRect, gpScreenReal, &dstrect);

        // 未实现该方法 代码空过
        if (SDL_MUSTLOCK(gpScreenReal)) {
            SDL_UnlockSurface(gpScreenReal);
        }

        /* 硬件提高渲染效果 未启用
        SDL_UpdateTexture(gpTexture, NULL, gpScreenReal->pixels, gpScreenReal->pitch);
        SDL_RenderCopy(gpRenderer, gpTexture, NULL, NULL);
        if (gpTouchOverlay) {
            SDL_RenderCopy(gpRenderer, gpTouchOverlay, NULL, NULL);
        }
        SDL_RenderPresent(gpRenderer);
        */
        // cpu处理方案 将图像缓存输出到屏幕
        SDL_UpdateRect(gpScreenReal, dstrect.x, dstrect.y, dstrect.w, dstrect.h);

    } else if (g_wShakeTime != 0) {
        //
        // Shake the screen
        //
        srcrect.x = 0;
        srcrect.y = 0;
        srcrect.w = 320;
        srcrect.h = 200 - g_wShakeLevel;

        dstrect.x = 0;
        dstrect.y = screenRealY;
        dstrect.w = 320 * gpScreenReal->w / gpScreen->w;
        dstrect.h = (200 - g_wShakeLevel) * screenRealHeight / gpScreen->h;

        if (g_wShakeTime & 1) {
            srcrect.y = g_wShakeLevel;
        } else {
            dstrect.y = (screenRealY + g_wShakeLevel) * screenRealHeight / gpScreen->h;
        }
        // 图像软拉伸的函数
        SDL_SoftStretch(gpScreen, &srcrect, gpScreenReal, &dstrect);

        if (g_wShakeTime & 1) {
            dstrect.y = (screenRealY + screenRealHeight - g_wShakeLevel) * screenRealHeight / gpScreen->h;
        } else {
            dstrect.y = screenRealY;
        }

        dstrect.h = g_wShakeLevel * screenRealHeight / gpScreen->h;
        // 填充矩形区域
        SDL_FillRect(gpScreenReal, &dstrect, 0);

        if (SDL_MUSTLOCK(gpScreenReal)) {
            SDL_UnlockSurface(gpScreenReal);
        }

        /*硬件加速方案 未实现 等价方案
                // 将像素数据更新到现有的纹理
                SDL_UpdateTexture(gpTexture, NULL, gpScreenReal->pixels, gpScreenReal->pitch);
                // 将纹理复制到渲染器目标
                SDL_RenderCopy(gpRenderer, gpTexture, NULL, NULL);
                if (gpTouchOverlay) {
                    SDL_RenderCopy(gpRenderer, gpTouchOverlay, NULL, NULL);
                }
                // 用于更新屏幕显示的函数，它将渲染器中的内容提交到窗口
                SDL_RenderPresent(gpRenderer);
        */
        SDL_UpdateRect(gpScreenReal, 0, 0, gpScreenReal->w, gpScreenReal->h);

        g_wShakeTime--;
    } else {
        SAMPLE_LOGI("VIDEO_UpdateScreen(NULL) 默认全屏刷新");
        dstrect.x = 0;
        dstrect.y = screenRealY;
        dstrect.w = gpScreenReal->w;
        dstrect.h = screenRealHeight;

        SDL_SoftStretch(gpScreen, NULL, gpScreenReal, &dstrect);


        if (SDL_MUSTLOCK(gpScreenReal)) {
            SDL_UnlockSurface(gpScreenReal);
        }


        /* 硬件加速方案未实现
        SDL_UpdateTexture(gpTexture, NULL, gpScreenReal->pixels, gpScreenReal->pitch);
        SDL_RenderCopy(gpRenderer, gpTexture, NULL, NULL);
        if (gpTouchOverlay) {
            SDL_RenderCopy(gpRenderer, gpTouchOverlay, NULL, NULL);
        }
        SDL_RenderPresent(gpRenderer);
        */
        uint32_t *t2 = (uint32_t *)gpScreenReal->pixels;

        uint32_t a = t2[2];
        SDL_UpdateRect(gpScreenReal, 0, 0, gpScreenReal->w, gpScreenReal->h);
    }
}

/*++ 20251013 朝闻验证通过
目的：
初始化视频子系统。
参数：
[IN]wScreenWidth-屏幕的宽度。
[IN]wScreenHeight-屏幕的高度。
[IN]fFullScreen-TRUE表示使用全屏模式，FALSE表示使用窗口模式。
返回值：
0=成功，-1=创建屏幕表面失败，
-2=无法创建屏幕缓冲区。
--*/
int VIDEO_Init(unsigned short wScreenWidth, unsigned short wScreenHeight, bool fFullScreen) {
    SDL_Surface *overlay;
//    g_wInitialWidth = wScreenWidth;
//    g_wInitialHeight = wScreenHeight;
    //
    // Create the screen buffer and the backup screen buffer.
    //
    gpScreen = SDL_CreateRGBSurface(SDL_SWSURFACE, 320, 200, 8, 0, 0, 0, 0);
    gpScreenBak = SDL_CreateRGBSurface(SDL_SWSURFACE, 320, 200, 8, 0, 0, 0, 0);
    gpScreenReal = SDL_CreateRGBSurface(SDL_SWSURFACE, 320, 200, 32, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
    //
    // Failed?
    //
    if (gpScreen == NULL || gpScreenBak == NULL || gpScreenReal == NULL) {
        if (gpScreen != NULL) {
            SDL_FreeSurface(gpScreen);
            gpScreen = NULL;
        }

        if (gpScreenBak != NULL) {
            SDL_FreeSurface(gpScreenBak);
            gpScreenBak = NULL;
        }

        if (gpScreenReal != NULL) {
            SDL_FreeSurface(gpScreenReal);
            gpScreenReal = NULL;
        }
        return -2;
    }
    return 0;
}

/*++ 20251013 朝闻验证通过
目的：
设置屏幕的调色板。
参数：
[IN]rgPalette-256色数组。
返回值：
没有。
--*/
void VIDEO_SetPalette(SDL_Color rgPalette[256]) {

    int i;

    SDL_Palette *palette = (SDL_Palette *)calloc(1, sizeof(SDL_Palette));
    palette->colors = (SDL_Color *)calloc(256, sizeof(SDL_Color));
    palette->ncolor = 256;

    if (palette == NULL) {
        return;
    }

    for (i = 0; i < 256; i++) {
        palette->colors[i]=rgPalette[i];
//        palette->colors[i].r = rgPalette[i].r;
//        palette->colors[i].g = rgPalette[i].g;
//        palette->colors[i].b = rgPalette[i].b;
    }


    SDL_SetSurfacePalette(gpScreen, palette);

    SDL_SetSurfacePalette(gpScreenBak, palette);

    //
    // HACKHACK: need to invalidate gpScreen->map otherwise the palette
    // would not be effective during blit
    //
    /*

    SDL_SetSurfaceColorMod(gpScreen, 0, 0, 0);
    SDL_SetSurfaceColorMod(gpScreen, 0xFF, 0xFF, 0xFF);
    SDL_SetSurfaceColorMod(gpScreenBak, 0, 0, 0);
    SDL_SetSurfaceColorMod(gpScreenBak, 0xFF, 0xFF, 0xFF);
    */
    VIDEO_UpdateScreen(NULL);

//    SDL_FreePalette(palette);
}

/*++
目的：
获取屏幕的当前调色板。
参数：
没有。
返回值：
指向当前调色板的指针。
--*/
SDL_Color *VIDEO_GetPalette(void) { return gpScreen->Palette_->colors; }

/*++
目的：
备份屏幕缓冲区。
参数：
没有。
返回值：
没有。
--*/
void VIDEO_BackupScreen(void) { SDL_BlitSurface(gpScreen, NULL, gpScreenBak, NULL); }
/*++
目的：
恢复已使用VIDEO_BackupScreen（）保存的屏幕缓冲区。
参数：
没有。
返回值：
没有。
--*/
void VIDEO_RestoreScreen(void) { SDL_BlitSurface(gpScreenBak, NULL, gpScreen, NULL); }

/*++
目的：
设置屏幕抖动时间和级别。
参数：
[IN]wShakeTime-我们应该摇动屏幕多少次。
[IN]wShakeLevel-摇晃程度。
返回值：
没有。
--*/
void VIDEO_ShakeScreen(uint16_t wShakeTime, uint16_t wShakeLevel) {
    g_wShakeTime = wShakeTime;
    g_wShakeLevel = wShakeLevel;
}

/*++
目的：
从备份屏幕缓冲区渐变到当前屏幕缓冲区。
注意：这将破坏备份缓冲区。
参数：
[IN]wSpeed-衰落速度（值越大，越慢）。
返回值：
没有。
--*/
void VIDEO_FadeScreen(uint16_t wSpeed) {
    int i, j, k;
    uint32_t time;
    uint8_t a, b;
    const int rgIndex[6] = {0, 3, 1, 5, 2, 4};
    SDL_Rect dstrect;
    short offset = 240 - 200;
    short screenRealHeight = gpScreenReal->h;
    short screenRealY = 0;

    //
    // Lock surface if needed
    //
    if (SDL_MUSTLOCK(gpScreenReal)) {
        if (SDL_LockSurface(gpScreenReal) < 0)
            return;
    }

    if (!bScaleScreen) {
        screenRealHeight -= offset;
        screenRealY = offset / 2;
    }

//    time = SDL_GetTicks();

    wSpeed++;
    wSpeed *= 10;

    for (i = 0; i < 12; i++) {
        for (j = 0; j < 6; j++) {

            /*区域内为延时函数 每次执行 VIDEO_FadeScreen 将延时5ms 后续将在帧函数中调用，故不需要引用延时函数
            PAL_ProcessEvent();
            while (SDL_GetTicks() <= time) {
                // 音频函数
                PAL_ProcessEvent();
                SDL_Delay(5);
            }
            time = SDL_GetTicks() + wSpeed;
            */
            //
            // Blend the pixels in the 2 buffers, and put the result into the
            // backup buffer
            //
            for (k = rgIndex[j]; k < gpScreen->pitch * gpScreen->h; k += 6) {
                a = ((unsigned char *)(gpScreen->pixels))[k];
                b = ((unsigned char *)(gpScreenBak->pixels))[k];

                if (i > 0) {
                    if ((a & 0x0F) > (b & 0x0F)) {
                        b++;
                    } else if ((a & 0x0F) < (b & 0x0F)) {
                        b--;
                    }
                }

                ((unsigned char *)(gpScreenBak->pixels))[k] = ((a & 0xF0) | (b & 0x0F));
            }

            //
            // Draw the backup buffer to the screen
            //
            if (g_wShakeTime != 0) {
                //
                // Shake the screen
                //
                SDL_Rect srcrect, dstrect;

                srcrect.x = 0;
                srcrect.y = 0;
                srcrect.w = 320;
                srcrect.h = 200 - g_wShakeLevel;

                dstrect.x = 0;
                dstrect.y = screenRealY;
                dstrect.w = 320 * gpScreenReal->w / gpScreen->w;
                dstrect.h = (200 - g_wShakeLevel) * screenRealHeight / gpScreen->h;

                if (g_wShakeTime & 1) {
                    srcrect.y = g_wShakeLevel;
                } else {
                    dstrect.y = (screenRealY + g_wShakeLevel) * screenRealHeight / gpScreen->h;
                }

                SDL_SoftStretch(gpScreenBak, &srcrect, gpScreenReal, &dstrect);

                if (g_wShakeTime & 1) {
                    dstrect.y = (screenRealY + screenRealHeight - g_wShakeLevel) * screenRealHeight / gpScreen->h;
                } else {
                    dstrect.y = screenRealY;
                }

                dstrect.h = g_wShakeLevel * screenRealHeight / gpScreen->h;

                SDL_FillRect(gpScreenReal, &dstrect, 0);

                SDL_UpdateRect(gpScreenReal, 0, 0, gpScreenReal->w, gpScreenReal->h);

                g_wShakeTime--;
            } else {
                dstrect.x = 0;
                dstrect.y = screenRealY;
                dstrect.w = gpScreenReal->w;
                dstrect.h = screenRealHeight;

                SDL_SoftStretch(gpScreenBak, NULL, gpScreenReal, &dstrect);

                SDL_UpdateRect(gpScreenReal, 0, 0, gpScreenReal->w, gpScreenReal->h);
            }
        }
    }

    if (SDL_MUSTLOCK(gpScreenReal)) {
        SDL_UnlockSurface(gpScreenReal);
    }

    //
    // Draw the result buffer to the screen as the final step
    //
    VIDEO_UpdateScreen(NULL);
}

/*++
目的：
关闭视频子系统。
参数：
没有。
返回值：
没有。
--*/
void VIDEO_Shutdown(void) { SAMPLE_LOGI("关闭视频子系统"); }

/*++
目的：
将屏幕从备份屏幕缓冲区切换到当前屏幕缓冲区。
注意：这将破坏备份缓冲区。
参数：
[IN]wSpeed-衰落速度（值越大，越慢）。
返回值：
没有。
--*/
void VIDEO_SwitchScreen(uint16_t wSpeed) {
    int i, j;
    const int rgIndex[6] = {0, 3, 1, 5, 2, 4};
    SDL_Rect dstrect;

    short offset = 240 - 200;
    short screenRealHeight = gpScreenReal->h;
    short screenRealY = 0;

    if (!bScaleScreen) {
        screenRealHeight -= offset;
        screenRealY = offset / 2;
    }

    wSpeed++;
    wSpeed *= 10;

    for (i = 0; i < 6; i++) {
        for (j = rgIndex[i]; j < gpScreen->pitch * gpScreen->h; j += 6) {
            ((unsigned char *)(gpScreenBak->pixels))[j] = ((unsigned char *)(gpScreen->pixels))[j];
        }

        //
        // Draw the backup buffer to the screen
        //
        dstrect.x = 0;
        dstrect.y = screenRealY;
        dstrect.w = gpScreenReal->w;
        dstrect.h = screenRealHeight;

        SDL_SoftStretch(gpScreenBak, NULL, gpScreenReal, &dstrect);

        SDL_UpdateRect(gpScreenReal, 0, 0, gpScreenReal->w, gpScreenReal->h);

      UTIL_Delay(wSpeed);
    }
}