//
// Created on 2025/10/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_MAIN_TEST_H
#define PAL_HARMONY_1_MAIN_TEST_H
#include "samples/sample_xcomponent.h"
#include "video.h"

void init_main();
void tall_main();
static void PAL_Init();
void PAL_Init_01();
static void PAL_GameStart(void);
void PAL_Shutdown(void);
void PAL_TrademarkScreen(void);
void PAL_SplashScreen(void);
#endif // PAL_HARMONY_1_MAIN_TEST_H
