//
// Created on 2025/10/18.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "map.h"
/*++
目的：
获取指定层上（x，y，h）位置的平铺位图。
参数：
[IN]x-图块的列号。
[IN]y-地图中的行号。
[IN]h-地图中的每一行都有两行图块，0和1。（详见map.h。）
[IN]ucLayer-图层。0代表底部，1代表顶部。
[IN]lpMap-指向已加载映射的指针。
返回值：
指向位图的指针。如果失败，则返回NULL。
--*/
#include <cstddef>
#include <cstdint>
const unsigned char *PAL_MapGetTileBitmap(uint8_t x, uint8_t y, uint8_t h, uint8_t ucLayer, LPCPALMAP lpMap) {
    uint32_t d;

    //
    // Check for invalid parameters.
    //
    if (x >= 64 || y >= 128 || h > 1 || lpMap == NULL) {
        return NULL;
    }


    //
    // Get the tile data of the specified location.
    //
    d = lpMap->Tiles[y][x][h];

    if (ucLayer == 0) {
        //
        // Bottom layer
        //
        return PAL_SpriteGetFrame(lpMap->pTileSprite, (d & 0xFF) | ((d >> 4) & 0x100));
    } else {
        //
        // Top layer
        //
        d >>= 16;
        return PAL_SpriteGetFrame(lpMap->pTileSprite, ((d & 0xFF) | ((d >> 4) & 0x100)) - 1);
    }
}

/*++
目的：
获取指定磁贴的逻辑高度值。使用此值
判断平铺位图是否应该覆盖精灵。
参数：
[IN]x-图块的列号。
[IN]y-地图中的行号。
[IN]h-地图中的每一行都有两行图块，0和1。（详见map.h。）
[IN]ucLayer-图层。0代表底部，1代表顶部。
[IN]lpMap-指向已加载映射的指针。
返回值：
指定磁贴的逻辑高度值。
--*/
uint8_t PAL_MapGetTileHeight(uint8_t x, uint8_t y, uint8_t h, uint8_t ucLayer, LPCPALMAP lpMap) {
    uint32_t d;

    //
    // Check for invalid parameters.
    //
    if (y >= 128 || x >= 64 || h > 1 || lpMap == NULL) {
        return 0;
    }

    d = lpMap->Tiles[y][x][h];

    if (ucLayer) {
        d >>= 16;
    }

    d >>= 8;
    return (uint8_t)(d & 0xf);
}

/*++
目的：
从MKF文件加载指定的贴图以及平铺位图。
参数：
[IN]iMapNum-要加载的地图编号。
[IN]fpMapMKF-指向fopen'ed map.mkf文件的指针，该文件
包含地图图块数据。
[IN]fpGopMKF-指向fopen'ed gop.mkf文件的指针，该文件
包含磁贴位图。位图可以读取
通过PAL_SpriteGetFrame（）函数。
返回值：
指向已加载映射的指针。如果失败，则返回NULL。
--*/
LPPALMAP
PAL_LoadMap(int iMapNum, RawFile *fpMapMKF, RawFile *fpGopMKF) {
    uint8_t *buf;
    int size, i, j;
    LPPALMAP map;

    //
    // Check for invalid map number.
    //
    if (iMapNum >= PAL_MKFGetChunkCount(fpMapMKF) || iMapNum >= PAL_MKFGetChunkCount(fpGopMKF) || iMapNum <= 0) {
        return NULL;
    }

    //
    // Load the map tile data.
    //
    size = PAL_MKFGetChunkSize(iMapNum, fpMapMKF);

    //
    // Allocate a temporary buffer for the compressed data.
    //
    buf = (uint8_t *)malloc(size);
    if (buf == NULL) {
        return NULL;
    }

    //
    // Create the map instance.
    //
    map = (LPPALMAP)malloc(sizeof(PALMAP));
    if (map == NULL) {
        return NULL;
    }

    //
    // Read the map data.
    //
    if (PAL_MKFReadChunk(buf, size, iMapNum, fpMapMKF) < 0) {
        free(buf);
        free(map);
        return NULL;
    }

    //
    // Decompress the tile data.
    //
    if (Decompress(buf, (uint8_t *)(map->Tiles), sizeof(map->Tiles)) < 0) {
        free(map);
        free(buf);
        return NULL;
    }

    //
    // The compressed data is useless now; delete it.
    //
    free(buf);

    //
    // Adjust the endianness of the decompressed data.
    //
    for (i = 0; i < 128; i++) {
        for (j = 0; j < 64; j++) {
            map->Tiles[i][j][0] = SWAP32(map->Tiles[i][j][0]);
            map->Tiles[i][j][1] = SWAP32(map->Tiles[i][j][1]);
        }
    }

    //
    // Load the tile bitmaps.
    //
    size = PAL_MKFGetChunkSize(iMapNum, fpGopMKF);

    if (size <= 0) {
        free(map);
        return NULL;
    }
    map->pTileSprite = (unsigned char *)malloc(size);
    if (map->pTileSprite == NULL) {
        free(map);
        return NULL;
    }
    if (PAL_MKFReadChunk(map->pTileSprite, size, iMapNum, fpGopMKF) < 0) {
        free(map);
        return NULL;
    }

    //
    // Done.
    //
    map->iMapNum = iMapNum;

    return map;
}

/*++
目的：
释放加载的贴图以及平铺位图。
参数：
[IN]lpMap-指向加载的映射结构的指针。
返回值：
没有。
--*/
void PAL_FreeMap(LPPALMAP lpMap) {
    //
    // Check for NULL pointer.
    //
    if (lpMap == NULL) {
        return;
    }

    //
    // Free the tile bitmaps.
    //
    if (lpMap->pTileSprite != NULL) {
        free(lpMap->pTileSprite);
    }

    //
    // Delete the instance.
    //
    free(lpMap);
}

/*++
目的：
将指定的贴图区域平铺到SDL曲面上。
参数：
[IN]lpMap-指向映射的指针。
[OUT]lpSurface-指向目标曲面的指针。
[IN]lpSrcRect-指向源区域的指针。
[IN]ucLayer-图层。0代表底部，1代表顶部。
返回值：
没有。
--*/
void PAL_MapBlitToSurface(LPCPALMAP lpMap, SDL_Surface *lpSurface, const SDL_Rect *lpSrcRect, uint8_t ucLayer) {
    int sx, sy, dx, dy, x, y, h, xPos, yPos;
    const unsigned char *lpBitmap = NULL;

    //
    // Convert the coordinate
    //
    sy = lpSrcRect->y / 16 - 1;
    dy = (lpSrcRect->y + lpSrcRect->h) / 16 + 2;
    sx = lpSrcRect->x / 32 - 1;
    dx = (lpSrcRect->x + lpSrcRect->w) / 32 + 2;

    //
    // Do the drawing.
    //
    yPos = sy * 16 - 8 - lpSrcRect->y;
    for (y = sy; y < dy; y++) {
        for (h = 0; h < 2; h++, yPos += 8) {
            xPos = sx * 32 + h * 16 - 16 - lpSrcRect->x;
            for (x = sx; x < dx; x++, xPos += 32) {
                lpBitmap = PAL_MapGetTileBitmap((uint8_t)x, (uint8_t)y, (uint8_t)h, ucLayer, lpMap);

                if (lpBitmap == NULL) {

                    if (ucLayer) {
                        continue;
                    }
                    lpBitmap = PAL_MapGetTileBitmap(0, 0, 0, ucLayer, lpMap);
                }
                PAL_RLEBlitToSurface(lpBitmap, lpSurface, PAL_XY(xPos, yPos));
            }
        }
    }
}

/*++
目的：
检查指定位置的瓷砖是否被堵塞。
参数：
[IN]x-图块的列号。
[IN]y-地图中的行号。
[IN]h-地图中的每一行都有两行图块，0和1。（详见map.h。）
[IN]lpMap-指向已加载映射的指针。
返回值：
如果磁贴被阻止，则为TRUE，否则为FALSE。
--*/
bool PAL_MapTileIsBlocked(uint8_t x, uint8_t y, uint8_t h, LPCPALMAP lpMap) {
    //
    // Check for invalid parameters.
    //
    if (x >= 64 || y >= 128 || h > 1 || lpMap == NULL) {
        return true;
    }

    return (lpMap->Tiles[y][x][h] & 0x2000) >> 13;
}
