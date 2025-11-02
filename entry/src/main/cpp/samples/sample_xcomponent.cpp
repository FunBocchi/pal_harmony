/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#include "sample_xcomponent.h"
#include "common/log_common.h"
#include "input.h"
#include "main_test.h"
#include "rawfile/raw_file.h"
#include "rawfile/raw_file_manager.h"
#include "video.h"
#include <bits/alltypes.h>
#include <native_drawing/drawing_font_collection.h>
#include <native_drawing/drawing_text_typography.h>
#include <thread>
#include <uv.h>
uint32_t *tmp_face_buf;
#include <uv.h>
// uv_mutex_t counter_mutex;
bool isshow = true;
int window_width, window_height;
char pathBuf[1024] = {0};
size_t pathLength;
NativeResourceManager *mNativeResMgr;
static void OnSurfaceCreatedCB(OH_NativeXComponent *component, void *window) {
    SAMPLE_LOGI("OnSurfaceCreatedCB");
    if ((component == nullptr) || (window == nullptr)) {
        SAMPLE_LOGE("OnSurfaceCreatedCB: component or window is null");
        return;
    }
    char idStr[OH_XCOMPONENT_ID_LEN_MAX + 1] = {'\0'};
    uint64_t idSize = OH_XCOMPONENT_ID_LEN_MAX + 1;
    if (OH_NativeXComponent_GetXComponentId(component, idStr, &idSize) != OH_NATIVEXCOMPONENT_RESULT_SUCCESS) {
        SAMPLE_LOGE("OnSurfaceCreatedCB: Unable to get XComponent id");
        return;
    }
    std::string id(idStr);
    auto render = SampleXComponent::GetInstance(id);
    OHNativeWindow *nativeWindow = static_cast<OHNativeWindow *>(window);
    render->SetNativeWindow(nativeWindow);

    uint64_t width;
    uint64_t height;
    int32_t xSize = OH_NativeXComponent_GetXComponentSize(component, window, &width, &height);
    if ((xSize == OH_NATIVEXCOMPONENT_RESULT_SUCCESS) && (render != nullptr)) {
        render->SetHeight(height);
        render->SetWidth(width);
        SAMPLE_LOGI("xComponent width = %{public}lu, height = %{public}llu", width, height);
        tmp_face_buf = (uint32_t *)malloc(width * height * sizeof(uint32_t));
        uint32_t *t = tmp_face_buf;

        for (int i = 0; i < width * height; i++) {
            *t++ = 0xff00ff00;
        }
    }
}

static void OnSurfaceDestroyedCB(OH_NativeXComponent *component, void *window) {
    SAMPLE_LOGI("OnSurfaceDestroyedCB");
    if ((component == nullptr) || (window == nullptr)) {
        SAMPLE_LOGE("OnSurfaceDestroyedCB: component or window is null");
        return;
    }
    char idStr[OH_XCOMPONENT_ID_LEN_MAX + 1] = {'\0'};
    uint64_t idSize = OH_XCOMPONENT_ID_LEN_MAX + 1;
    if (OH_NativeXComponent_GetXComponentId(component, idStr, &idSize) != OH_NATIVEXCOMPONENT_RESULT_SUCCESS) {
        SAMPLE_LOGE("OnSurfaceDestroyedCB: Unable to get XComponent id");
        return;
    }
    std::string id(idStr);
    SampleXComponent::Release(id);
}
// Surface尺寸变化回调（需在类内声明为静态或全局函数）
static void OnSurfaceChangedCB(OH_NativeXComponent *component, void *window) {

    SAMPLE_LOGI("OnSurfaceChangedCB");
    if ((component == nullptr) || (window == nullptr)) {
        SAMPLE_LOGE("OnSurfaceCreatedCB: component or window is null");
        return;
    }
    char idStr[OH_XCOMPONENT_ID_LEN_MAX + 1] = {'\0'};
    uint64_t idSize = OH_XCOMPONENT_ID_LEN_MAX + 1;
    if (OH_NativeXComponent_GetXComponentId(component, idStr, &idSize) != OH_NATIVEXCOMPONENT_RESULT_SUCCESS) {
        SAMPLE_LOGE("OnSurfaceCreatedCB: Unable to get XComponent id");
        return;
    }
    std::string id(idStr);
    auto render = SampleXComponent::GetInstance(id);
    OHNativeWindow *nativeWindow = static_cast<OHNativeWindow *>(window);
    render->SetNativeWindow(nativeWindow);

    uint64_t width;
    uint64_t height;
    int32_t xSize = OH_NativeXComponent_GetXComponentSize(component, window, &width, &height);
    if ((xSize == OH_NATIVEXCOMPONENT_RESULT_SUCCESS) && (render != nullptr)) {
        render->SetHeight(height);
        render->SetWidth(width);
        SAMPLE_LOGI("OnSurfaceCreatedCB xComponent width = %{public}lu, height = %{public}llu", width, height);
        tmp_face_buf = (uint32_t *)malloc(width * height * sizeof(uint32_t));
        uint32_t *t = tmp_face_buf;

        for (int i = 0; i < width * height; i++) {
            *t++ = 0xff00ff00;
        }
    }
}
// Start display_sync_napi_frame_rate_setting_and_subscription_function_registration]
static void TestCallback(OH_NativeXComponent *component, uint64_t timestamp, uint64_t targetTimestamp) {
    SAMPLE_LOGI("test callback timestamp = %{public}llu, targetTimestamp = %{public}llu", timestamp, targetTimestamp);
    if (component == nullptr) {
        SAMPLE_LOGE("TestCallback: component is null");
        return;
    }

    char idStr[OH_XCOMPONENT_ID_LEN_MAX + 1] = {'\0'};
    uint64_t idSize = OH_XCOMPONENT_ID_LEN_MAX + 1;
    if (OH_NativeXComponent_GetXComponentId(component, idStr, &idSize) != OH_NATIVEXCOMPONENT_RESULT_SUCCESS) {
        SAMPLE_LOGE("TestCallback: Unable to get XComponent id");
        return;
    }

    std::string id(idStr);
    auto render = SampleXComponent::GetInstance(id);
    OHNativeWindow *nativeWindow = render->GetNativeWindow();
    uint64_t width;
    uint64_t height;

    int32_t xSize = OH_NativeXComponent_GetXComponentSize(component, nativeWindow, &width, &height);
    if ((xSize == OH_NATIVEXCOMPONENT_RESULT_SUCCESS) && (render != nullptr)) {
        while (true) {
            if (isshow) {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        tall_main();
        uv_mutex_lock(&counter_mutex);
        render->Prepare();
        render->Create();
        render->DisPlay();
        render->Destroy();
        isshow = false;
        uv_mutex_unlock(&counter_mutex);
    }
}
// End display_sync_napi_frame_rate_setting_and_subscription_function_registration]

static std::unordered_map<std::string, SampleXComponent *> g_instance;

void SampleXComponent::SetWidth(uint64_t width) { width_ = width; }

void SampleXComponent::SetHeight(uint64_t height) { height_ = height; }

void SampleXComponent::SetNativeWindow(OHNativeWindow *nativeWindow) { nativeWindow_ = nativeWindow; }

OHNativeWindow *SampleXComponent::GetNativeWindow() { return nativeWindow_; }

void SampleXComponent::Prepare() {
    if (nativeWindow_ == nullptr) {
        SAMPLE_LOGE("nativeWindow_ is nullptr");
        return;
    }
    int ret = OH_NativeWindow_NativeWindowRequestBuffer(nativeWindow_, &buffer_, &fenceFd_);
    SAMPLE_LOGI("request buffer ret = %{public}d", ret);
    bufferHandle_ = OH_NativeWindow_GetBufferHandleFromNative(buffer_);
    mappedAddr_ = static_cast<uint32_t *>(
        mmap(bufferHandle_->virAddr, bufferHandle_->size, PROT_READ | PROT_WRITE, MAP_SHARED, bufferHandle_->fd, 0));
    if (mappedAddr_ == MAP_FAILED) {
        SAMPLE_LOGE("mmap failed");
    }
}
// 将图像缓存输出到屏幕
void SampleXComponent::DisPlay() {
    uint32_t *pixel = static_cast<uint32_t *>(mappedAddr_);
    if (pixel == nullptr) {
        SAMPLE_LOGE("pixel is null");
        return;
    }

    uint32_t *tmp = tmp_face_buf;
//    for (uint32_t y = 0; y < height_; y++) {
//        for (uint32_t x = 0; x < width_; x++) {
//            *pixel++ = *tmp++;
//        }
//    }
    for (uint32_t y = 0; y < height_; y++) {
        for (uint32_t x = 0; x < bufferHandle_->stride / 4; x++) {
            pixel[x + y * bufferHandle_->stride / 4] = tmp[x + y * width_];
            
        }
    }


    Region region{nullptr, 0};
    OH_NativeWindow_NativeWindowFlushBuffer(nativeWindow_, buffer_, fenceFd_, region);
    int result = munmap(mappedAddr_, bufferHandle_->size);
    if (result == -1) {
        SAMPLE_LOGE("munmap failed!");
    }
}

void SampleXComponent::Create() {
    uint32_t width = static_cast<uint32_t>(bufferHandle_->stride / 4);
    cBitmap_ = OH_Drawing_BitmapCreate();
    OH_Drawing_BitmapFormat cFormat{COLOR_FORMAT_RGBA_8888, ALPHA_FORMAT_OPAQUE};

    OH_Drawing_BitmapBuild(cBitmap_, width, height_, &cFormat);

    cCanvas_ = OH_Drawing_CanvasCreate();
    OH_Drawing_CanvasBind(cCanvas_, cBitmap_);
    OH_Drawing_CanvasClear(cCanvas_, OH_Drawing_ColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
}


// [Start display_sync_napi_register]
napi_value SampleXComponent::NapiRegister(napi_env env, napi_callback_info info) {
    // [StartExclude display_sync_napi_register]

    SAMPLE_LOGI("NapiRegister");
    if ((env == nullptr) || (info == nullptr)) {
        SAMPLE_LOGE("NapiRegister: env or info is null");
        return nullptr;
    }

    napi_value thisArg;
    if (napi_get_cb_info(env, info, nullptr, nullptr, &thisArg, nullptr) != napi_ok) {
        SAMPLE_LOGE("NapiRegister: napi_get_cb_info fail");
        return nullptr;
    }

    napi_value exportInstance;
    if (napi_get_named_property(env, thisArg, OH_NATIVE_XCOMPONENT_OBJ, &exportInstance) != napi_ok) {
        SAMPLE_LOGE("NapiRegister: napi_get_named_property fail");
        return nullptr;
    }

    OH_NativeXComponent *nativeXComponent = nullptr;
    if (napi_unwrap(env, exportInstance, reinterpret_cast<void **>(&nativeXComponent)) != napi_ok) {
        SAMPLE_LOGE("NapiRegister: napi_unwrap fail");
        return nullptr;
    }

    char idStr[OH_XCOMPONENT_ID_LEN_MAX + 1] = {'\0'};
    uint64_t idSize = OH_XCOMPONENT_ID_LEN_MAX + 1;
    if (OH_NativeXComponent_GetXComponentId(nativeXComponent, idStr, &idSize) != OH_NATIVEXCOMPONENT_RESULT_SUCCESS) {
        SAMPLE_LOGE("NapiRegister: Unable to get XComponent id");
        return nullptr;
    }

    // 通过接口获取资源文件
    size_t argc = 2;
    napi_value argv[2] = {nullptr};

    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    napi_valuetype valueType;
    napi_typeof(env, argv[0], &valueType);
    // 从主界面获取文件资源
    mNativeResMgr = OH_ResourceManager_InitNativeResourceManager(env, argv[0]);

    // 解析沙箱路径（argv）
//    char pathBuf[1024] = {0};
//    size_t pathLength;
    napi_get_value_string_utf8(env, argv[1], pathBuf, sizeof(pathBuf), &pathLength);
//    test_write_file(1);

    SAMPLE_LOGI("RegisterID = %{public}s", idStr);
    std::string id(idStr);
    SampleXComponent *render = SampleXComponent().GetInstance(id);
    if (render != nullptr) {
        if (id == "xcomponentId_30") {
            OH_NativeXComponent_ExpectedRateRange range = {30, 30, 30};
            OH_NativeXComponent_SetExpectedFrameRateRange(nativeXComponent, &range);
        }
//        init_32(SampleXComponent::GetWidth(), SampleXComponent::GetHeight());

        // [EndExclude display_sync_napi_register]
        render->RegisterOnFrameCallback(nativeXComponent);
//        init_8(320, 200);
//        init_8(320, 200);
//        init_8(render->GetWidth(), render->GetHeight());
        window_width = render->GetWidth();
        window_height = render->GetHeight();
        SAMPLE_LOGI("init_main()   开始！");
        init_main();

        // [StartExclude display_sync_napi_register]
    }
    return nullptr;
    // [EndExclude display_sync_napi_register]
}

// [Start display_sync_napi_register]
napi_value SampleXComponent::input(napi_env env, napi_callback_info info) {
    // [StartExclude display_sync_napi_register]

    // 通过接口获取资源文件
    size_t argc = 2;
    napi_value args[2] = {nullptr};

    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);

    napi_valuetype valuetype0;
    napi_typeof(env, args[0], &valuetype0);

    napi_valuetype valuetype1;
    napi_typeof(env, args[1], &valuetype1);

    int value0;
    napi_get_value_int32(env, args[0], &value0);

    bool  value1;
    napi_get_value_bool(env, args[1], &value1);
    // 传递给输入函数
    input_(value0, value1);

    return nullptr;
    // [EndExclude display_sync_napi_register]
}
// [End display_sync_napi_register]

// [Start display_sync_napi_unregister]
napi_value SampleXComponent::NapiUnregister(napi_env env, napi_callback_info info) {
    // [StartExclude display_sync_napi_unregister]
    SAMPLE_LOGI("NapiUnregister");
    if ((env == nullptr) || (info == nullptr)) {
        SAMPLE_LOGE("NapiUnregister: env or info is null");
        return nullptr;
    }

    napi_value thisArg;
    if (napi_get_cb_info(env, info, nullptr, nullptr, &thisArg, nullptr) != napi_ok) {
        SAMPLE_LOGE("NapiUnregister: napi_get_cb_info fail");
        return nullptr;
    }

    napi_value exportInstance;
    if (napi_get_named_property(env, thisArg, OH_NATIVE_XCOMPONENT_OBJ, &exportInstance) != napi_ok) {
        SAMPLE_LOGE("NapiUnregister: napi_get_named_property fail");
        return nullptr;
    }

    OH_NativeXComponent *nativeXComponent = nullptr;
    if (napi_unwrap(env, exportInstance, reinterpret_cast<void **>(&nativeXComponent)) != napi_ok) {
        SAMPLE_LOGE("NapiUnregister: napi_unwrap fail");
        return nullptr;
    }

    char idStr[OH_XCOMPONENT_ID_LEN_MAX + 1] = {'\0'};
    uint64_t idSize = OH_XCOMPONENT_ID_LEN_MAX + 1;
    if (OH_NativeXComponent_GetXComponentId(nativeXComponent, idStr, &idSize) != OH_NATIVEXCOMPONENT_RESULT_SUCCESS) {
        SAMPLE_LOGE("NapiUnregister: Unable to get XComponent id");
        return nullptr;
    }
    SAMPLE_LOGI("ID = %{public}s", idStr);
    std::string id(idStr);
    SampleXComponent *render = SampleXComponent().GetInstance(id);
    if (render != nullptr) {
        // [EndExclude display_sync_napi_unregister]
        OH_NativeXComponent_UnregisterOnFrameCallback(nativeXComponent);
        // [StartExclude display_sync_napi_unregister]
        SAMPLE_LOGI("NapiUnregister executed");
    } else {
        SAMPLE_LOGE("render is nullptr");
    }
    return nullptr;
    // [EndExclude display_sync_napi_unregister]
}
// [End display_sync_napi_unregister]

SampleXComponent::~SampleXComponent() {
    OH_Drawing_CanvasDestroy(cCanvas_);
    cCanvas_ = nullptr;
    OH_Drawing_BitmapDestroy(cBitmap_);
    cBitmap_ = nullptr;

    buffer_ = nullptr;
    bufferHandle_ = nullptr;
    nativeWindow_ = nullptr;
    mappedAddr_ = nullptr;
}

void SampleXComponent::Destroy() {
    OH_Drawing_CanvasDestroy(cCanvas_);
    cCanvas_ = nullptr;
    OH_Drawing_BitmapDestroy(cBitmap_);
    cBitmap_ = nullptr;
}

void SampleXComponent::Release(std::string &id) {
    SampleXComponent *render = SampleXComponent::GetInstance(id);
    if (render != nullptr) {
        delete render;
        render = nullptr;
        g_instance.erase(g_instance.find(id));
    }
}

void SampleXComponent::Export(napi_env env, napi_value exports) {

    if ((env == nullptr) || (exports == nullptr)) {
        SAMPLE_LOGE("Export: env or exports is null");
        return;
    }
    napi_property_descriptor desc[] = {
        {"register", nullptr, SampleXComponent::NapiRegister, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"input", nullptr, SampleXComponent::input, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"unregister", nullptr, SampleXComponent::NapiUnregister, nullptr, nullptr, nullptr, napi_default, nullptr}};
    napi_define_properties(env, exports, sizeof(desc) / sizeof(desc[0]), desc);
    if (napi_define_properties(env, exports, sizeof(desc) / sizeof(desc[0]), desc) != napi_ok) {
        SAMPLE_LOGE("Export: napi_define_properties failed");
    }
}

void SampleXComponent::RegisterCallback(OH_NativeXComponent *nativeXComponent) {
    SAMPLE_LOGI("register callback");
    renderCallback_.OnSurfaceCreated = OnSurfaceCreatedCB;
    renderCallback_.OnSurfaceDestroyed = OnSurfaceDestroyedCB;
    renderCallback_.OnSurfaceChanged = OnSurfaceChangedCB; // 新增注册
    renderCallback_.DispatchTouchEvent = nullptr;
//    renderCallback_.OnSurfaceChanged = nullptr;
    OH_NativeXComponent_RegisterCallback(nativeXComponent, &renderCallback_);
}


// [Start display_sync_register_on_frame_callback]
void SampleXComponent::RegisterOnFrameCallback(OH_NativeXComponent *nativeXComponent) {
    SAMPLE_LOGI("register onFrameCallback");
    OH_NativeXComponent_RegisterOnFrameCallback(nativeXComponent, TestCallback);
}
// [End display_sync_register_on_frame_callback]

SampleXComponent *SampleXComponent::GetInstance(std::string &id) {

    if (g_instance.find(id) == g_instance.end()) {
        SampleXComponent *render = new SampleXComponent(id);
        g_instance[id] = render;
        return render;
    } else {
        return g_instance[id];
    }
}