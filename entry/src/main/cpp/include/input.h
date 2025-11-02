//
// Created on 2025/10/15.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_INPUT_H
#define PAL_HARMONY_1_0_INPUT_H
#include "common/log_common.h"
#include "palcommon.h"
#include "util.h"
#include <cstdint>
#include <uv.h>

typedef struct tagPALINPUTSTATE {
    PALDIRECTION dir, prevdir;
    uint32_t dwKeyPress;
} PALINPUTSTATE;

extern volatile PALINPUTSTATE g_InputState;

enum PALKEY {
    kKeyMenu = (1 << 0),
    kKeySearch = (1 << 1),
    kKeyDown = (1 << 2),
    kKeyLeft = (1 << 3),
    kKeyUp = (1 << 4),
    kKeyRight = (1 << 5),
    kKeyPgUp = (1 << 6),
    kKeyPgDn = (1 << 7),
    kKeyRepeat = (1 << 8),
    kKeyAuto = (1 << 9),
    kKeyDefend = (1 << 10),
    kKeyUseItem = (1 << 11),
    kKeyThrowItem = (1 << 12),
    kKeyFlee = (1 << 13),
    kKeyStatus = (1 << 14),
    kKeyForce = (1 << 15),
};

void input_(int keyCode, bool isPress);
void PAL_ClearKeyState(void);
void PAL_InitInput(void);
void PAL_ClearKeyStateAll(void);

#endif // PAL_HARMONY_1_0_INPUT_H
