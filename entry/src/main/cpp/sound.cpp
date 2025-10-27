//
// Created on 2025/10/22.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "sound.h"
#include "my_avplayer.h"
#include "samples/sample_xcomponent.h"
#include "util.h"
#include <rawfile/raw_file.h>
#include <rawfile/raw_file_manager.h>
static bool gSndOpened = false;

bool g_fNoSound = false;
bool g_fNoMusic = false;
int PAL_PlayMUS_tmp = 4;
#ifdef PAL_HAS_NATIVEMIDI
BOOL g_fUseMidi = FALSE;
#endif

static bool g_fUseWav = false;
// 初始化音乐系统
void init_sound() {
    RawFile *f = OH_ResourceManager_OpenRawFile(mNativeResMgr, "musics/1.mp3");
    init_SEF_avplayer(f);
    RawFile *f1 = OH_ResourceManager_OpenRawFile(mNativeResMgr, "musics/004.mp3");
    init_BGM_avplayer(f1);
}
/*++
  Purpose:    Start playing the specified music.
  功能：			播放指定的音乐
  Parameters:    [IN]  iNumRIX - number of the music. 0 to stop playing current music.
  参数：			音乐的序号；0为停止播放
                [IN]  fLoop - Whether the music should be looped or not.
                音乐是否循环播放
                [IN]  flFadeTime - the fade in/out time when switching music.
                换音乐时淡出淡入的时间长短
  Return value:    None.
  返回值：无
--*/
void PAL_PlayMUS(int iNumRIX, bool fLoop, float flFadeTime) {
    if (PAL_PlayMUS_tmp != iNumRIX) {
        if (iNumRIX) {
            RawFile *f = OH_ResourceManager_OpenRawFile(mNativeResMgr, va("musics/%.3d%s", iNumRIX, ".mp3"));
            is_bgm_fLoop_player(fLoop);
            BGM_AVplayer(f);
        } else {
            BGM_Pause();
        }
        PAL_PlayMUS_tmp = iNumRIX;
    }
}

/*++
  Purpose:    Start playing the specified music.
  功能：			播放指定的音效
  Parameters:    [IN]  iNumRIX - number of the music. 0 to stop playing current music.
  Return value:    None.
  返回值：无
--*/
void SOUND_Play(int iNumRIX) {
    if (iNumRIX) {
        RawFile *f = OH_ResourceManager_OpenRawFile(mNativeResMgr, va("voc/voc%d%s", iNumRIX, ".mp3"));
//        is_sef_fLoop_player(fLoop);
        SEF_AVplayer(f);
    } else {
        SEF_Pause();
    }
}