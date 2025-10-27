//
// Created on 2025/10/14.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".


/*++
目的：
在曲面上绘制一个BIG-5汉字。
参数：
[IN]wChar-要绘制的字符（在BIG-5中）。
[OUT]lpSurface-目标曲面。
[IN]pos-曲面的目标位置。
[IN]bColor-字符的颜色。
返回值：
没有。
--*/
#include "My_SDL.h"
#include "ascii.h"
#include "palcommon.h"
#include <cstdint>

typedef struct tagFont {
    uint16_t *lpBufChar;
    unsigned char *lpBufGlyph;
    int nChar;
} FONT, *LPFONT;

static LPFONT gpFont = NULL;
void PAL_DrawCharOnSurface(uint16_t wChar, SDL_Surface *lpSurface, uint32_t pos, char bColor) {
    int i, j, dx;
    int x = PAL_X(pos), y = PAL_Y(pos);
    unsigned char *pChar;

    //
    // Check for NULL pointer.
    //
    if (lpSurface == NULL || gpFont == NULL) {
        return;
    }

    //
    // Locate for this character in the font lib.
    //
    for (i = 0; i < gpFont->nChar; i++) {
        if (gpFont->lpBufChar[i] == wChar) {
            break;
        }
    }

    if (i >= gpFont->nChar) {
        //
        // This character does not exist in the font lib.
        //
        return;
    }

    pChar = gpFont->lpBufGlyph + i * 30;

    //
    // Draw the character to the surface.
    //
    y *= lpSurface->pitch;
    for (i = 0; i < 30; i++) {
        dx = x + ((i & 1) << 3);
        for (j = 0; j < 8; j++) {
            if (pChar[i] & (1 << (7 - j))) {
                ((unsigned char *)(lpSurface->pixels))[y + dx] = bColor;
            }
            dx++;
        }
        y += (i & 1) * lpSurface->pitch;
    }
}
/*++
目的：
在曲面上绘制ASCII字符。
参数：
[IN]bChar-要绘制的字符。
[OUT]lpSurface-目标曲面。
[IN]pos-曲面的目标位置。
[IN]bColor-字符的颜色。
返回值：
没有。
--*/
void PAL_DrawASCIICharOnSurface(char bChar, SDL_Surface *lpSurface, uint32_t pos, char bColor) {
    int i, j, dx;
    int x = PAL_X(pos), y = PAL_Y(pos);
    unsigned char *pChar = &iso_font[(int)(bChar & ~128) * 15];

    //
    // Check for NULL pointer.
    //
    if (lpSurface == NULL) {
        return;
    }

    //
    // Draw the character to the surface.
    //
    y *= lpSurface->pitch;
    for (i = 0; i < 15; i++) {
        dx = x;
        for (j = 0; j < 8; j++) {
            if (pChar[i] & (1 << j)) {
                ((unsigned char *)(lpSurface->pixels))[y + dx] = bColor;
            }
            dx++;
        }
        y += lpSurface->pitch;
    }
}

/*++
目的：
加载字体文件。
参数：
没有。
返回值：
如果成功，则为0；如果无法分配内存，则为-1；如果无法加载文件，则为-2。
--*/
int PAL_InitFont(void) {
    RawFile *fp;

    if (gpFont != NULL) {
        //
        // Already initialized
        //
        return 0;
    }

    gpFont = (LPFONT)calloc(1, sizeof(FONT));
    if (gpFont == NULL) {
        return -1;
    }

    //
    // Load the wor16.asc file.
    //
    fp = UTIL_OpenRequiredFile("WOR16.ASC");

    //
    // Get the size of wor16.asc file.
    //
    fseek(fp, 0, SEEK_END);
    gpFont->nChar = OH_ResourceManager_GetRawFileSize(fp);
//    gpFont->nChar = ftell(fp);
    gpFont->nChar /= 2;

    //
    // Read all the character codes.
    //
    gpFont->lpBufChar = (uint16_t *)calloc(gpFont->nChar, sizeof(uint16_t));
    if (gpFont->lpBufChar == NULL) {
        free(gpFont);
        gpFont = NULL;
        return -1;
    }

    fseek(fp, 0, SEEK_SET);
    fread(gpFont->lpBufChar, sizeof(uint16_t), gpFont->nChar, fp);

    //
    // Close wor16.asc file.
    //
    fclose(fp);

    //
    // Read all bitmaps from wor16.fon file.
    //
    fp = UTIL_OpenRequiredFile("WOR16.FON");

    gpFont->lpBufGlyph = (uint8_t *)calloc(gpFont->nChar, 30);
    if (gpFont->lpBufGlyph == NULL) {
        free(gpFont->lpBufChar);
        free(gpFont);
        gpFont = NULL;
        return -1;
    }

    //
    // The font glyph data begins at offset 0x682 in wor16.fon.
    //
    fseek(fp, 0x682, SEEK_SET);
    fread(gpFont->lpBufGlyph, 30, gpFont->nChar, fp);
    fclose(fp);

    return 0;
}

/*++
目的：
释放用于字体的内存。
参数：
没有。
返回值：
没有。
--*/
void PAL_FreeFont(void) {
    if (gpFont != NULL) {
        free(gpFont->lpBufChar);
        free(gpFont->lpBufGlyph);
        free(gpFont);
    }

    gpFont = NULL;
}
