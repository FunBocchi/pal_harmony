//
// Created on 2025/10/25.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".
#include "game.h"
#include "play.h"



/*++
目的：
游戏进入程序。
参数：
没有。
返回值：
没有。
--*/
void PAL_GameMain(void) {
    uint32_t dwTime;
#ifdef SHOW_DATA_IN_BATTLE
    gpGlobals->fShowDataInBattle = false;
#endif
    //
    // Show the opening menu.
    //
    gpGlobals->bCurrentSaveSlot = (uint8_t)PAL_OpeningMenu();

    //
    // Initialize game data and set the flags to load the game resources.
    //
    PAL_InitGameData(gpGlobals->bCurrentSaveSlot);

    //
    // Run the main game loop.
    //
    dwTime = SDL_GetTicks();
    while (true) {
        //
        // Do some initialization at game start.
        //
        if (gpGlobals->fGameStart) { // Do some initialization work when game starts (new game or load game).
            PAL_GameStart();
            gpGlobals->fGameStart = false;
        }
        //
        // 如果需要，加载游戏资源。
        //
        //
        //  Load the game resources if needed.
        //
        PAL_LoadResources();

        //
        // Clear the input state of previous frame.
        //
        //
        // 清除上一帧的输入状态。
        //
        PAL_ClearKeyState();

        //
        // Wait for the time of one frame. Accept input here.
        //
        //
        // 等待一帧的时间。在此处接受输入。
        //
        while (SDL_GetTicks() <= dwTime) {

            SDL_Delay(5);
        }


        //
        // Set the time of the next frame.
        //
        //
        // 设置下一帧的时间。
        //
        dwTime = SDL_GetTicks() + FRAME_TIME;

        //
        // Run the main frame routine.
        //
        //
        // 运行主框架例程。
        //
        PAL_StartFrame();
    }
}

/*++
目的：
在游戏开始时做一些初始化工作（新游戏或加载游戏）。
参数：
没有。
返回值：
没有。
--*/
static void PAL_GameStart(void) {
    PAL_SetLoadFlags(kLoadScene | kLoadPlayerSprite);

    if (!gpGlobals->fEnteringScene) {
        //
        // Fade in music if the player has loaded an old game.
        //
        PAL_PlayMUS(gpGlobals->wNumMusic, true, 1);
    }

    gpGlobals->fNeedToFadeIn = true;
    gpGlobals->dwFrameNum = 0;
}