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

void input_(int a1, int a2) {
    uv_mutex_lock(&key_mutex);
    if (a2 == 1) {
        switch (a1) {
        case 10: // 上

            if (gpGlobals->fInBattle || g_InputState.dir != kDirNorth) {
                g_InputState.prevdir = (gpGlobals->fInBattle ? kDirUnknown : g_InputState.dir);
                g_InputState.dir = kDirNorth;
                g_InputState.dwKeyPress |= kKeyUp;
                SAMPLE_LOGI("按键上");
            }
            break;
        case 11: // 下
            if (gpGlobals->fInBattle || g_InputState.dir != kDirSouth) {
                g_InputState.prevdir = (gpGlobals->fInBattle ? kDirUnknown : g_InputState.dir);
                g_InputState.dir = kDirSouth;
                g_InputState.dwKeyPress |= kKeyDown;
                SAMPLE_LOGI("按键下");
            }

            break;
        case 12: // 左
            if (gpGlobals->fInBattle || g_InputState.dir != kDirWest) {
                g_InputState.prevdir = (gpGlobals->fInBattle ? kDirUnknown : g_InputState.dir);
                g_InputState.dir = kDirWest;
                g_InputState.dwKeyPress |= kKeyLeft;
                SAMPLE_LOGI("按键左");
            }

            break;
        case 13: // 右
            if (gpGlobals->fInBattle || g_InputState.dir != kDirEast) {
                g_InputState.prevdir = (gpGlobals->fInBattle ? kDirUnknown : g_InputState.dir);
                g_InputState.dir = kDirEast;
                g_InputState.dwKeyPress |= kKeyRight;
                SAMPLE_LOGI("按键右");
            }

            break;
        case 20: // 确定
            g_InputState.dwKeyPress |= kKeySearch;
            SAMPLE_LOGI("按键确定");
            break;
        case 21: // 取消
            g_InputState.dwKeyPress |= kKeyMenu;
            SAMPLE_LOGI("按键取消");
            break;

        default:
            break;
        }
    }
    if (a2 == 0) {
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
