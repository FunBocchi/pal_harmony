//
// Created on 2025/10/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

/*++
目的：
在FBP中显示未压缩的位图。MKF到SDL曲面。
注意：假设曲面已经锁定，并且曲面是8位320x200曲面。
参数：
[IN]lpBitmapFBP-指向要解码的RLE压缩位图的指针。
[OUT]lpDstSurface-指向目标SDL曲面的指针。
返回值：
0=成功，-1=错误。
--*/
// #include "My_SDL.h"
#include "palcommon.h"
#include "jy1.h"

#include <cstddef>
#include <cstdint>
#include <rawfile/raw_file.h>
int PAL_FBPBlitToSurface(unsigned char *lpBitmapFBP, SDL_Surface *lpDstSurface) {
    int x, y;
    unsigned char *p;

    if (lpBitmapFBP == NULL || lpDstSurface == NULL || lpDstSurface->w != 320 || lpDstSurface->h != 200) {
        return -1;
    }
    for (y = 0; y < 200; y++) {
        p = (unsigned char *)(lpDstSurface->pixels) + y * lpDstSurface->pitch;
        for (x = 0; x < 320; x++) {
            *(p++) = *(lpBitmapFBP++);
        }
    }
    return 0;
}

/*++
目的：
将MKF存档中的块读取到lpBuffer中。
参数：
[OUT]lpBuffer-指向目标缓冲区的指针。
[IN]uiBufferSize-目标缓冲区的大小。
[IN]uiChunkNum-MKF存档中要读取的块的编号。
[IN]fp-指向fopened MKF文件的指针。
返回值：
指示块大小的整数值。
-1如果参数有误。
-2如果缓冲区大小不够。
--*/
int PAL_MKFReadChunk(unsigned char *lpBuffer, unsigned int uiBufferSize, unsigned int uiChunkNum, RawFile *fp) {
    unsigned int uiOffset = 0;
    unsigned int uiNextOffset = 0;
    unsigned int uiChunkCount;
    unsigned int uiChunkLen;

    if (lpBuffer == NULL || fp == NULL || uiBufferSize == 0) {
        return -1;
    }

    //
    // Get the total number of chunks.
    //
    uiChunkCount = PAL_MKFGetChunkCount(fp);
    if (uiChunkNum >= uiChunkCount) {
        return -1;
    }

    //
    // Get the offset of the chunk.
    //
    fseek(fp, 4 * uiChunkNum, SEEK_SET);
    fread(&uiOffset, 4, 1, fp);
    fread(&uiNextOffset, 4, 1, fp);
    uiOffset = SWAP32(uiOffset);
    uiNextOffset = SWAP32(uiNextOffset);

    //
    // Get the length of the chunk.
    //
    uiChunkLen = uiNextOffset - uiOffset;

    if (uiChunkLen > uiBufferSize) {
        return -2;
    }

    if (uiChunkLen != 0) {
        fseek(fp, uiOffset, SEEK_SET);
        fread(lpBuffer, uiChunkLen, 1, fp);
    } else {
        return -1;
    }

    return (int)uiChunkLen;
}

/*++
目的：
获取MKF存档中的块数。
参数：
[IN]fp-指向fopened MKF文件的指针。
返回值：
整数值，表示指定MKF文件中的块数。
--*/
int PAL_MKFGetChunkCount(RawFile *fp) {
    int iNumChunk;
    if (fp == NULL) {
        return 0;
    }
    fseek(fp, 0, SEEK_SET);
    int tmp = sizeof(int);

    fread(&iNumChunk, sizeof(int), 1, fp);

    iNumChunk = (SWAP32(iNumChunk) - 4) / 4;
    return iNumChunk;
}

/*++
目的：
将MKF存档中的压缩块解压缩到lpBuffer中。
参数：
[OUT]lpBuffer-指向目标缓冲区的指针。
[IN]uiBufferSize-目标缓冲区的大小。
[IN]uiChunkNum-MKF存档中要读取的块的编号。
[IN]fp-指向fopened MKF文件的指针。
返回值：
指示块大小的整数值。
-1如果参数有误，或者缓冲区大小不够。
-3如果无法分配内存进行解压缩。

--*/
int PAL_MKFDecompressChunk(unsigned char *lpBuffer, uint32_t uiBufferSize, uint32_t uiChunkNum, RawFile *fp) {
    unsigned char *buf;
    int len;

    len = PAL_MKFGetChunkSize(uiChunkNum, fp);

    if (len <= 0) {
        return len;
    }

    buf = (unsigned char *)malloc(len);
    if (buf == NULL) {
        return -3;
    }
    PAL_MKFReadChunk(buf, len, uiChunkNum, fp);

    len = Decompress(buf, lpBuffer, uiBufferSize);
    for (int i = 0; i < 320 * 200; i++) {
        if (lpBuffer[i] > 0) {
            uint8_t t = lpBuffer[i];
            break;
        }
    }
    free(buf);
    return len;
}

/*++
目的：
获取MKF存档中块的大小。
参数：
[IN]uiChunkNum-MKF存档中块的编号。
[IN]fp-指向fopened MKF文件的指针。
返回值：
指示块大小的整数值。
-如果块不存在，则为1。
--*/
int PAL_MKFGetChunkSize(uint32_t uiChunkNum, RawFile *fp) {
    uint32_t uiOffset = 0;
    uint32_t uiNextOffset = 0;
    uint32_t uiChunkCount = 0;

    //
    // Get the total number of chunks.
    //
    uiChunkCount = PAL_MKFGetChunkCount(fp);
    if (uiChunkNum >= uiChunkCount) {
        return -1;
    }

    //
    // Get the offset of the specified chunk and the next chunk.
    //
    fseek(fp, 4 * uiChunkNum, SEEK_SET);
    fread(&uiOffset, sizeof(uint32_t), 1, fp);
    fread(&uiNextOffset, sizeof(uint32_t), 1, fp);
    uiOffset = SWAP32(uiOffset);
    uiNextOffset = SWAP32(uiNextOffset);

    //
    // Return the length of the chunk.
    //
    return uiNextOffset - uiOffset;
}

/*++
目的：
从角色中获取指向指定帧的指针。
参数：
[IN]lpSprite-指向精灵的指针。
[IN]iFrameNum-帧的编号。
返回值：
指向指定帧的指针。如果帧不存在，则返回NULL。
--*/
const unsigned char *PAL_SpriteGetFrame(const unsigned char *lpSprite, int iFrameNum) {
    int imagecount, offset;

    if (lpSprite == NULL) {
        return NULL;
    }

    //
    // Hack for broken sprites like the Bloody-Mouth Bug
    //
    //   imagecount = (lpSprite[0] | (lpSprite[1] << 8)) - 1;
    imagecount = (lpSprite[0] | (lpSprite[1] << 8)); // 前两个字节为一组图像的帧数；

    if (iFrameNum < 0 || iFrameNum >= imagecount) {
        //
        // The frame does not exist
        //
        return NULL;
    }

    //
    // Get the offset of the frame
    //
    iFrameNum <<= 1;
    offset = (uint16_t)((lpSprite[iFrameNum] | (lpSprite[iFrameNum + 1] << 8)) << 1);
    return &lpSprite[offset];
}

/*++
目的：
获取RLE压缩位图的宽度。
参数：
[IN]lpBitmapRLE-指向RLE压缩位图的指针。
返回值：
指示位图高度的整数值。
--*/
uint32_t PAL_RLEGetWidth(const unsigned char *lpBitmapRLE) {
    if (lpBitmapRLE == NULL) {
        return 0;
    }

    //
    // Skip the 0x00000002 in the file header.
    //
    if (lpBitmapRLE[0] == 0x02 && lpBitmapRLE[1] == 0x00 && lpBitmapRLE[2] == 0x00 && lpBitmapRLE[3] == 0x00) {
        lpBitmapRLE += 4;
    }

    //
    // Return the width of the bitmap.
    //
    return lpBitmapRLE[0] | (lpBitmapRLE[1] << 8);
}
/*++
目的：
获取RLE压缩位图的高度。
参数：
[IN]lpBitmapRLE-RLE压缩位图的指针。
返回值：
指示位图高度的整数值。
--*/
uint32_t PAL_RLEGetHeight(const unsigned char *lpBitmapRLE) {
    if (lpBitmapRLE == NULL) {
        return 0;
    }

    //
    // Skip the 0x00000002 in the file header.
    //
    if (lpBitmapRLE[0] == 0x02 && lpBitmapRLE[1] == 0x00 && lpBitmapRLE[2] == 0x00 && lpBitmapRLE[3] == 0x00) {
        lpBitmapRLE += 4;
    }

    //
    // Return the height of the bitmap.
    //
    return lpBitmapRLE[2] | (lpBitmapRLE[3] << 8);
}
/*++
目的：
获取角色的总帧数。
参数：
[IN]lpSprite-指向精灵的指针。
返回值：
角色的帧数。
--*/
uint16_t PAL_SpriteGetNumFrames(const unsigned char *lpSprite) {
    if (lpSprite == NULL) {
        return 0;
    }

    return (lpSprite[0] | (lpSprite[1] << 8)) - 1;
}

/*++
目的：
将RLE压缩位图复制到SDL曲面。
注意：假设曲面已经锁定，并且曲面是8位曲面。
参数：
[IN]lpBitmapRLE-指向要解码的RLE压缩位图的指针。
[OUT]lpDstSurface-指向目标SDL曲面的指针。
[IN]pos-目的地区域的位置。
返回值：
0=成功，-1=错误。
--*/
int PAL_RLEBlitToSurface(const unsigned char *lpBitmapRLE, SDL_Surface *lpDstSurface, uint32_t pos) {
    unsigned int i, j;
    int x, y;
    unsigned int uiLen = 0;
    unsigned int uiWidth = 0;
    unsigned int uiHeight = 0;
    unsigned char T;
    int dx = PAL_X(pos);
    int dy = PAL_Y(pos);
    //
    // Check for NULL pointer.
    //
    if (lpBitmapRLE == NULL || lpDstSurface == NULL) {
        return -1;
    }

    //
    // Skip the 0x00000002 in the file header.
    //
    if (lpBitmapRLE[0] == 0x02 && lpBitmapRLE[1] == 0x00 && lpBitmapRLE[2] == 0x00 && lpBitmapRLE[3] == 0x00) {
        lpBitmapRLE += 4;
    }

    //
    // Get the width and height of the bitmap.
    // //
// 获取位图的宽度和高度。
//
    //
    uiWidth = lpBitmapRLE[0] | (lpBitmapRLE[1] << 8);
    uiHeight = lpBitmapRLE[2] | (lpBitmapRLE[3] << 8);
    //
    // Calculate the total length of the bitmap.
    // The bitmap is 8-bpp, each pixel will use 1 byte.
    //
    //
// 计算位图的总长度。
// 位图为8-bpp，每个像素将使用1个字节。
//
    uiLen = uiWidth * uiHeight;

    //
    // Start decoding and blitting the bitmap.
    //
    lpBitmapRLE += 4;
    for (i = 0; i < uiLen;) {
        T = *lpBitmapRLE++;
        if ((T & 0x80) && T <= 0x80 + uiWidth) {
            i += T - 0x80;
        } else {
            for (j = 0; j < T; j++) {
                //
                // Calculate the destination coordination.
                //
                y = (i + j) / uiWidth + dy;
                x = (i + j) % uiWidth + dx;

                //
                // Skip the points which are out of the surface.
                //
                if (x < 0) {
                    j += -x - 1;
                    continue;
                } else if (x >= lpDstSurface->w) {
                    j += x - lpDstSurface->w;
                    continue;
                }

                if (y < 0) {
                    j += -y * uiWidth - 1;
                    continue;
                } else if (y >= lpDstSurface->h) {
                    goto end; // No more pixels needed, break out
                }

                //
                // Put the pixel onto the surface
                // 将像素放在曲面上（
                //
                ((unsigned char *)lpDstSurface->pixels)[y * lpDstSurface->pitch + x] = lpBitmapRLE[j];
            }
            lpBitmapRLE += T;
            i += T;
        }
    }
end:
    //
    // Success
    //
    return 0;
}

/*++
目的：
获取MKF存档中压缩块的解压缩大小。
参数：
[IN]uiChunkNum-MKF存档中块的编号。
[IN]fp-指向fopened MKF文件的指针。
返回值：
指示块大小的整数值。
-如果块不存在，则为1。
--*/
int PAL_MKFGetDecompressedSize(unsigned int uiChunkNum, RawFile *fp) {
    uint32_t buf[2];
    unsigned int uiOffset;
    unsigned int uiChunkCount;
    if (fp == NULL) {
        return -1;
    }
    //
    // Get the total number of chunks.
    //
    uiChunkCount = PAL_MKFGetChunkCount(fp);
    if (uiChunkNum >= uiChunkCount) {
        return -1;
    }
    //
    // Get the offset of the chunk.
    //
    fseek(fp, 4 * uiChunkNum, SEEK_SET);
    fread(&uiOffset, 4, 1, fp);
    uiOffset = SWAP32(uiOffset);
    //
    // Read the header.
    //
    fseek(fp, uiOffset, SEEK_SET);
#ifdef PAL_WIN95
    fread(buf, sizeof(DWORD), 1, fp);
    buf[0] = SWAP32(buf[0]);

    return (int)buf[0];
#else
    fread(buf, sizeof(uint32_t), 2, fp);
    buf[0] = SWAP32(buf[0]);
    buf[1] = SWAP32(buf[1]);

    return (buf[0] != 0x315f4a59) ? -1 : (int)buf[1];
#endif
}

/*++
目的：
将RLE压缩位图复制到SDL曲面。
注意：假设曲面已经锁定，并且曲面是8位曲面。
参数：
[IN]lpBitmapRLE-指向要解码的RLE压缩位图的指针。
[OUT]lpDstSurface-指向目标SDL曲面的指针。
[IN]pos-目的地区域的位置。
[IN]iColorShift-按此值移动颜色。
返回值：
0=成功，-1=错误。
--*/
int PAL_RLEBlitWithColorShift(const unsigned char *lpBitmapRLE, SDL_Surface *lpDstSurface, uint32_t pos,
                              int iColorShift) {
    unsigned int i, j;
    int x, y;
    unsigned int uiLen = 0;
    unsigned int uiWidth = 0;
    unsigned int uiHeight = 0;
    uint8_t T, b;
    int dx = PAL_X(pos);
    int dy = PAL_Y(pos);

    //
    // Check for NULL pointer.
    //
    if (lpBitmapRLE == NULL || lpDstSurface == NULL) {
        return -1;
    }

    //
    // Skip the 0x00000002 in the file header.
    //
    if (lpBitmapRLE[0] == 0x02 && lpBitmapRLE[1] == 0x00 && lpBitmapRLE[2] == 0x00 && lpBitmapRLE[3] == 0x00) {
        lpBitmapRLE += 4;
    }

    //
    // Get the width and height of the bitmap.
    //
    uiWidth = lpBitmapRLE[0] | (lpBitmapRLE[1] << 8);
    uiHeight = lpBitmapRLE[2] | (lpBitmapRLE[3] << 8);

    //
    // Calculate the total length of the bitmap.
    // The bitmap is 8-bpp, each pixel will use 1 byte.
    //
    uiLen = uiWidth * uiHeight;

    //
    // Start decoding and blitting the bitmap.
    //
    lpBitmapRLE += 4;
    for (i = 0; i < uiLen;) {
        T = *lpBitmapRLE++;
        if ((T & 0x80) && T <= 0x80 + uiWidth) {
            i += T - 0x80;
        } else {
            for (j = 0; j < T; j++) {
                //
                // Calculate the destination coordination.
                // FIXME: This could be optimized
                //
                y = (i + j) / uiWidth + dy;
                x = (i + j) % uiWidth + dx;

                //
                // Skip the points which are out of the surface.
                //
                if (x < 0) {
                    j += -x - 1;
                    continue;
                } else if (x >= lpDstSurface->w) {
                    j += x - lpDstSurface->w;
                    continue;
                }

                if (y < 0) {
                    j += -y * uiWidth - 1;
                    continue;
                } else if (y >= lpDstSurface->h) {
                    goto end; // No more pixels needed, break out
                }

                //
                // Put the pixel onto the surface (FIXME: inefficient).
                //
                b = (lpBitmapRLE[j] & 0x0F);
                if ((int)b + iColorShift > 0x0F) {
                    b = 0x0F;
                } else if ((int)b + iColorShift < 0) {
                    b = 0;
                } else {
                    b += iColorShift;
                }

                ((unsigned char *)lpDstSurface->pixels)[y * lpDstSurface->pitch + x] = (b | (lpBitmapRLE[j] & 0xF0));
            }
            lpBitmapRLE += T;
            i += T;
        }
    }

end:
    //
    // Success
    //
    return 0;
}

/*++
目的：
将RLE压缩位图以单色形式复制到SDL表面。
注意：假设曲面已经锁定，并且曲面是8位曲面。
参数：
[IN]lpBitmapRLE-指向要解码的RLE压缩位图的指针。
[OUT]lpDstSurface-指向目标SDL曲面的指针。
[IN]pos-目的地区域的位置。
[IN]b颜色-绘图时使用的颜色。
[IN]iColorShift-按此值移动颜色。
返回值：
0=成功，-1=错误。
--*/
int PAL_RLEBlitMonoColor(const unsigned char *lpBitmapRLE, SDL_Surface *lpDstSurface, uint32_t pos, uint8_t bColor,
                         int iColorShift) {
    unsigned int i, j;
    int x, y;
    unsigned int uiLen = 0;
    unsigned int uiWidth = 0;
    unsigned int uiHeight = 0;
    uint8_t T, b;
    int dx = PAL_X(pos);
    int dy = PAL_Y(pos);

    //
    // Check for NULL pointer.
    //
    if (lpBitmapRLE == NULL || lpDstSurface == NULL) {
        return -1;
    }

    //
    // Skip the 0x00000002 in the file header.
    //
    if (lpBitmapRLE[0] == 0x02 && lpBitmapRLE[1] == 0x00 && lpBitmapRLE[2] == 0x00 && lpBitmapRLE[3] == 0x00) {
        lpBitmapRLE += 4;
    }

    //
    // Get the width and height of the bitmap.
    //
    uiWidth = lpBitmapRLE[0] | (lpBitmapRLE[1] << 8);
    uiHeight = lpBitmapRLE[2] | (lpBitmapRLE[3] << 8);

    //
    // Calculate the total length of the bitmap.
    // The bitmap is 8-bpp, each pixel will use 1 byte.
    //
    uiLen = uiWidth * uiHeight;

    //
    // Start decoding and blitting the bitmap.
    //
    lpBitmapRLE += 4;
    bColor &= 0xF0;
    for (i = 0; i < uiLen;) {
        T = *lpBitmapRLE++;
        if ((T & 0x80) && T <= 0x80 + uiWidth) {
            i += T - 0x80;
        } else {
            for (j = 0; j < T; j++) {
                //
                // Calculate the destination coordination.
                // FIXME: This could be optimized
                //
                y = (i + j) / uiWidth + dy;
                x = (i + j) % uiWidth + dx;

                //
                // Skip the points which are out of the surface.
                //
                if (x < 0) {
                    j += -x - 1;
                    continue;
                } else if (x >= lpDstSurface->w) {
                    j += x - lpDstSurface->w;
                    continue;
                }

                if (y < 0) {
                    j += -y * uiWidth - 1;
                    continue;
                } else if (y >= lpDstSurface->h) {
                    goto end; // No more pixels needed, break out
                }

                //
                // Put the pixel onto the surface (FIXME: inefficient).
                //
                b = lpBitmapRLE[j] & 0x0F;
                if ((int)b + iColorShift > 0x0F) {
                    b = 0x0F;
                } else if ((int)b + iColorShift < 0) {
                    b = 0;
                } else {
                    b += iColorShift;
                }
                ((unsigned char *)lpDstSurface->pixels)[y * lpDstSurface->pitch + x] = (b | bColor);
            }
            lpBitmapRLE += T;
            i += T;
        }
    }

end:
    //
    // Success
    //
    return 0;
}

/*++
目的：
将RLE压缩位图复制到SDL曲面。
注意：假设曲面已经锁定，并且曲面是8位曲面。
参数：
[IN]lpBitmapRLE-指向要解码的RLE压缩位图的指针。
[OUT]lpDstSurface-指向目标SDL曲面的指针。
[IN]pos-目的地区域的位置。
返回值：
0=成功，-1=错误。
--*/
int PAL_NEW_RLEBlitToSurfaceRotately(const unsigned char *lpBitmapRLE, SDL_Surface *lpDstSurface, uint32_t pos) {
    unsigned int i, j;
    int x, y;
    unsigned int uiLen = 0;
    unsigned int uiWidth = 0;
    unsigned int uiHeight = 0;
    uint8_t T;
    int dx = PAL_X(pos);
    int dy = PAL_Y(pos);
    //
    // Check for NULL pointer.
    //
    if (lpBitmapRLE == NULL || lpDstSurface == NULL) {
        return -1;
    }

    //
    // Skip the 0x00000002 in the file header.
    //
    if (lpBitmapRLE[0] == 0x02 && lpBitmapRLE[1] == 0x00 && lpBitmapRLE[2] == 0x00 && lpBitmapRLE[3] == 0x00) {
        lpBitmapRLE += 4;
    }

    //
    // Get the width and height of the bitmap.
    //
    uiWidth = lpBitmapRLE[0] | (lpBitmapRLE[1] << 8);
    uiHeight = lpBitmapRLE[2] | (lpBitmapRLE[3] << 8);

    //
    // Calculate the total length of the bitmap.
    // The bitmap is 8-bpp, each pixel will use 1 byte.
    //
    uiLen = uiWidth * uiHeight;

    //
    // Start decoding and blitting the bitmap.
    //
    lpBitmapRLE += 4;
    for (i = 0; i < uiLen;) {
        T = *lpBitmapRLE++;
        if ((T & 0x80) && T <= 0x80 + uiWidth) {
            i += T - 0x80;
        } else {
            for (j = 0; j < T; j++) {
                //
                // Calculate the destination coordination.
                // FIXME: This could be optimized
                //
                y = (i + j) / uiWidth + dy;
                x = (i + j) % uiWidth + dx;

                //
                // Skip the points which are out of the surface.
                //
                if (x < 0) {
                    j += -x - 1;
                    continue;
                } else if (x >= lpDstSurface->w) {
                    j += x - lpDstSurface->w;
                    continue;
                }

                if (y < 0) {
                    j += -y * uiWidth - 1;
                    continue;
                } else if (y >= lpDstSurface->h) {
                    goto end; // No more pixels needed, break out
                }

                //
                // Put the pixel onto the surface (FIXME: inefficient).
                //
                ((unsigned char *)
                     lpDstSurface->pixels)[(lpDstSurface->h * lpDstSurface->w) - (y * lpDstSurface->pitch + x)] =
                    lpBitmapRLE[j];
            }
            lpBitmapRLE += T;
            i += T;
        }
    }

end:
    //
    // Success
    //
    return 0;
}
