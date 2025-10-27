//
// Created on 2025/10/18.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "include/scene.h"
#include "input.h"
#include "palette.h"
#include <cstdint>


#define MAX_SPRITE_TO_DRAW 2048


static SPRITE_TO_DRAW g_rgSpriteToDraw[MAX_SPRITE_TO_DRAW];
static int g_nSpriteToDraw;
/*++
目的：
计算可能覆盖指定角色的所有图块。添加互动程序
也在我们的名单上。
参数：
[IN]lpSpriteToDraw-指向SPRITE_to_DRAW结构的指针。
返回值：
没有。
--*/
static void PAL_CalcCoverTiles(SPRITE_TO_DRAW *lpSpriteToDraw) {
    int x, y, i, l, iTileHeight;
    const uint8_t *lpTile;

    const int sx = PAL_X(gpGlobals->viewport) + PAL_X(lpSpriteToDraw->pos);
    const int sy = PAL_Y(gpGlobals->viewport) + PAL_Y(lpSpriteToDraw->pos);
    const int sh = ((sx % 32) ? 1 : 0);

    const int width = PAL_RLEGetWidth(lpSpriteToDraw->lpSpriteFrame);
    const int height = PAL_RLEGetHeight(lpSpriteToDraw->lpSpriteFrame);

    int dx = 0;
    int dy = 0;
    int dh = 0;

    //
    // Loop through all the tiles in the area of the sprite.
    //
    for (y = (sy - height - 15) / 16; y <= sy / 16; y++) {
        for (x = (sx - width / 2) / 32; x <= (sx + width / 2) / 32; x++) {
            for (i = ((x == (sx - width / 2) / 32) ? 0 : 3); i < 5; i++) {
                //
                // Scan tiles in the following form (* = to scan):
                //
                // . . . * * * . . .
                //  . . . * * . . . .
                //
                switch (i) {
                case 0:
                    dx = x;
                    dy = y;
                    dh = sh;
                    break;

                case 1:
                    dx = x - 1;
                    break;

                case 2:
                    dx = (sh ? x : (x - 1));
                    dy = (sh ? (y + 1) : y);
                    dh = 1 - sh;
                    break;

                case 3:
                    dx = x + 1;
                    dy = y;
                    dh = sh;
                    break;

                case 4:
                    dx = (sh ? (x + 1) : x);
                    dy = (sh ? (y + 1) : y);
                    dh = 1 - sh;
                    break;
                }

                for (l = 0; l < 2; l++) {
                    lpTile = PAL_MapGetTileBitmap(dx, dy, dh, l, PAL_GetCurrentMap());
                    iTileHeight = (signed char)PAL_MapGetTileHeight(dx, dy, dh, l, PAL_GetCurrentMap());

                    //
                    // Check if this tile may cover the sprites
                    //
                    if (lpTile != NULL && iTileHeight > 0 && (dy + iTileHeight) * 16 + dh * 8 >= sy) {
                        //
                        // This tile may cover the sprite
                        //
                        PAL_AddSpriteToDraw(lpTile, dx * 32 + dh * 16 - 16 - PAL_X(gpGlobals->viewport),
                                            dy * 16 + dh * 8 + 7 + l + iTileHeight * 8 - PAL_Y(gpGlobals->viewport),
                                            iTileHeight * 8 + l);
                    }
                }
            }
        }
    }
}

/*++
目的：
在我们的绘图列表中添加一个精灵。
参数：
[IN]lpSpriteFrame-精灵帧的位图。
[IN]x-屏幕上的x坐标。
[IN]y-屏幕上的y坐标。
[IN]iLayer-角色的图层。
返回值：
没有。
--*/
static void PAL_AddSpriteToDraw(const unsigned char *lpSpriteFrame, int x, int y, int iLayer) {
    assert(g_nSpriteToDraw < MAX_SPRITE_TO_DRAW);

    g_rgSpriteToDraw[g_nSpriteToDraw].lpSpriteFrame = lpSpriteFrame;
    g_rgSpriteToDraw[g_nSpriteToDraw].pos = PAL_XY(x, y);
    g_rgSpriteToDraw[g_nSpriteToDraw].iLayer = iLayer;

    g_nSpriteToDraw++;
}

/*++
目的：
需要时应用屏幕挥舞效果。
参数：
[OUT]lpSurface-待处理的表面。
返回值：
没有。
--*/
void PAL_ApplyWave(SDL_Surface *lpSurface) {
    int wave[32];
    int i, a, b;
    static int index = 0;
    uint8_t *p;
    uint8_t buf[320];

    gpGlobals->wScreenWave += gpGlobals->sWaveProgression;

    if (gpGlobals->wScreenWave == 0 || gpGlobals->wScreenWave >= 256) {
        //
        // No need to wave the screen
        //
        gpGlobals->wScreenWave = 0;
        gpGlobals->sWaveProgression = 0;
        return;
    }

    //
    // Calculate the waving offsets.
    //
    a = 0;
    b = 60 + 8;

    for (i = 0; i < 16; i++) {
        b -= 8;
        a += b;

        //
        // WARNING: assuming the screen width is 320
        //
        wave[i] = a * gpGlobals->wScreenWave / 256;
        wave[i + 16] = 320 - wave[i];
    }

    //
    // Apply the effect.
    // WARNING: only works with 320x200 8-bit surface.
    //
    a = index;
    p = (uint8_t *)(lpSurface->pixels);

    //
    // Loop through all lines in the screen buffer.
    //
    for (i = 0; i < 200; i++) {
        b = wave[a];

        if (b > 0) {
            //
            // Do a shift on the current line with the calculated offset.
            //
            memcpy(buf, p, b);
            // memmove(p, p + b, 320 - b);
            memmove(p, &p[b], 320 - b);
            // memcpy(p + 320 - b, buf, b);
            memcpy(&p[320 - b], buf, b);
        }

        a = (a + 1) % 32;
        p += lpSurface->pitch;
    }

    index = (index + 1) % 32;
}

/*++
目的：
检查指定位置是否有障碍物。
参数：
[IN]pos-要检查的位置。
[IN]fCheckEventObjects-如果检查事件对象，则为TRUE，如果仅检查事件对象则为FALSE查看地图。
[IN]wSelfObject-将被跳过的事件对象。
返回值：
如果位置是障碍物，则为TRUE，否则为FALSE。
--*/
bool PAL_CheckObstacle(uint32_t pos, bool fCheckEventObjects, uint16_t wSelfObject) {
    int x, y, h, xr, yr;

    if (PAL_X(pos) < 0 || PAL_X(pos) >= 2048 || PAL_Y(pos) < 0 || PAL_Y(pos) >= 2048) {
        return true;
    }

    //
    // Check if the map tile at the specified position is blocking
    //
    x = PAL_X(pos) / 32;
    y = PAL_Y(pos) / 16;
    h = 0;

    xr = PAL_X(pos) % 32;
    yr = PAL_Y(pos) % 16;

    if (xr + yr * 2 >= 16) {
        if (xr + yr * 2 >= 48) {
            x++;
            y++;
        } else if (32 - xr + yr * 2 < 16) {
            x++;
        } else if (32 - xr + yr * 2 < 48) {
            h = 1;
        } else {
            y++;
        }
    }

    if (PAL_MapTileIsBlocked(x, y, h, PAL_GetCurrentMap())) {
        return true;
    }

    if (fCheckEventObjects) {
        //
        // Loop through all event objects in the current scene
        //
        int i;
        for (i = gpGlobals->g.rgScene[gpGlobals->wNumScene - 1].wEventObjectIndex;
             i < gpGlobals->g.rgScene[gpGlobals->wNumScene].wEventObjectIndex; i++) {
            LPEVENTOBJECT p = &(gpGlobals->g.lprgEventObject[i]);
            if (i == wSelfObject - 1) {
                //
                // Skip myself
                //
                continue;
            }

            //
            // Is this object a blocking one?
            //
            if (p->sState >= kObjStateBlocker) {
                //
                // Check for collision
                //
                if (abs(p->x - PAL_X(pos)) + abs(p->y - PAL_Y(pos)) * 2 < 16) {
                    return true;
                }
            }
        }
    }

    return false;
}

/*++
目的：
移动指定的事件对象（NPC）并设置其动画。
参数：
[IN]wEventObjectID-要移动的事件对象。
[IN]iSpeed-运动速度。
返回值：
没有。
--*/
void PAL_NPCWalkOneStep(uint16_t wEventObjectID, int iSpeed) {
    LPEVENTOBJECT p;

    //
    // Check for invalid parameters
    //
    if (wEventObjectID == 0 || wEventObjectID > gpGlobals->g.nEventObject) {
        return;
    }

    p = &(gpGlobals->g.lprgEventObject[wEventObjectID - 1]);

    //
    // Move the event object by the specified direction
    //
    p->x += ((p->wDirection == kDirWest || p->wDirection == kDirSouth) ? -2 : 2) * iSpeed;
    p->y += ((p->wDirection == kDirWest || p->wDirection == kDirNorth) ? -1 : 1) * iSpeed;

    //
    // Update the gesture
    //
    if (p->nSpriteFrames > 0) {
        p->wCurrentFrameNum++;
        p->wCurrentFrameNum %= (p->nSpriteFrames == 3 ? 4 : p->nSpriteFrames);
    } else if (p->nSpriteFramesAuto > 0) {
        p->wCurrentFrameNum++;
        p->wCurrentFrameNum %= p->nSpriteFramesAuto;
    }
}

/*++
目的：
将所有精灵绘制到场景中。
参数：
没有。
返回值：
没有。
--*/
static void PAL_SceneDrawSprites(void) {
    int i, x, y, vy;

    g_nSpriteToDraw = 0;

    //
    // Put all the sprites to be drawn into our array.
    //

    //
    // Players
    //
    for (i = 0; i <= (short)gpGlobals->wMaxPartyMemberIndex + gpGlobals->nFollower; i++) {
        const unsigned char *lpBitmap =
            PAL_SpriteGetFrame(PAL_GetPlayerSprite((uint8_t)i), gpGlobals->rgParty[i].wFrame);

        if (lpBitmap == NULL) {
            continue;
        }

        //
        // Add it to our array
        //
        PAL_AddSpriteToDraw(lpBitmap, gpGlobals->rgParty[i].x - PAL_RLEGetWidth(lpBitmap) / 2,
                            gpGlobals->rgParty[i].y + gpGlobals->wLayer + 10, gpGlobals->wLayer + 6);

        //
        // Calculate covering tiles on the map
        // 计算地图上的覆盖瓷砖
        //
        PAL_CalcCoverTiles(&g_rgSpriteToDraw[g_nSpriteToDraw - 1]);
    }

    //
    // Event Objects (Monsters/NPCs/others)
    //
    for (i = gpGlobals->g.rgScene[gpGlobals->wNumScene - 1].wEventObjectIndex;
         i < gpGlobals->g.rgScene[gpGlobals->wNumScene].wEventObjectIndex; i++) {
        const unsigned char *lpFrame;
        unsigned char *lpSprite;

        LPEVENTOBJECT lpEvtObj = &(gpGlobals->g.lprgEventObject[i]);

        int iFrame;

        if (lpEvtObj->sState == kObjStateHidden || lpEvtObj->sVanishTime > 0 || lpEvtObj->sState < 0) {
            continue;
        }

        //
        // Get the sprite
        //
        lpSprite = PAL_GetEventObjectSprite((uint16_t)i + 1);
        if (lpSprite == NULL) {
            continue;
        }

        iFrame = lpEvtObj->wCurrentFrameNum;
        if (lpEvtObj->nSpriteFrames == 3) {
            //
            // walking character
            //
            if (iFrame == 2) {
                iFrame = 0;
            }

            if (iFrame == 3) {
                iFrame = 2;
            }
        }

        lpFrame = PAL_SpriteGetFrame(lpSprite, lpEvtObj->wDirection * lpEvtObj->nSpriteFrames + iFrame);

        if (lpFrame == NULL) {
            continue;
        }

        //
        // Calculate the coordinate and check if outside the screen
        //
        x = (short)lpEvtObj->x - PAL_X(gpGlobals->viewport);
        x -= PAL_RLEGetWidth(lpFrame) / 2;


#ifdef BIG_RESOLUTION
        if (x >= g_iSurfaceWidth)
#else
        if (x >= 320 || x < -(int)PAL_RLEGetWidth(lpFrame))
#endif
        {
            //
            // outside the screen; skip it
            //
            continue;
        }

        y = (short)lpEvtObj->y - PAL_Y(gpGlobals->viewport);
        y += lpEvtObj->sLayer * 8 + 9;

        vy = y - PAL_RLEGetHeight(lpFrame) - lpEvtObj->sLayer * 8 + 2;
#ifdef BIG_RESOLUTION
        if (vy >= g_iSurfaceHeight)
#else
        if (vy >= 200 || vy < -(int)PAL_RLEGetHeight(lpFrame))
#endif
        {
            //
            // outside the screen; skip it
            //
            continue;
        }

        //
        // Add it into the array
        //
        PAL_AddSpriteToDraw(lpFrame, x, y, lpEvtObj->sLayer * 8 + 2);

        //
        // Calculate covering map tiles
        //
        PAL_CalcCoverTiles(&g_rgSpriteToDraw[g_nSpriteToDraw - 1]);
    }

    //
    // All sprites are now in our array; sort them by their vertical positions.
    //
    for (x = 0; x < g_nSpriteToDraw - 1; x++) {
        SPRITE_TO_DRAW tmp;
        bool fSwap = false;

        for (y = 0; y < g_nSpriteToDraw - 1 - x; y++) {
            if (PAL_Y(g_rgSpriteToDraw[y].pos) > PAL_Y(g_rgSpriteToDraw[y + 1].pos)) {
                fSwap = true;

                tmp = g_rgSpriteToDraw[y];
                g_rgSpriteToDraw[y] = g_rgSpriteToDraw[y + 1];
                g_rgSpriteToDraw[y + 1] = tmp;
            }
        }

        if (!fSwap) {
            break;
        }
    }

    //
    // Draw all the sprites to the screen.
    //
    for (i = 0; i < g_nSpriteToDraw; i++) {
        SPRITE_TO_DRAW *p = &g_rgSpriteToDraw[i];

        x = PAL_X(p->pos);
        y = PAL_Y(p->pos) - PAL_RLEGetHeight(p->lpSpriteFrame) - p->iLayer;

        PAL_RLEBlitToSurface(p->lpSpriteFrame, gpScreen, PAL_XY(x, y));
    }
}

/*++
目的：
更新所有队伍成员的位置和行走姿势。
参数：
没有。
返回值：
没有。
--*/
void PAL_UpdateParty(void) {
    int xSource, ySource, xTarget, yTarget, xOffset, yOffset, i;

    //
    // Has user pressed one of the arrow keys?
    //
    if (g_InputState.dir != kDirUnknown) {
        xOffset = ((g_InputState.dir == kDirWest || g_InputState.dir == kDirSouth) ? -16 : 16);
        yOffset = ((g_InputState.dir == kDirWest || g_InputState.dir == kDirNorth) ? -8 : 8);

        xSource = PAL_X(gpGlobals->viewport) + PAL_X(gpGlobals->partyoffset);
        ySource = PAL_Y(gpGlobals->viewport) + PAL_Y(gpGlobals->partyoffset);

        xTarget = xSource + xOffset;
        yTarget = ySource + yOffset;

        gpGlobals->wPartyDirection = g_InputState.dir;

        //
        // Check for obstacles on the destination location
        //
        if (!PAL_CheckObstacle(PAL_XY(xTarget, yTarget), true, 0)) {
            //
            // Player will actually be moved. Store trail.
            //
            for (i = 3; i >= 0; i--) {
                gpGlobals->rgTrail[i + 1] = gpGlobals->rgTrail[i];
            }

            gpGlobals->rgTrail[0].wDirection = g_InputState.dir;
            gpGlobals->rgTrail[0].x = xSource;
            gpGlobals->rgTrail[0].y = ySource;

            //
            // Move the viewport
            //
            gpGlobals->viewport = PAL_XY(PAL_X(gpGlobals->viewport) + xOffset, PAL_Y(gpGlobals->viewport) + yOffset);

            //
            // Update gestures
            //
            PAL_UpdatePartyGestures(true);
            return; // don't go further
        }
    }

    PAL_UpdatePartyGestures(false);
}

/*++
目的：
更新所有队伍成员的姿势。
参数：
[IN]f步行-无论聚会是否在步行。
返回值：
没有。
--*/
void PAL_UpdatePartyGestures(bool fWalking) {
    static int s_iThisStepFrame = 0;
    int iStepFrameFollower = 0, iStepFrameLeader = 0;
    int i;

    if (fWalking) {
        //
        // Update the gesture for party leader
        //
        s_iThisStepFrame = (s_iThisStepFrame + 1) % 4;
        if (s_iThisStepFrame & 1) {
            iStepFrameLeader = (s_iThisStepFrame + 1) / 2;
            iStepFrameFollower = 3 - iStepFrameLeader;
        } else {
            iStepFrameLeader = 0;
            iStepFrameFollower = 0;
        }

        gpGlobals->rgParty[0].x = PAL_X(gpGlobals->partyoffset);
        gpGlobals->rgParty[0].y = PAL_Y(gpGlobals->partyoffset);

        if (gpGlobals->g.PlayerRoles.rgwWalkFrames[gpGlobals->rgParty[0].wPlayerRole] == 4) {
            gpGlobals->rgParty[0].wFrame = gpGlobals->wPartyDirection * 4 + s_iThisStepFrame;
        } else {
            gpGlobals->rgParty[0].wFrame = gpGlobals->wPartyDirection * 3 + iStepFrameLeader;
        }

        //
        // Update the gestures and positions for other party members
        //
        for (i = 1; i <= (short)gpGlobals->wMaxPartyMemberIndex; i++) {
            gpGlobals->rgParty[i].x = gpGlobals->rgTrail[i - 1].x - PAL_X(gpGlobals->viewport);
            gpGlobals->rgParty[i].y = gpGlobals->rgTrail[i - 1].y - PAL_Y(gpGlobals->viewport);

            gpGlobals->rgParty[i].x +=
                ((gpGlobals->rgTrail[i - 1].wDirection == kDirWest || gpGlobals->rgTrail[i - 1].wDirection == kDirSouth)
                     ? 16
                     : -16);
            gpGlobals->rgParty[i].y +=
                ((gpGlobals->rgTrail[i - 1].wDirection == kDirWest || gpGlobals->rgTrail[i - 1].wDirection == kDirNorth)
                     ? 8
                     : -8);
            //
            // Adjust the position if there is obstacle
            //
            if (PAL_CheckObstacle(PAL_XY(gpGlobals->rgParty[i].x + PAL_X(gpGlobals->viewport),
                                         gpGlobals->rgParty[i].y + PAL_Y(gpGlobals->viewport)),
                                  true, 0)) {
                gpGlobals->rgParty[i].x = gpGlobals->rgTrail[i - 1].x - PAL_X(gpGlobals->viewport);
                gpGlobals->rgParty[i].y = gpGlobals->rgTrail[i - 1].y - PAL_Y(gpGlobals->viewport);
            }
            //
            // Update gesture for this party member
            //
            if (gpGlobals->g.PlayerRoles.rgwWalkFrames[gpGlobals->rgParty[i].wPlayerRole] == 4) {
                gpGlobals->rgParty[i].wFrame = gpGlobals->rgTrail[i - 1].wDirection * 4 + s_iThisStepFrame;
            } else {
                gpGlobals->rgParty[i].wFrame = gpGlobals->rgTrail[i - 1].wDirection * 3 + iStepFrameLeader;
            }
        }

        if (gpGlobals->nFollower > 0) {
            //
            // Update the position and gesture for the follower
            //
            gpGlobals->rgParty[gpGlobals->wMaxPartyMemberIndex + 1].x =
                gpGlobals->rgTrail[gpGlobals->wMaxPartyMemberIndex + 1].x - PAL_X(gpGlobals->viewport);
            gpGlobals->rgParty[gpGlobals->wMaxPartyMemberIndex + 1].y =
                gpGlobals->rgTrail[gpGlobals->wMaxPartyMemberIndex + 1].y - PAL_Y(gpGlobals->viewport);
            gpGlobals->rgParty[gpGlobals->wMaxPartyMemberIndex + 1].wFrame =
                gpGlobals->rgTrail[gpGlobals->wMaxPartyMemberIndex + 1].wDirection * 3 + iStepFrameFollower;
        }
    } else {
        //
        // Player is not moved. Use the "standing" gesture instead of "walking" one.
        //
        i = gpGlobals->g.PlayerRoles.rgwWalkFrames[gpGlobals->rgParty[0].wPlayerRole];
        if (i == 0) {
            i = 3;
        }
        gpGlobals->rgParty[0].wFrame = gpGlobals->wPartyDirection * i;

        for (i = 1; i <= (short)gpGlobals->wMaxPartyMemberIndex; i++) {
            int f = gpGlobals->g.PlayerRoles.rgwWalkFrames[gpGlobals->rgParty[i].wPlayerRole];
            if (f == 0) {
                f = 3;
            }
            gpGlobals->rgParty[i].wFrame = gpGlobals->rgTrail[2].wDirection * f;
        }

        if (gpGlobals->nFollower > 0) {
            gpGlobals->rgParty[gpGlobals->wMaxPartyMemberIndex + 1].wFrame = gpGlobals->rgTrail[3].wDirection * 3;
        }

        s_iThisStepFrame &= 2;
        s_iThisStepFrame ^= 2;
    }
}

/*++
目的：
将当前帧的场景绘制到屏幕上。地图和
精灵在这里处理。
参数：
没有。
返回值：
没有。
--*/
void PAL_MakeScene(void) {
#ifdef BIG_RESOLUTION
    // brief A rectangle, with the origin at the upper left.
    static SDL_Rect rect = {0, 0, 0, 0};
    rect.w = g_iSurfaceWidth;
    rect.h = g_iSurfaceHeight;
#else
    static SDL_Rect rect = {0, 0, 320, 200};
#endif
    //
    // Step 1: Draw the complete map, for both of the layers.
    // 步骤1：绘制两层的完整地图。
    //
    rect.x = PAL_X(gpGlobals->viewport);
    rect.y = PAL_Y(gpGlobals->viewport);

    PAL_MapBlitToSurface(PAL_GetCurrentMap(), gpScreen, &rect, 0);
    PAL_MapBlitToSurface(PAL_GetCurrentMap(), gpScreen, &rect, 1);

    //
    // Step 2: Apply screen waving effects.
    // 步骤2：应用屏幕波动效果。
    //
    PAL_ApplyWave(gpScreen);

    //
    // Step 3: Draw all the sprites.
    // 第三步：绘制所有精灵。
    //
    PAL_SceneDrawSprites();

    //
    // Check if we need to fade in.
    //
    if (gpGlobals->fNeedToFadeIn) {
        VIDEO_UpdateScreen(NULL);
        PAL_FadeIn(gpGlobals->wNumPalette, gpGlobals->fNightPalette, 1);
        gpGlobals->fNeedToFadeIn = false;
    }
}