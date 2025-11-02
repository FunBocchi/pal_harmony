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
    if (isPress) {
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
        case kKeyDefend: // 自动防御
            if (gpGlobals->fInBattle) {
                g_InputState.dwKeyPress |= kKeyDefend;
            }
            break;
        case kKeyRepeat: // 重复上一回合的动作
            if (gpGlobals->fInBattle) {
                g_InputState.dwKeyPress |= kKeyRepeat;
            }
            break;
        case kKeyForce: // 自动使用最强的法术攻击（如果真气不足则采用一般攻击）
            if (gpGlobals->fInBattle) {
                g_InputState.dwKeyPress |= kKeyForce;
            }
            break;
        case kKeyAuto: // 全员围攻（取消按ESC）
            if (gpGlobals->fInBattle) {
                g_InputState.dwKeyPress |= kKeyAuto;
            }
            break;
        case kKeyStatus: // 查看全员状态
            g_InputState.dwKeyPress |= kKeyStatus;
            break;
        case kKeyThrowItem: // 投掷
            g_InputState.dwKeyPress |= kKeyThrowItem;
            break;
        case kKeyUseItem: // 使用道具
            g_InputState.dwKeyPress |= kKeyUseItem;
            break;
        case kKeyFlee: // 该回合全员逃跑
            g_InputState.dwKeyPress |= kKeyFlee;
            break;
        case kKeyPgUp: // 上一页
            g_InputState.dwKeyPress |= kKeyPgUp;
            break;
        case kKeyPgDn: // 下一页
            g_InputState.dwKeyPress |= kKeyPgDn;
            break;
        default:
            break;
        }
    } else {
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
