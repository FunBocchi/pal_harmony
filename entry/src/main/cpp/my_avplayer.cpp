//
// Created on 2025/10/17.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".
// #include <multimedia/player_framework/avplayer.h>
// #include <rawfile/raw_file.h>
//
// #include "common/log_common.h"
// #include "multimedia/player_framework/avplayer_base.h"

#include "my_avplayer.h"
#include <cstdint>
OH_AVPlayer *BGM_player = nullptr;
OH_AVPlayer *SEF_player = nullptr;
// 状态回调函数
void OHAVPlayerOnInfoCallback_BGM(OH_AVPlayer *player, AVPlayerOnInfoType type, OH_AVFormat *infoBody, void *userData) {
    int32_t ret;
    int32_t value = -1;

    int32_t state = -1;
    int32_t stateChangeReason = -1;
    AVPlayerState avState = AV_IDLE;

    float volume = 0.0;

    int32_t width = -1;
    int32_t height = -1;

    int32_t bufferType = -1;
    int32_t bufferValue = -1;

    uint8_t *bitRates;
    size_t size;

    int32_t interruptType = -1;
    int32_t interruptForce = -1;
    int32_t interruptHint = -1;
    switch (type) {
    case AV_INFO_TYPE_STATE_CHANGE:
        SAMPLE_LOGI("AVPlayerOnInfoType AV_INFO_TYPE_STATE_CHANGE");
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_STATE, &state);
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_STATE_CHANGE_REASON, &stateChangeReason);
        SAMPLE_LOGI(
            "OHAVPlayerOnInfoCallback AV_INFO_TYPE_STATE_CHANGE  state: %{public}d ,stateChangeReason: %{public}d",
            state, stateChangeReason);
        avState = static_cast<AVPlayerState>(state);
        switch (avState) {
        case AV_IDLE: // 成功调用reset接口后触发该状态机上报
            SAMPLE_LOGI("AVPlayerState  AV_IDLE");
            break;
        case AV_INITIALIZED: {
//            SAMPLE_LOGI("AVPlayerState  AV_INITIALIZED");
//            auto context = SampleManager::GetInstance();
//            ret = OH_AVPlayer_SetVideoSurface(player, context->nativeWindow_);
//            SAMPLE_LOGI("OH_AVPlayer_SetVideoSurface ret:%{public}d", ret);
            ret = OH_AVPlayer_Prepare(player); // 设置播放源后触发该状态上报
            if (ret != AV_ERR_OK) {
                // 处理异常
                SAMPLE_LOGI("player  %{public}s", "OH_AVPlayer_Prepare Err");
            }
        } break;
        case AV_PREPARED:
            SAMPLE_LOGI("AVPlayerState AV_PREPARED");
            ret = OH_AVPlayer_SetAudioEffectMode(player, EFFECT_NONE); // 设置音频音效模式
            SAMPLE_LOGI("OH_AVPlayer_SetAudioEffectMode ret:%{public}d", ret);
            ret = OH_AVPlayer_Play(player); // 调用播放接口开始播放
            SAMPLE_LOGI("OH_AVPlayer_Play ret:%{public}d", ret);
            break;
        case AV_PLAYING:
            SAMPLE_LOGI("AVPlayerState AV_PLAYING");
            break;
        case AV_PAUSED:
            SAMPLE_LOGI("AVPlayerState AV_PAUSED");
            break;
        case AV_STOPPED:
            SAMPLE_LOGI("AVPlayerState AV_STOPPED");
            break;
        case AV_COMPLETED:
            SAMPLE_LOGI("AVPlayerState AV_COMPLETED");
            SAMPLE_LOGI("AVPlayerState 播放完成");
            break;
        case AV_ERROR:
            SAMPLE_LOGI("AVPlayerState AV_ERROR");
            break;
        case AV_RELEASED:
            SAMPLE_LOGI("AVPlayerState AV_RELEASED");
            break;
        default:
            break;
        }
        break;
    case AV_INFO_TYPE_SEEKDONE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_SEEK_POSITION, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_SEEKDONE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_SPEEDDONE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_PLAYBACK_SPEED, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_SPEEDDONE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_BITRATEDONE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_BITRATE, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_BITRATEDONE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_EOS:
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_EOS");
        break;
    case AV_INFO_TYPE_POSITION_UPDATE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_CURRENT_POSITION, &value);
        // 以下SAMPLE_LOGI会频繁打印
        // SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_POSITION_UPDATE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_MESSAGE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_MESSAGE_TYPE, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_MESSAGE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_VOLUME_CHANGE:
        OH_AVFormat_GetFloatValue(infoBody, OH_PLAYER_VOLUME, &volume);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_VOLUME_CHANGE value: %{public}f", volume);
        break;
    case AV_INFO_TYPE_RESOLUTION_CHANGE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_VIDEO_WIDTH, &width);
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_VIDEO_HEIGHT, &height);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_RESOLUTION_CHANGE width: %{public}d, height: %{public}d",
                    width, height);
        break;
    case AV_INFO_TYPE_BUFFERING_UPDATE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_BUFFERING_TYPE, &bufferType);
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_BUFFERING_VALUE, &bufferValue);
        // 以下SAMPLE_LOGI会频繁打印
//        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_BUFFERING_UPDATE bufferType: %{public}d, bufferValue: %{public}d",
//            bufferType, bufferValue);
        break;
    case AV_INFO_TYPE_BITRATE_COLLECT:
        OH_AVFormat_GetBuffer(infoBody, OH_PLAYER_BITRATE_ARRAY, &bitRates, &size);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_BITRATE_COLLECT size: %{public}zu", size);
        for (size_t i = 0, cnt = size / sizeof(uint32_t); i < cnt; i++) {
            SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_BITRATE_COLLECT bitRates[%{public}zu]: %{public}u", i,
                        *(static_cast<uint32_t *>(static_cast<void *>(bitRates)) + i));
        }
        break;
        // 打断
    case AV_INFO_TYPE_INTERRUPT_EVENT:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_AUDIO_INTERRUPT_TYPE, &interruptType);
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_AUDIO_INTERRUPT_FORCE, &interruptForce);
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_AUDIO_INTERRUPT_HINT, &interruptHint);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_INTERRUPT_EVENT interruptType: %{public}d, "
                    "interruptForce: %{public}d, interruptHint: %{public}d",
                    interruptType, interruptForce, interruptHint);
        break;
    case AV_INFO_TYPE_DURATION_UPDATE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_DURATION, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_DURATION_UPDATE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_IS_LIVE_STREAM:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_IS_LIVE_STREAM, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_IS_LIVE_STREAM value: %{public}d", value);
        break;
    case AV_INFO_TYPE_TRACKCHANGE:
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_TRACKCHANGE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_TRACK_INFO_UPDATE:
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_TRACK_INFO_UPDATE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_SUBTITLE_UPDATE:
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_SUBTITLE_UPDATE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_AUDIO_OUTPUT_DEVICE_CHANGE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_AUDIO_DEVICE_CHANGE_REASON, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_AUDIO_OUTPUT_DEVICE_CHANGE value: %{public}d", value);
        break;
    default:
        break;
    }
}

// 状态回调函数
void OHAVPlayerOnInfoCallback_SEF(OH_AVPlayer *player, AVPlayerOnInfoType type, OH_AVFormat *infoBody, void *userData) {
    int32_t ret;
    int32_t value = -1;

    int32_t state = -1;
    int32_t stateChangeReason = -1;
    AVPlayerState avState = AV_IDLE;

    float volume = 0.0;

    int32_t width = -1;
    int32_t height = -1;

    int32_t bufferType = -1;
    int32_t bufferValue = -1;

    uint8_t *bitRates;
    size_t size;

    int32_t interruptType = -1;
    int32_t interruptForce = -1;
    int32_t interruptHint = -1;
    switch (type) {
    case AV_INFO_TYPE_STATE_CHANGE:
        SAMPLE_LOGI("AVPlayerOnInfoType AV_INFO_TYPE_STATE_CHANGE");
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_STATE, &state);
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_STATE_CHANGE_REASON, &stateChangeReason);
        SAMPLE_LOGI(
            "OHAVPlayerOnInfoCallback AV_INFO_TYPE_STATE_CHANGE  state: %{public}d ,stateChangeReason: %{public}d",
            state, stateChangeReason);
        avState = static_cast<AVPlayerState>(state);
        switch (avState) {
        case AV_IDLE: // 成功调用reset接口后触发该状态机上报
            SAMPLE_LOGI("AVPlayerState  AV_IDLE");
            break;
        case AV_INITIALIZED: {
//            SAMPLE_LOGI("AVPlayerState  AV_INITIALIZED");
//            auto context = SampleManager::GetInstance();
//            ret = OH_AVPlayer_SetVideoSurface(player, context->nativeWindow_);
//            SAMPLE_LOGI("OH_AVPlayer_SetVideoSurface ret:%{public}d", ret);
            ret = OH_AVPlayer_Prepare(player); // 设置播放源后触发该状态上报
            if (ret != AV_ERR_OK) {
                // 处理异常
                SAMPLE_LOGI("player  %{public}s", "OH_AVPlayer_Prepare Err");
            }
        } break;
        case AV_PREPARED:
            SAMPLE_LOGI("AVPlayerState AV_PREPARED");
            ret = OH_AVPlayer_SetAudioEffectMode(player, EFFECT_NONE); // 设置音频音效模式
            SAMPLE_LOGI("OH_AVPlayer_SetAudioEffectMode ret:%{public}d", ret);
            OH_AVPlayer_Pause(BGM_player);
            ret = OH_AVPlayer_Play(player); // 调用播放接口开始播放
            SAMPLE_LOGI("OH_AVPlayer_Play ret:%{public}d", ret);
            break;
        case AV_PLAYING:
            SAMPLE_LOGI("AVPlayerState AV_PLAYING");
            break;
        case AV_PAUSED:
            SAMPLE_LOGI("AVPlayerState AV_PAUSED");
            break;
        case AV_STOPPED:
            SAMPLE_LOGI("AVPlayerState AV_STOPPED");
            break;
        case AV_COMPLETED:
            SAMPLE_LOGI("AVPlayerState AV_COMPLETED");
            OH_AVPlayer_Play(BGM_player); 
            SAMPLE_LOGI("AVPlayerState 播放完成");
            break;
        case AV_ERROR:
            SAMPLE_LOGI("AVPlayerState AV_ERROR");
            break;
        case AV_RELEASED:
            SAMPLE_LOGI("AVPlayerState AV_RELEASED");
            break;
        default:
            break;
        }
        break;
    case AV_INFO_TYPE_SEEKDONE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_SEEK_POSITION, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_SEEKDONE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_SPEEDDONE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_PLAYBACK_SPEED, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_SPEEDDONE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_BITRATEDONE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_BITRATE, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_BITRATEDONE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_EOS:
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_EOS");
        break;
    case AV_INFO_TYPE_POSITION_UPDATE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_CURRENT_POSITION, &value);
        // 以下SAMPLE_LOGI会频繁打印
        // SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_POSITION_UPDATE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_MESSAGE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_MESSAGE_TYPE, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_MESSAGE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_VOLUME_CHANGE:
        OH_AVFormat_GetFloatValue(infoBody, OH_PLAYER_VOLUME, &volume);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_VOLUME_CHANGE value: %{public}f", volume);
        break;
    case AV_INFO_TYPE_RESOLUTION_CHANGE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_VIDEO_WIDTH, &width);
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_VIDEO_HEIGHT, &height);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_RESOLUTION_CHANGE width: %{public}d, height: %{public}d",
                    width, height);
        break;
    case AV_INFO_TYPE_BUFFERING_UPDATE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_BUFFERING_TYPE, &bufferType);
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_BUFFERING_VALUE, &bufferValue);
        // 以下SAMPLE_LOGI会频繁打印
//        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_BUFFERING_UPDATE bufferType: %{public}d, bufferValue: %{public}d",
//            bufferType, bufferValue);
        break;
    case AV_INFO_TYPE_BITRATE_COLLECT:
        OH_AVFormat_GetBuffer(infoBody, OH_PLAYER_BITRATE_ARRAY, &bitRates, &size);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_BITRATE_COLLECT size: %{public}zu", size);
        for (size_t i = 0, cnt = size / sizeof(uint32_t); i < cnt; i++) {
            SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_BITRATE_COLLECT bitRates[%{public}zu]: %{public}u", i,
                        *(static_cast<uint32_t *>(static_cast<void *>(bitRates)) + i));
        }
        break;
        // 打断
    case AV_INFO_TYPE_INTERRUPT_EVENT:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_AUDIO_INTERRUPT_TYPE, &interruptType);
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_AUDIO_INTERRUPT_FORCE, &interruptForce);
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_AUDIO_INTERRUPT_HINT, &interruptHint);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_INTERRUPT_EVENT interruptType: %{public}d, "
                    "interruptForce: %{public}d, interruptHint: %{public}d",
                    interruptType, interruptForce, interruptHint);
        break;
    case AV_INFO_TYPE_DURATION_UPDATE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_DURATION, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_DURATION_UPDATE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_IS_LIVE_STREAM:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_IS_LIVE_STREAM, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_IS_LIVE_STREAM value: %{public}d", value);
        break;
    case AV_INFO_TYPE_TRACKCHANGE:
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_TRACKCHANGE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_TRACK_INFO_UPDATE:
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_TRACK_INFO_UPDATE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_SUBTITLE_UPDATE:
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_SUBTITLE_UPDATE value: %{public}d", value);
        break;
    case AV_INFO_TYPE_AUDIO_OUTPUT_DEVICE_CHANGE:
        OH_AVFormat_GetIntValue(infoBody, OH_PLAYER_AUDIO_DEVICE_CHANGE_REASON, &value);
        SAMPLE_LOGI("OHAVPlayerOnInfoCallback AV_INFO_TYPE_AUDIO_OUTPUT_DEVICE_CHANGE value: %{public}d", value);
        break;
    default:
        break;
    }
}
// 异常回调函数
void OHAVPlayerOnErrorCallback(OH_AVPlayer *player, int32_t errorCode, const char *errorMsg, void *userData) {
    SAMPLE_LOGI("OHAVPlayerOnErrorCallback errorCode: %{public}d ,errorMsg: %{public}s", errorCode, errorMsg);
}

void is_sef_fLoop_player(bool p){
    OH_AVPlayer_SetLooping(SEF_player, p);
}
void is_bgm_fLoop_player(bool p){
     OH_AVPlayer_SetLooping(BGM_player, p);
}
void init_BGM_avplayer(RawFile *fp) {
    // 如果实例已存在，则释放实例
    if (BGM_player) {
        OH_AVPlayer_Release(BGM_player);
    }
    BGM_player = OH_AVPlayer_Create();

    // 设置回调，监听信息
    SAMPLE_LOGI("call OH_AVPlayer_SetPlayerOnInfoCallback");
    int32_t ret = OH_AVPlayer_SetOnInfoCallback(BGM_player, OHAVPlayerOnInfoCallback_BGM, nullptr);
    SAMPLE_LOGI("OH_AVPlayer_SetPlayerOnInfoCallback ret:%{public}d", ret);
    SAMPLE_LOGI("call OH_AVPlayer_SetPlayerOnErrorCallback");
    ret = OH_AVPlayer_SetOnErrorCallback(BGM_player, OHAVPlayerOnErrorCallback, nullptr);
    SAMPLE_LOGI("OH_AVPlayer_SetPlayerOnErrorCallback ret:%{public}d", ret);

    // 设置播放音频来源
    RawFileDescriptor descriptor;
    ret = OH_ResourceManager_GetRawFileDescriptor(fp, descriptor);
    SAMPLE_LOGI("OH_ResourceManager_GetRawFileDescriptor %{public}d", ret);
    ret = OH_AVPlayer_SetFDSource(BGM_player, descriptor.fd, descriptor.start, descriptor.length);
    SAMPLE_LOGI("OH_AVPlayer_SetFDSource ret:%{public}d", ret);


    OH_AVPlayer_SetLooping(BGM_player, true);
    // 设置音频流类型
    SAMPLE_LOGI("call %{public}s", "OH_AVPlayer_SetAudioRendererInfo");
    OH_AudioStream_Usage streamUsage = OH_AudioStream_Usage::AUDIOSTREAM_USAGE_MUSIC;
    ret = OH_AVPlayer_SetAudioRendererInfo(BGM_player, streamUsage);
    SAMPLE_LOGI("OH_AVPlayer_SetAudioRendererInfo ret:%{public}d", ret);
    // 设置音频流打断模式
    SAMPLE_LOGI("call OH_AVPlayer_SetAudioInterruptMode");
    OH_AudioInterrupt_Mode interruptMode = OH_AudioInterrupt_Mode::AUDIOSTREAM_INTERRUPT_MODE_INDEPENDENT;
    ret = OH_AVPlayer_SetAudioInterruptMode(BGM_player, interruptMode);
    SAMPLE_LOGI("OH_AVPlayer_SetAudioInterruptMode ret:%{public}d", ret);
    OH_AVPlayer_Pause(BGM_player);
}

void BGM_AVplayer(RawFile *fp) {
    int32_t ret = OH_AVPlayer_Reset(BGM_player);
    SAMPLE_LOGI("OH_AVPlayer_Reset %{public}d", ret);
    // 设置播放音频来源
    RawFileDescriptor descriptor;
    ret = OH_ResourceManager_GetRawFileDescriptor(fp, descriptor);
    SAMPLE_LOGI("OH_ResourceManager_GetRawFileDescriptor %{public}d", ret);
    ret = OH_AVPlayer_SetFDSource(BGM_player, descriptor.fd, descriptor.start, descriptor.length);
    SAMPLE_LOGI("OH_AVPlayer_SetFDSource ret:%{public}d", ret);

    // 准备播放
    ret = OH_AVPlayer_Prepare(BGM_player);
    SAMPLE_LOGI("OH_AVPlayer_Prepare ret:%{public}d", ret);
}

void init_SEF_avplayer(RawFile *fp) {
    // 如果实例已存在，则释放实例
    if (SEF_player) {
        OH_AVPlayer_Release(SEF_player);
    }
    SEF_player = OH_AVPlayer_Create();

    // 设置回调，监听信息
    SAMPLE_LOGI("call OH_AVPlayer_SetPlayerOnInfoCallback");
    int32_t ret = OH_AVPlayer_SetOnInfoCallback(SEF_player, OHAVPlayerOnInfoCallback_SEF, nullptr);
    SAMPLE_LOGI("OH_AVPlayer_SetPlayerOnInfoCallback ret:%{public}d", ret);
    SAMPLE_LOGI("call OH_AVPlayer_SetPlayerOnErrorCallback");
    ret = OH_AVPlayer_SetOnErrorCallback(SEF_player, OHAVPlayerOnErrorCallback, nullptr);
    SAMPLE_LOGI("OH_AVPlayer_SetPlayerOnErrorCallback ret:%{public}d", ret);

    // 设置播放音频来源
    RawFileDescriptor descriptor;
    ret = OH_ResourceManager_GetRawFileDescriptor(fp, descriptor);
    SAMPLE_LOGI("OH_ResourceManager_GetRawFileDescriptor %{public}d", ret);
    ret = OH_AVPlayer_SetFDSource(SEF_player, descriptor.fd, descriptor.start, descriptor.length);
    SAMPLE_LOGI("OH_AVPlayer_SetFDSource ret:%{public}d", ret);

    // 设置音频流类型
    SAMPLE_LOGI("call %{public}s", "OH_AVPlayer_SetAudioRendererInfo");
    OH_AudioStream_Usage streamUsage = OH_AudioStream_Usage::AUDIOSTREAM_USAGE_RINGTONE;
    ret = OH_AVPlayer_SetAudioRendererInfo(SEF_player, streamUsage);
    SAMPLE_LOGI("OH_AVPlayer_SetAudioRendererInfo ret:%{public}d", ret);
    // 设置音频流打断模式
    SAMPLE_LOGI("call OH_AVPlayer_SetAudioInterruptMode");
    OH_AudioInterrupt_Mode interruptMode = OH_AudioInterrupt_Mode::AUDIOSTREAM_INTERRUPT_MODE_INDEPENDENT;
    ret = OH_AVPlayer_SetAudioInterruptMode(SEF_player, interruptMode);
    SAMPLE_LOGI("OH_AVPlayer_SetAudioInterruptMode ret:%{public}d", ret);
    OH_AVPlayer_Pause(SEF_player);
}

void SEF_AVplayer(RawFile *fp) {
    int32_t ret = OH_AVPlayer_Reset(SEF_player);
    SAMPLE_LOGI("OH_AVPlayer_Reset %{public}d", ret);
    // 设置播放音频来源
    RawFileDescriptor descriptor;
    ret = OH_ResourceManager_GetRawFileDescriptor(fp, descriptor);
    SAMPLE_LOGI("OH_ResourceManager_GetRawFileDescriptor %{public}d", ret);
    ret = OH_AVPlayer_SetFDSource(SEF_player, descriptor.fd, descriptor.start, descriptor.length);
    SAMPLE_LOGI("OH_AVPlayer_SetFDSource ret:%{public}d", ret);

    // 准备播放
    ret = OH_AVPlayer_Prepare(SEF_player);
    SAMPLE_LOGI("OH_AVPlayer_Prepare ret:%{public}d", ret);
}
void BGM_Pause(){
    OH_AVPlayer_Pause(BGM_player);
}
void SEF_Pause(){
    OH_AVPlayer_Pause(SEF_player);
}
