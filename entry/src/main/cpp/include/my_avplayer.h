//
// Created on 2025/10/17.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef PAL_HARMONY_1_0_MY_AVPLAYER_H
#define PAL_HARMONY_1_0_MY_AVPLAYER_H
#include <multimedia/player_framework/avplayer.h>
#include <rawfile/raw_file.h>

#include "common/log_common.h"
#include "multimedia/player_framework/avplayer_base.h"

void OHAVPlayerOnInfoCallback(OH_AVPlayer *player, AVPlayerOnInfoType type, OH_AVFormat *infoBody, void *userData);

void OHAVPlayerOnErrorCallback(OH_AVPlayer *player, int32_t errorCode, const char *errorMsg, void *userData);

void init_BGM_avplayer(RawFile *fp);

void BGM_AVplayer(RawFile *fp);


void init_SEF_avplayer(RawFile *fp);
void SEF_AVplayer(RawFile *fp);
void is_bgm_fLoop_player(bool p);
void is_sef_fLoop_player(bool p);
void BGM_Pause();
void SEF_Pause();
#endif // PAL_HARMONY_1_0_MY_AVPLAYER_H
