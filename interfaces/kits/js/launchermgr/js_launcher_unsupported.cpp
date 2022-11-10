/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include <pthread.h>
#include <cstdio>
#include <cstring>
#include <unistd.h>

#include "app_log_wrapper.h"

#include "hilog_wrapper.h"
#include "js_runtime_utils.h"
#include "napi/native_api.h"
#include "napi/native_node_api.h"

using namespace OHOS::AbilityRuntime;
namespace OHOS {
namespace AppExecFwk {
namespace {
constexpr int32_t UNSUPPORTED_FEATURE_ERRCODE = 801;
const std::string UNSUPPORTED_FEATURE_MESSAGE = "unsupported BundleManagerService feature";
constexpr int32_t INDEX_ONE = 1;
constexpr int32_t INDEX_TWO = 2;
constexpr int32_t ARGS_SIZE_ONE = 1;
constexpr int32_t ARGS_SIZE_TWO = 2;
constexpr int32_t ARGS_SIZE_THREE = 3;
}

class JsLauncherUnsupported {
public:
    JsLauncherUnsupported() = default;
    ~JsLauncherUnsupported() = default;

    static void Finalizer(NativeEngine *engine, void *data, void *hint);
    static NativeValue* JSGetLauncherAbilityInfos(NativeEngine *engine, NativeCallbackInfo *info);
    static NativeValue* JSGetShortcutInfos(NativeEngine *engine, NativeCallbackInfo *info);
    static NativeValue* JSLauncherServiceOn(NativeEngine *engine, NativeCallbackInfo *info);
    static NativeValue* JSLauncherServiceOff(NativeEngine *engine, NativeCallbackInfo *info);
    static NativeValue* JSGetAllLauncherAbilityInfos(NativeEngine *engine, NativeCallbackInfo *info);
private:
    NativeValue* OnJSGetLauncherAbilityInfos(NativeEngine &engine, const NativeCallbackInfo &info);
    NativeValue* OnJSGetShortcutInfos(NativeEngine &engine, const NativeCallbackInfo &info);
    NativeValue* OnJSLauncherServiceOn(NativeEngine &engine, const NativeCallbackInfo &info);
    NativeValue* OnJSLauncherServiceOff(NativeEngine &engine, const NativeCallbackInfo &info);
    NativeValue* OnJSGetAllLauncherAbilityInfos(NativeEngine &engine, const NativeCallbackInfo &info);
};

void JsLauncherUnsupported::Finalizer(NativeEngine *engine, void *data, void *hint)
{
    APP_LOGI("JsLauncherUnsupported::Finalizer is called");
    std::unique_ptr<JsLauncherUnsupported>(static_cast<JsLauncherUnsupported*>(data));
}

NativeValue* JsLauncherUnsupportedInit(NativeEngine *engine, NativeValue *exports)
{
    APP_LOGE("JsLauncherUnsupportedInit is called");
    if (engine == nullptr || exports == nullptr) {
        APP_LOGE("Invalid input parameters");
        return nullptr;
    }

    NativeObject *object = ConvertNativeValueTo<NativeObject>(exports);
    if (object == nullptr) {
        APP_LOGE("object is nullptr");
        return nullptr;
    }

    std::unique_ptr<JsLauncherUnsupported> jsLauncherUnsupported = std::make_unique<JsLauncherUnsupported>();
    object->SetNativePointer(jsLauncherUnsupported.release(), JsLauncherUnsupported::Finalizer, nullptr);

    const char *moduleName = "JsLauncherUnsupported";
    BindNativeFunction(*engine, *object, "getLauncherAbilityInfos", moduleName,
        JsLauncherUnsupported::JSGetLauncherAbilityInfos);
    BindNativeFunction(*engine, *object, "getShortcutInfos", moduleName, JsLauncherUnsupported::JSGetShortcutInfos);
    BindNativeFunction(*engine, *object, "on", moduleName, JsLauncherUnsupported::JSLauncherServiceOn);
    BindNativeFunction(*engine, *object, "off", moduleName, JsLauncherUnsupported::JSLauncherServiceOff);
    BindNativeFunction(*engine, *object, "getAllLauncherAbilityInfos", moduleName,
        JsLauncherUnsupported::JSGetAllLauncherAbilityInfos);

    return exports;
}

NativeValue* JsLauncherUnsupported::JSGetLauncherAbilityInfos(NativeEngine *engine, NativeCallbackInfo *info)
{
    JsLauncherUnsupported *me = CheckParamsAndGetThis<JsLauncherUnsupported>(engine, info);
    return (me != nullptr) ? me->OnJSGetLauncherAbilityInfos(*engine, *info) : nullptr;
}

NativeValue* JsLauncherUnsupported::OnJSGetLauncherAbilityInfos(NativeEngine &engine, const NativeCallbackInfo &info)
{
    APP_LOGD("%{public}s is called", __FUNCTION__);
    if (info.argc < ARGS_SIZE_TWO || info.argc > ARGS_SIZE_THREE) {
        APP_LOGE("wrong number of arguments.");
        return engine.CreateUndefined();
    }
    AsyncTask::CompleteCallback complete = [] (NativeEngine &engine, AsyncTask &task, int32_t status) {
        task.Reject(engine, CreateJsError(engine, UNSUPPORTED_FEATURE_ERRCODE, UNSUPPORTED_FEATURE_MESSAGE));
    };
    NativeValue *lastParam = (info.argc < ARGS_SIZE_THREE) ? nullptr : info.argv[INDEX_TWO];
    NativeValue *result = nullptr;
    AsyncTask::Schedule("JsDefaultAppUnsupported::OnJSGetLauncherAbilityInfos",
        engine, CreateAsyncTaskWithLastParam(engine, lastParam, nullptr, std::move(complete), &result));
    return result;
}

NativeValue* JsLauncherUnsupported::JSGetShortcutInfos(NativeEngine *engine, NativeCallbackInfo *info)
{
    JsLauncherUnsupported *me = CheckParamsAndGetThis<JsLauncherUnsupported>(engine, info);
    return (me != nullptr) ? me->OnJSGetShortcutInfos(*engine, *info) : nullptr;
}

NativeValue* JsLauncherUnsupported::OnJSGetShortcutInfos(NativeEngine &engine, const NativeCallbackInfo &info)
{
    APP_LOGD("%{public}s is called", __FUNCTION__);
    if (info.argc < ARGS_SIZE_ONE || info.argc > ARGS_SIZE_TWO) {
        APP_LOGE("wrong number of arguments.");
        return engine.CreateUndefined();
    }
    AsyncTask::CompleteCallback complete = [] (NativeEngine &engine, AsyncTask &task, int32_t status) {
        task.Reject(engine, CreateJsError(engine, UNSUPPORTED_FEATURE_ERRCODE, UNSUPPORTED_FEATURE_MESSAGE));
    };
    NativeValue *lastParam = (info.argc < ARGS_SIZE_TWO) ? nullptr : info.argv[INDEX_ONE];
    NativeValue *result = nullptr;
    AsyncTask::Schedule("JsDefaultAppUnsupported::OnJSGetShortcutInfos",
        engine, CreateAsyncTaskWithLastParam(engine, lastParam, nullptr, std::move(complete), &result));
    return result;
}

NativeValue* JsLauncherUnsupported::JSLauncherServiceOn(NativeEngine *engine, NativeCallbackInfo *info)
{
    JsLauncherUnsupported *me = CheckParamsAndGetThis<JsLauncherUnsupported>(engine, info);
    return (me != nullptr) ? me->OnJSLauncherServiceOn(*engine, *info) : nullptr;
}

NativeValue* JsLauncherUnsupported::OnJSLauncherServiceOn(NativeEngine &engine, const NativeCallbackInfo &info)
{
    APP_LOGD("%{public}s is called", __FUNCTION__);
    if (info.argc < ARGS_SIZE_TWO || info.argc > ARGS_SIZE_THREE) {
        APP_LOGE("wrong number of arguments.");
        return engine.CreateUndefined();
    }
    AsyncTask::CompleteCallback complete = [] (NativeEngine &engine, AsyncTask &task, int32_t status) {
        task.Reject(engine, CreateJsError(engine, UNSUPPORTED_FEATURE_ERRCODE, UNSUPPORTED_FEATURE_MESSAGE));
    };
    NativeValue *lastParam = (info.argc < ARGS_SIZE_THREE) ? nullptr : info.argv[INDEX_TWO];
    NativeValue *result = nullptr;
    AsyncTask::Schedule("JsDefaultAppUnsupported::OnJSLauncherServiceOn",
        engine, CreateAsyncTaskWithLastParam(engine, lastParam, nullptr, std::move(complete), &result));
    return result;
}

NativeValue* JsLauncherUnsupported::JSLauncherServiceOff(NativeEngine *engine, NativeCallbackInfo *info)
{
    JsLauncherUnsupported *me = CheckParamsAndGetThis<JsLauncherUnsupported>(engine, info);
    return (me != nullptr) ? me->OnJSLauncherServiceOff(*engine, *info) : nullptr;
}

NativeValue* JsLauncherUnsupported::OnJSLauncherServiceOff(NativeEngine &engine, const NativeCallbackInfo &info)
{
    APP_LOGD("%{public}s is called", __FUNCTION__);
    if (info.argc < ARGS_SIZE_ONE || info.argc > ARGS_SIZE_TWO) {
        APP_LOGE("wrong number of arguments.");
        return engine.CreateUndefined();
    }
    AsyncTask::CompleteCallback complete = [] (NativeEngine &engine, AsyncTask &task, int32_t status) {
        task.Reject(engine, CreateJsError(engine, UNSUPPORTED_FEATURE_ERRCODE, UNSUPPORTED_FEATURE_MESSAGE));
    };
    NativeValue *lastParam = (info.argc < ARGS_SIZE_TWO) ? nullptr : info.argv[INDEX_ONE];
    NativeValue *result = nullptr;
    AsyncTask::Schedule("JsDefaultAppUnsupported::OnJSLauncherServiceOff",
        engine, CreateAsyncTaskWithLastParam(engine, lastParam, nullptr, std::move(complete), &result));
    return result;
}

NativeValue* JsLauncherUnsupported::JSGetAllLauncherAbilityInfos(NativeEngine *engine, NativeCallbackInfo *info)
{
    JsLauncherUnsupported *me = CheckParamsAndGetThis<JsLauncherUnsupported>(engine, info);
    return (me != nullptr) ? me->OnJSGetAllLauncherAbilityInfos(*engine, *info) : nullptr;
}

NativeValue* JsLauncherUnsupported::OnJSGetAllLauncherAbilityInfos(NativeEngine &engine, const NativeCallbackInfo &info)
{
    APP_LOGD("%{public}s is called", __FUNCTION__);
    if (info.argc < ARGS_SIZE_ONE || info.argc > ARGS_SIZE_TWO) {
        APP_LOGE("wrong number of arguments.");
        return engine.CreateUndefined();
    }
    AsyncTask::CompleteCallback complete = [] (NativeEngine &engine, AsyncTask &task, int32_t status) {
        task.Reject(engine, CreateJsError(engine, UNSUPPORTED_FEATURE_ERRCODE, UNSUPPORTED_FEATURE_MESSAGE));
    };
    NativeValue *lastParam = (info.argc < ARGS_SIZE_TWO) ? nullptr : info.argv[INDEX_ONE];
    NativeValue *result = nullptr;
    AsyncTask::Schedule("JsDefaultAppUnsupported::OnJSGetAllLauncherAbilityInfos",
        engine, CreateAsyncTaskWithLastParam(engine, lastParam, nullptr, std::move(complete), &result));
    return result;
}

static napi_value LauncherServiceExport(napi_env env, napi_value exports)
{
    static napi_property_descriptor launcherDesc[] = {};

    NAPI_CALL(env, napi_define_properties(env, exports, sizeof(launcherDesc) / sizeof(launcherDesc[0]), launcherDesc));
    return reinterpret_cast<napi_value>(JsLauncherUnsupportedInit(reinterpret_cast<NativeEngine*>(env),
        reinterpret_cast<NativeValue*>(exports)));
}

static napi_module launcherServiceModule = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = LauncherServiceExport,
    .nm_modname = "bundle.innerBundleManager",
    .nm_priv = ((void*)0),
    .reserved = { 0 },
};

extern "C" __attribute__((constructor)) void LauncherServiceRegister()
{
    napi_module_register(&launcherServiceModule);
}
} // AppExecFwk
} // OHOS