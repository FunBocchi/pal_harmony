//
// Created on 2025/10/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "palette.h"
#include "global.h"
#include "input.h"
#include "play.h"
#include "scene.h"
#include "video.h"
#include <cstdint>
/*++
目的：
在pat.mkf文件中获取指定的调色板。
参数：
[IN]iPaleteNum-调色板的编号。
[IN]f夜间-无论是否使用夜间调色板。
返回值：
指向调色板的指针。如果失败，则返回NULL。
--*/
SDL_Color *PAL_GetPalette(int iPaletteNum, bool fNight) {
    static SDL_Color palette[256];
    uint8_t buf[1536];
    int i;
    RawFile *fp;

    fp = UTIL_OpenRequiredFile("PAT.MKF");
    //
    // Read the palette data from the pat.mkf file
    //
    i = PAL_MKFReadChunk(buf, 1536, iPaletteNum, fp);

    fclose(fp);

    if (i < 0) {
        //
        // Read failed
        //
        SAMPLE_LOGE("PAT.MKF 文件读取失败");
        return NULL;
    } else if (i <= 256 * 3) {
        //
        // There is no night colors in the palette
        //
        fNight = false;
    }

    for (i = 0; i < 256; i++) {
        palette[i].r = buf[(fNight ? 256 * 3 : 0) + i * 3] << 2;
        palette[i].g = buf[(fNight ? 256 * 3 : 0) + i * 3 + 1] << 2;
        palette[i].b = buf[(fNight ? 256 * 3 : 0) + i * 3 + 2] << 2;
    }

    return palette;
}

/*++
目的：
将屏幕调色板设置为指定的调色板。
参数：
[IN]iPaleteNum-调色板的编号。
[IN]f夜间-无论是否使用夜间调色板。
返回值：
没有。
--*/
void PAL_SetPalette(int iPaletteNum, bool fNight) {
    SDL_Color *p = PAL_GetPalette(iPaletteNum, fNight);
    if (p != NULL) {
        VIDEO_SetPalette(p);
    }
}

/*++
目的：
将调色板从指定颜色渐变到指定颜色。
参数：
[IN]iDelay-每一步的延迟时间。
[IN]b颜色-要淡入/淡出的颜色。
[IN]fFrom-如果为TRUE，则从bColor淡出，否则淡出到bColor。
返回值：
没有。
--*/
void PAL_ColorFade(int iDelay, uint8_t bColor, bool fFrom) {
    SDL_Color *palette;
    SDL_Color newpalette[256];
    int i, j;

    palette = PAL_GetPalette(gpGlobals->wNumPalette, gpGlobals->fNightPalette);

    iDelay *= 10;
    if (iDelay == 0) {
        iDelay = 10;
    }

    if (fFrom) {
        for (i = 0; i < 256; i++) {
            newpalette[i] = palette[bColor];
        }

        for (i = 0; i < 64; i++) {
            for (j = 0; j < 256; j++) {
                if (newpalette[j].r > palette[j].r) {
                    newpalette[j].r -= 4;
                } else if (newpalette[j].r < palette[j].r) {
                    newpalette[j].r += 4;
                }

                if (newpalette[j].g > palette[j].g) {
                    newpalette[j].g -= 4;
                } else if (newpalette[j].g < palette[j].g) {
                    newpalette[j].g += 4;
                }

                if (newpalette[j].b > palette[j].b) {
                    newpalette[j].b -= 4;
                } else if (newpalette[j].b < palette[j].b) {
                    newpalette[j].b += 4;
                }
            }

            VIDEO_SetPalette(newpalette);
            UTIL_Delay(iDelay);
        }

        VIDEO_SetPalette(palette);
    } else {
        memcpy(newpalette, palette, sizeof(newpalette));

        for (i = 0; i < 64; i++) {
            for (j = 0; j < 256; j++) {
                if (newpalette[j].r > palette[bColor].r) {
                    newpalette[j].r -= 4;
                } else if (newpalette[j].r < palette[bColor].r) {
                    newpalette[j].r += 4;
                }

                if (newpalette[j].g > palette[bColor].g) {
                    newpalette[j].g -= 4;
                } else if (newpalette[j].g < palette[bColor].g) {
                    newpalette[j].g += 4;
                }

                if (newpalette[j].b > palette[bColor].b) {
                    newpalette[j].b -= 4;
                } else if (newpalette[j].b < palette[bColor].b) {
                    newpalette[j].b += 4;
                }
            }

            VIDEO_SetPalette(newpalette);
            UTIL_Delay(iDelay);
        }

        for (i = 0; i < 256; i++) {
            newpalette[i] = palette[bColor];
        }

        VIDEO_SetPalette(newpalette);
    }
}

/*++
目的：

将屏幕淡入指定的调色板。

参数：

[IN]iPaleteNum-调色板的编号。

[IN]f夜间-无论是否使用夜间调色板。

[IN]iDelay-每一步的延迟时间。

返回值：

没有。

--*/
void PAL_FadeIn(int iPaletteNum, bool fNight, int iDelay) {
    int i, j;
    unsigned int time;
    SDL_Color *palette;
    SDL_Color newpalette[256];

    //
    // Get the new palette...
    //
    palette = PAL_GetPalette(iPaletteNum, fNight);

    //
    // Start fading in...
    //
    time = SDL_GetTicks() + iDelay * 10 * 60;
    while (true) {
        //
        // Set the current palette...
        //
        j = (int)(time - SDL_GetTicks()) / iDelay / 10;
        if (j < 0) {
            break;
        }

        j = 60 - j;

        for (i = 0; i < 256; i++) {
            newpalette[i].r = (palette[i].r * j) >> 6;
            newpalette[i].g = (palette[i].g * j) >> 6;
            newpalette[i].b = (palette[i].b * j) >> 6;
        }

        VIDEO_SetPalette(newpalette);

        UTIL_Delay(10);
    }

    VIDEO_SetPalette(palette);
}

/*++
目的：

从指定调色板将屏幕淡出为黑色。

参数：

[IN]iPaleteNum-调色板的编号。

[IN]f夜间-无论是否使用夜间调色板。

[IN]iDelay-每一步的延迟时间。

返回值：

没有。

--*/
void PAL_FadeOut(int iDelay) {
    int i, j;
    unsigned int time;
    SDL_Color palette[256];
    SDL_Color newpalette[256];

    //
    // Get the original palette...
    //
    for (i = 0; i < 256; i++) {
        palette[i] = VIDEO_GetPalette()[i];
    }

    //
    // Start fading out...
    //
    time = SDL_GetTicks() + iDelay * 10 * 60;

    while (true) {
        //
        // Set the current palette...
        //
        j = (int)(time - SDL_GetTicks()) / iDelay / 10;
        if (j < 0) {
            break;
        }

        for (i = 0; i < 256; i++) {
            newpalette[i].r = (palette[i].r * j) >> 6;
            newpalette[i].g = (palette[i].g * j) >> 6;
            newpalette[i].b = (palette[i].b * j) >> 6;
        }

        VIDEO_SetPalette(newpalette);

        UTIL_Delay(10);
    }

    memset(newpalette, 0, sizeof(newpalette));
    VIDEO_SetPalette(newpalette);
}

/*++
目的：

将整个屏幕淡化为红色。

参数：

没有。

返回值：

没有。

--*/
void PAL_FadeToRed(void) {
    SDL_Color *palette;
    SDL_Color newpalette[256];
    int i, j;
    uint8_t color;

    palette = PAL_GetPalette(gpGlobals->wNumPalette, gpGlobals->fNightPalette);
    memcpy(newpalette, palette, sizeof(newpalette));

    for (i = 0; i < gpScreen->pitch * gpScreen->h; i++) {
        if (((uint8_t *)(gpScreen->pixels))[i] == 0x4F) {
            ((uint8_t *)(gpScreen->pixels))[i] = 0x4E; // HACKHACK
        }
    }

    VIDEO_UpdateScreen(NULL);

    for (i = 0; i < 32; i++) {
        for (j = 0; j < 256; j++) {
            if (j == 0x4F) {
                continue; // so that texts will not be affected
            }

            color = ((int)palette[j].r + (int)palette[j].g + (int)palette[j].b) / 4 + 64;

            if (newpalette[j].r > color) {
                newpalette[j].r -= (newpalette[j].r - color > 8 ? 8 : newpalette[j].r - color);
            } else if (newpalette[j].r < color) {
                newpalette[j].r += (color - newpalette[j].r > 8 ? 8 : color - newpalette[j].r);
            }

            if (newpalette[j].g > 0) {
                newpalette[j].g -= (newpalette[j].g > 8 ? 8 : newpalette[j].g);
            }

            if (newpalette[j].b > 0) {
                newpalette[j].b -= (newpalette[j].b > 8 ? 8 : newpalette[j].b);
            }
        }

        VIDEO_SetPalette(newpalette);
        UTIL_Delay(75);
    }
}

/*++
目的：

从当前调色板渐变到指定调色板。

参数：

[IN]iPaleteNum-调色板的编号。

[IN]f夜间-无论是否使用夜间调色板。

[IN]fUpdateScene-如果正在更新场景，则为TRUE。

返回值：

没有。

--*/
void PAL_PaletteFade(int iPaletteNum, bool fNight, bool fUpdateScene) {
    int i, j;
    unsigned int time;
    SDL_Color *newpalette = PAL_GetPalette(iPaletteNum, fNight);
    SDL_Color palette[256];
    SDL_Color t[256];

    if (newpalette == NULL) {
        return;
    }

    for (i = 0; i < 256; i++) {
        palette[i] = VIDEO_GetPalette()[i];
    }

    //
    // Start fading...
    //
    for (i = 0; i < 32; i++) {
        time = SDL_GetTicks() + (fUpdateScene ? FRAME_TIME : FRAME_TIME / 4);

        for (j = 0; j < 256; j++) {
            t[j].r = (uint8_t)(((int)(palette[j].r) * (31 - i) + (int)(newpalette[j].r) * i) / 31);
            t[j].g = (uint8_t)(((int)(palette[j].g) * (31 - i) + (int)(newpalette[j].g) * i) / 31);
            t[j].b = (uint8_t)(((int)(palette[j].b) * (31 - i) + (int)(newpalette[j].b) * i) / 31);
        }
        VIDEO_SetPalette(t);

        if (fUpdateScene) {
            PAL_ClearKeyState();
            g_InputState.dir = kDirUnknown;
            g_InputState.prevdir = kDirUnknown;
            PAL_GameUpdate(false);
            PAL_MakeScene();
            VIDEO_UpdateScreen(NULL);
        }

        while (SDL_GetTicks() < time) {

            SDL_Delay(5);
        }
    }
}

/*++
目的：

淡入或淡出屏幕。在此过程中更新场景。

参数：

[IN]iPaleteNum-调色板的编号。

[IN]f夜间-无论是否使用夜间调色板。

[IN]iStep-积极的逐渐消失，消极的逐渐消失。

返回值：

没有。

--*/
void PAL_SceneFade(int iPaletteNum, bool fNight, int iStep) {
    SDL_Color *palette, newpalette[256];
    int i, j;
    uint32_t time;

    palette = PAL_GetPalette(iPaletteNum, fNight);

    if (palette == NULL) {
        return;
    }

    if (iStep == 0) {
        iStep = 1;
    }

    gpGlobals->fNeedToFadeIn = false;

    if (iStep > 0) {
        for (i = 0; i < 64; i += iStep) {
            time = SDL_GetTicks() + 100;

            //
            // Generate the scene
            //
            PAL_ClearKeyState();
            g_InputState.dir = kDirUnknown;
            g_InputState.prevdir = kDirUnknown;
            PAL_GameUpdate(false);
            PAL_MakeScene();
            VIDEO_UpdateScreen(NULL);

            //
            // Calculate the current palette...
            //
            for (j = 0; j < 256; j++) {
                newpalette[j].r = (palette[j].r * i) >> 6;
                newpalette[j].g = (palette[j].g * i) >> 6;
                newpalette[j].b = (palette[j].b * i) >> 6;
            }
            VIDEO_SetPalette(newpalette);


            while (SDL_GetTicks() < time) {

                SDL_Delay(5);
            }
        }
    } else {
        for (i = 63; i >= 0; i += iStep) {
            time = SDL_GetTicks() + 100;

            //
            // Generate the scene
            //
            PAL_ClearKeyState();
            g_InputState.dir = kDirUnknown;
            g_InputState.prevdir = kDirUnknown;
            PAL_GameUpdate(false);
            PAL_MakeScene();
            VIDEO_UpdateScreen(NULL);

            //
            // Calculate the current palette...
            //
            for (j = 0; j < 256; j++) {
                newpalette[j].r = (palette[j].r * i) >> 6;
                newpalette[j].g = (palette[j].g * i) >> 6;
                newpalette[j].b = (palette[j].b * i) >> 6;
            }
            VIDEO_SetPalette(newpalette);


            while (SDL_GetTicks() < time) {
                SDL_Delay(5);
            }
        }
    }
}