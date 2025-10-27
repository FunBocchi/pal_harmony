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
#include "common/log_common.h"
#include "main_test.h"
#include "napi/native_api.h"
#include "plugin/plugin_manager.h"
#include "util.h"

#undef LOG_DOMIN
#undef LOG_TAG
#define LOG_DOMIN 0X0000
#define LOG_TAG "NAPI_INIT"

#include "napi/native_api.h"
#include <thread>
#include <uv.h>
int t = 0;
uv_mutex_t counter_mutex;
typedef struct CallbackContext {
    napi_env env = nullptr;
    napi_ref callbackRef = nullptr;
    int progress = 0;
} CallbackContext;
void start_main(CallbackContext *context) {
    PAL_Init_01();
//    int i = 0;
//    while (true) {
//        SAMPLE_LOGI("计数器1：%{public}d  %{public}d ", i++,SDL_GetTicks());
//        uv_mutex_lock(&counter_mutex);
//        t += 5;
//        uv_mutex_unlock(&counter_mutex);
//
//        std::this_thread::sleep_for(std::chrono::seconds(10));
//        
//    }
};

static napi_value startGame(napi_env env, napi_callback_info info) {
    auto asyncContext = new CallbackContext();
    asyncContext->env = env;
    std::thread downloadThread(start_main, asyncContext);
    downloadThread.detach();
    return nullptr;
}


EXTERN_C_START
static napi_value Init(napi_env env, napi_value exports) {
    uv_mutex_init(&counter_mutex);
    napi_property_descriptor desc[] = {
        {"startGame", nullptr, startGame, nullptr, nullptr, nullptr, napi_default, nullptr},
    };
    napi_define_properties(env, exports, sizeof(desc) / sizeof(desc[0]), desc);
    PluginManager::GetInstance()->Export(env, exports);
    return exports;
}
EXTERN_C_END

static napi_module demoModule = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = Init,
    .nm_modname = "entry",
    .nm_priv = ((void *)0),
    .reserved = {0},
};

extern "C" __attribute__((constructor)) void RegisterEntryModule(void) { napi_module_register(&demoModule); }
