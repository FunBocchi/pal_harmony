//
// Created on 2025/10/25.
//
// Node APIs are not fully supported. To solve the compilation error of the int  erface cannot be found,
// please include "napi/native_api.h".
#include "rngplay.h"
/*++
目的：
从RNG动画中读取一帧。
参数：
[OUT]lpBuffer-指向目标缓冲区的指针。
[IN]uiBufferSize-目标缓冲区的大小。
[IN]uiRngNum-MKF存档中RNG动画的编号。
[IN]uiFrameNum-RNG动画中的帧号。
[IN]fpRngMKF-指向已打开的MKF文件的指针。
返回值：
指示块大小的整数值。
-1如果参数有误。
-2如果缓冲区大小不够。
--*/

static int PAL_RNGReadFrame(unsigned char *lpBuffer, unsigned int uiBufferSize, unsigned int uiRngNum,
                            unsigned int uiFrameNum, RawFile *fpRngMKF) {
    unsigned int uiOffset = 0;
    unsigned int uiSubOffset = 0;
    unsigned int uiNextOffset = 0;
    unsigned int uiChunkCount = 0;
    int iChunkLen = 0;

    if (lpBuffer == NULL || fpRngMKF == NULL || uiBufferSize == 0) {
        return -1;
    }

    //
    // Get the total number of chunks.
    //
    uiChunkCount = PAL_MKFGetChunkCount(fpRngMKF);
    if (uiRngNum >= uiChunkCount) {
        return -1;
    }

    //
    // Get the offset of the chunk.
    //
    fseek(fpRngMKF, 4 * uiRngNum, SEEK_SET);
    fread(&uiOffset, sizeof(unsigned int), 1, fpRngMKF);
    fread(&uiNextOffset, sizeof(unsigned int), 1, fpRngMKF);
    uiOffset = SWAP32(uiOffset);
    uiNextOffset = SWAP32(uiNextOffset);

    //
    // Get the length of the chunk.
    //
    iChunkLen = uiNextOffset - uiOffset;
    if (iChunkLen != 0) {
        fseek(fpRngMKF, uiOffset, SEEK_SET);
    } else {
        return -1;
    }

    //
    // Get the number of sub chunks.
    //
    fread(&uiChunkCount, sizeof(unsigned int), 1, fpRngMKF);
    uiChunkCount = (SWAP32(uiChunkCount) - 4) / 4;
    if (uiFrameNum >= uiChunkCount) {
        return -1;
    }

    //
    // Get the offset of the sub chunk.
    //
    fseek(fpRngMKF, uiOffset + 4 * uiFrameNum, SEEK_SET);
    fread(&uiSubOffset, sizeof(unsigned int), 1, fpRngMKF);
    fread(&uiNextOffset, sizeof(unsigned int), 1, fpRngMKF);
    uiSubOffset = SWAP32(uiSubOffset);
    uiNextOffset = SWAP32(uiNextOffset);

    //
    // Get the length of the sub chunk.
    //
    iChunkLen = uiNextOffset - uiSubOffset;
    if ((unsigned int)iChunkLen > uiBufferSize) {
        return -2;
    }

    if (iChunkLen != 0) {
        fseek(fpRngMKF, uiOffset + uiSubOffset, SEEK_SET);
        fread(lpBuffer, iChunkLen, 1, fpRngMKF);
    } else {
        return -1;
    }

    return iChunkLen;
}
/*++
目的：
将RNG动画中的一帧渲染到SDL曲面。
曲面应包含RNG的最后一帧，如果是第一帧，则为空白
框架。
注意：假设曲面已经锁定，并且曲面是320x200 8位曲面。
参数：
[IN]iNumRNG-MKF存档中的动画编号。
[IN]iNumFrame-动画中的帧数。
[OUT]lpDstSurface-指向目标SDL曲面的指针。
[IN]fpRngMKF-指向fopen'ed rng.mkf文件的指针。
返回值：
0=成功，-1=错误。
--*/
static int PAL_RNGBlitToSurface(int iNumRNG, int iNumFrame, SDL_Surface *lpDstSurface, RawFile *fpRngMKF) {
    int ptr = 0;
    int dst_ptr = 0;
    uint8_t data = 0;
    uint16_t wdata = 0;
    int x, y, i, n;
    unsigned char *rng = NULL;
    unsigned char *buf = NULL;

    //
    // Check for invalid parameters.
    //
    if (lpDstSurface == NULL || iNumRNG < 0 || iNumFrame < 0) {
        return -1;
    }

    buf = (unsigned char *)calloc(1, 65000);
    if (buf == NULL) {
        return -1;
    }

    //
    // Read the frame.
    //
    if (PAL_RNGReadFrame(buf, 65000, iNumRNG, iNumFrame, fpRngMKF) < 0) {
        free(buf);
        return -1;
    }

    //
    // Decompress the frame.
    //
    rng = (unsigned char *)calloc(1, 65000);
    if (rng == NULL) {
        free(buf);
        return -1;
    }
    Decompress(buf, rng, 65000);
    free(buf);

    //
    // Draw the frame to the surface.
    // FIXME: Dirty and ineffective code, needs to be cleaned up
    //
    while (true) {
        data = rng[ptr++];
        switch (data) {
        case 0x00:
        case 0x13:
            //
            // End
            //
            goto end;

        case 0x02:
            dst_ptr += 2;
            break;

        case 0x03:
            data = rng[ptr++];
            dst_ptr += (data + 1) * 2;
            break;

        case 0x04: {
            wdata = rng[ptr] | (rng[ptr + 1] << 8);
            ptr += 2;
            dst_ptr += ((unsigned int)wdata + 1) * 2;
            break;
        }

        case 0x0a:
            x = dst_ptr % 320;
            y = dst_ptr / 320;
            ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
            if (++x >= 320) {
                x = 0;
                ++y;
            }
            ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
            dst_ptr += 2;

        case 0x09:
            x = dst_ptr % 320;
            y = dst_ptr / 320;
            ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
            if (++x >= 320) {
                x = 0;
                ++y;
            }
            ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
            dst_ptr += 2;

        case 0x08:
            x = dst_ptr % 320;
            y = dst_ptr / 320;
            ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
            if (++x >= 320) {
                x = 0;
                ++y;
            }
            ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
            dst_ptr += 2;

        case 0x07:
            x = dst_ptr % 320;
            y = dst_ptr / 320;
            ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
            if (++x >= 320) {
                x = 0;
                ++y;
            }
            ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
            dst_ptr += 2;

        case 0x06:
            x = dst_ptr % 320;
            y = dst_ptr / 320;
            ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
            if (++x >= 320) {
                x = 0;
                ++y;
            }
            ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
            dst_ptr += 2;
            break;

        case 0x0b:
            data = *(rng + ptr++);
            for (i = 0; i <= data; i++) {
                x = dst_ptr % 320;
                y = dst_ptr / 320;
                ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
                if (++x >= 320) {
                    x = 0;
                    ++y;
                }
                ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
                dst_ptr += 2;
            }
            break;

        case 0x0c:
            wdata = rng[ptr] | (rng[ptr + 1] << 8);
            ptr += 2;
            for (i = 0; i <= wdata; i++) {
                x = dst_ptr % 320;
                y = dst_ptr / 320;
                ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
                if (++x >= 320) {
                    x = 0;
                    ++y;
                }
                ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr++];
                dst_ptr += 2;
            }
            break;

        case 0x0d:
        case 0x0e:
        case 0x0f:
        case 0x10:
            for (i = 0; i < data - (0x0d - 2); i++) {
                x = dst_ptr % 320;
                y = dst_ptr / 320;
                ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr];
                if (++x >= 320) {
                    x = 0;
                    ++y;
                }
                ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr + 1];
                dst_ptr += 2;
            }
            ptr += 2;
            break;

        case 0x11:
            data = *(rng + ptr++);
            for (i = 0; i <= data; i++) {
                x = dst_ptr % 320;
                y = dst_ptr / 320;
                ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr];
                if (++x >= 320) {
                    x = 0;
                    ++y;
                }
                ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr + 1];
                dst_ptr += 2;
            }
            ptr += 2;
            break;

        case 0x12:
            n = (rng[ptr] | (rng[ptr + 1] << 8)) + 1;
            ptr += 2;
            for (i = 0; i < n; i++) {
                x = dst_ptr % 320;
                y = dst_ptr / 320;
                ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr];
                if (++x >= 320) {
                    x = 0;
                    ++y;
                }
                ((unsigned char *)(lpDstSurface->pixels))[y * lpDstSurface->pitch + x] = rng[ptr + 1];
                dst_ptr += 2;
            }
            ptr += 2;
            break;
        }
    }

end:
    free(rng);
    return 0;
}
/*++
目的：
播放RNG电影。
参数：
[IN]iNumRNG-RNG电影的编号。
[IN]iStartFrame-起始帧编号。
[IN]iEndFrame-结束帧编号。
[IN]iSpeed-播放速度。
返回值：
没有。
--*/
void PAL_RNGPlay(int iNumRNG, int iStartFrame, int iEndFrame, int iSpeed) {
    unsigned int iTime;
    int iDelay = 800 / (iSpeed == 0 ? 16 : iSpeed);
    RawFile *fp;

    fp = UTIL_OpenRequiredFile("RNG.MKF");

    for (; iStartFrame <= iEndFrame; iStartFrame++) {
        iTime = SDL_GetTicks() + iDelay;

        if (PAL_RNGBlitToSurface(iNumRNG, iStartFrame, gpScreen, fp) == -1) {
            //
            // Failed to get the frame, don't go further
            //
            fclose(fp);
            return;
        }

        //
        // Update the screen
        //
        VIDEO_UpdateScreen(NULL);

        //
        // Fade in the screen if needed
        //
        if (gpGlobals->fNeedToFadeIn) {
            PAL_FadeIn(gpGlobals->wNumPalette, gpGlobals->fNightPalette, 1);
            gpGlobals->fNeedToFadeIn = false;
        }

        //
        // Delay for a while
        //

        while (SDL_GetTicks() <= iTime) {

            SDL_Delay(1);
        }
    }

    fclose(fp);
}
