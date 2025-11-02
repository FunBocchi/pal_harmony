//
// Created on 2025/10/15.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "input.h"
#include "my_avplayer.h"
#include "palette.h"
#include "scene.h"
#include "ui.h"
#include "uigame.h"
uv_mutex_t key_mutex;

volatile PALINPUTSTATE g_InputState;

void input_(int keyCode, bool isPress) {
    uv_mutex_lock(&key_mutex);
    if (isPress == 1) {
        switch (keyCode) {
        case kKeyUp: // 上
            if (gpGlobals->fInBattle || g_InputState.dir != kDirNorth) {
                g_InputState.prevdir = (gpGlobals->fInBattle ? kDirUnknown : g_InputState.dir);
                g_InputState.dir = kDirNorth;
                g_InputState.dwKeyPress |= kKeyUp;
            }
            break;
        case kKeyDown: // 下
            if (gpGlobals->fInBattle || g_InputState.dir != kDirSouth) {
                g_InputState.prevdir = (gpGlobals->fInBattle ? kDirUnknown : g_InputState.dir);
                g_InputState.dir = kDirSouth;
                g_InputState.dwKeyPress |= kKeyDown;
            }
            break;
        case kKeyLeft: // 左
            if (gpGlobals->fInBattle || g_InputState.dir != kDirWest) {
                g_InputState.prevdir = (gpGlobals->fInBattle ? kDirUnknown : g_InputState.dir);
                g_InputState.dir = kDirWest;
                g_InputState.dwKeyPress |= kKeyLeft;
            }
            break;
        case kKeyRight: // 右
            if (gpGlobals->fInBattle || g_InputState.dir != kDirEast) {
                g_InputState.prevdir = (gpGlobals->fInBattle ? kDirUnknown : g_InputState.dir);
                g_InputState.dir = kDirEast;
                g_InputState.dwKeyPress |= kKeyRight;
            }
            break;
        case kKeySearch: // 确定
            g_InputState.dwKeyPress |= kKeySearch;
            break;
        case kKeyMenu: // 取消
            g_InputState.dwKeyPress |= kKeyMenu;
            break;
        default:
            break;
        }
    }
    if (isPress == 0) {
        g_InputState.dir = kDirUnknown;
        g_InputState.prevdir = kDirUnknown;
    }
    uv_mutex_unlock(&key_mutex);
}


/*++
目的：
清除按键记录。
参数：
没有。
返回值：
没有。
--*/
void PAL_ClearKeyState(void) {
    uv_mutex_lock(&key_mutex);
    g_InputState.dwKeyPress = 0;
    uv_mutex_unlock(&key_mutex);
}
void PAL_ClearKeyStateAll(void) {
    uv_mutex_lock(&key_mutex);
    g_InputState.dwKeyPress = 0;
    g_InputState.dir = kDirUnknown;
    g_InputState.prevdir = kDirUnknown;
    uv_mutex_unlock(&key_mutex);
}
/*++
目的：
初始化输入子系统。
参数：
没有。
返回值：
没有。
--*/
void PAL_InitInput(void) {
    memset((void *)&g_InputState, 0, sizeof(g_InputState));
    uv_mutex_init(&key_mutex);
    g_InputState.dir = kDirUnknown;
    g_InputState.prevdir = kDirUnknown;
}
