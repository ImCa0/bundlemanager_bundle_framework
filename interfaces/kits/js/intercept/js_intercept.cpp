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
#ifndef JS_INTERCEPT_H
#define JS_INTERCEPT_H

#include "js_intercept.h"

#include <string>

#include "app_log_wrapper.h"
#include "bundle_mgr_interface.h"
#include "bundle_mgr_proxy.h"
#include "napi_data_wrapper.h"
#include "want.h"
namespace OHOS {
namespace AppExecFwk {
using namespace OHOS::AAFwk;

namespace {
constexpr int32_t NO_ERROR = 0;
constexpr int32_t PARAM_TYPE_ERROR = 1;
constexpr int32_t EXECUTE_ERROR = 2;

constexpr size_t ARGS_SIZE_ZERO = 0;
constexpr size_t ARGS_SIZE_ONE = 1;
constexpr size_t ARGS_SIZE_TWO = 2;
constexpr size_t ARGS_SIZE_THREE = 3;
constexpr size_t ARGS_SIZE_FOUR = 4;

constexpr int32_t NAPI_RETURN_ZERO = 0;
constexpr int32_t NAPI_RETURN_ONE = 1;

constexpr size_t ARGS_PARAM = 0;
constexpr size_t ARGS_PARAM = 1;
constexpr size_t ARGS_PARAM = 2;
constexpr size_t ARGS_PARAM = 3;
constexpr size_t ARGS_PARAM = 4;

constexpr int32_t PARSE_TYPE_STRING = 0;
constexpr int32_t PARSE_TYPE_WANT = 1;
constexpr int32_t PARSE_TYPE_OTHERS = -1;
}

DisposedStatus::DisposedStatus(napi_env napiEnv)
{
    env = napiEnv;
}

DisposedStatus::~DisposedStatus()
{
    if (callback) {
        napi_delete_reference(env, callback);
        callback = nullptr;
    }
    if (asyncWork) {
        napi_delete_async_work(env, asyncWork);
        asyncWork = nullptr;
    }
}

static OHOS::sptr<OHOS::AppExecFwk::IIntercept> GetInterceptProxy()
{
// TODO: 等待接口
    return nullptr;
}

static void ParseString(napi_env env, napi_value value, std::string& result)
{
    napi_valuetype valueType = napi_undefined;
    napi_typeof(env, value, &valueType);
    if (valueType != napi_string) {
        APP_LOGE("ParseString type mismatch!");
        return;
    }
    size_t size = 0;
    if (napi_get_value_string_utf8(env, value, nullptr, NAPI_RETURN_ZERO, &size) != napi_ok) {
        APP_LOGE("napi_get_value_string_utf8 error.");
        return;
    }
    result.reserve(size + 1);
    result.resize(size);
    if (napi_get_value_string_utf8(env, value, result.data(), (size + 1), &size) != napi_ok) {
        APP_LOGE("napi_get_value_string_utf8 error");
    }
}

static void ParseElementName(napi_env env, napi_value args, Want &want)
{
    APP_LOGD("begin to parse ElementName.");
    napi_valuetype valueType = napi_undefined;
    napi_typeof(env, args, &valueType);
    if (valueType != napi_object) {
        APP_LOGE("args not object type.");
        return;
    }
    napi_value prop = nullptr;
    napi_get_named_property(env, args, "bundleName", &prop);
    std::string bundleName;
    ParseString(env, prop, bundleName);

    prop = nullptr;
    napi_get_named_property(env, args, "moduleName", &prop);
    std::string moduleName;
    ParseString(env, prop, moduleName);

    prop = nullptr;
    napi_get_named_property(env, args, "abilityName", &prop);
    std::string abilityName;
    ParseString(env, prop, abilityName);

    APP_LOGD("ParseElementName, bundleName:%{public}s, moduleName: %{public}s, abilityName:%{public}s",
        bundleName.c_str(), moduleName.c_str(), abilityName.c_str());
    ElementName elementName("", bundleName, abilityName, moduleName);
    want.SetElement(elementName);
}

static napi_value WrapVoidToJS(napi_env env)
{
    napi_value result = nullptr;
    NAPI_CALL(env, napi_get_null(env, &result));
    return result;
}

static bool InnerGetDisposedStatus(napi_env, DisposedStatus *callbackInfo)
{
    auto interceptProxy = GetInterceptProxy();
    //TODO: 等待接口
    if (interceptProxy == nullptr) {
        APP_LOGE("interceptProxy is null.");
        return false;
    }
    return interceptProxy->GetDisposedStatus(callbackInfo->appId, &callbackInfo->want);
}

static bool InnerGetDisposedStatus(napi_env, const std::string& appId, Want& disposedWant)
{
    auto interceptProxy = GetInterceptProxy();
    //TODO: 等待接口
    if (interceptProxy == nullptr) {
        APP_LOGE("interceptProxy is null.");
        return false;
    }
    return interceptProxy->GetDisposedStatus(appId, disposedWant);
}

static bool InnerSetDisposedStatus(napi_env, DisposedStatus *callbackInfo)
{
    auto interceptProxy = GetInterceptProxy();
    //TODO: 等待接口
    if (interceptProxy == nullptr) {
        APP_LOGE("interceptProxy is null.");
        return false;
    }
    return interceptProxy->SetDisposedStatus(callbackInfo->appId, callbackInfo->want);
}

static bool InnerSetDisposedStatus(napi_env, const std::string& appId, Want& disposedWant)
{
    auto interceptProxy = GetInterceptProxy();
    //TODO: 等待接口
    if (interceptProxy == nullptr) {
        APP_LOGE("interceptProxy is null.");
        return false;
    }
    return interceptProxy->SetDisposedStatus(appId, disposedWant);
}

static bool InnerDeleteDisposedStatus(napi_env, const std::string& appId)
{
    auto interceptProxy = GetInterceptProxy();
    //TODO: 等待接口
    if (interceptProxy == nullptr) {
        APP_LOGE("interceptProxy is null.");
        return false;
    }
    return interceptProxy->DeleteDisposedStatus(appId);
}

static bool InnerDeleteDisposedStatus(napi_env, DisposedStatus* callbackInfo)
{
    auto interceptProxy = GetInterceptProxy();
    //TODO: 等待接口
    if (interceptProxy == nullptr) {
        APP_LOGE("interceptProxy is null.");
        return false;
    }
    return interceptProxy->DeleteDisposedStatus(callbackInfo->appId);
}

static void ConvertWantInfo(napi_env env, napi_value objWantInfo, const Want &want)
{
    ElementName elementName = want.GetElement();
    napi_value nbundleName;
    NAPI_CALL_RETURN_VOID(
        env, napi_create_string_utf8(env, elementName.GetBundleName().c_str(), NAPI_AUTO_LENGTH, &nbundleName));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objWantInfo, "bundleName", nbundleName));

    napi_value ndeviceId;
    NAPI_CALL_RETURN_VOID(
        env, napi_create_string_utf8(env, elementName.GetDeviceID().c_str(), NAPI_AUTO_LENGTH, &ndeviceId));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objWantInfo, "deviceId", ndeviceId));

    napi_value nabilityName;
    NAPI_CALL_RETURN_VOID(
        env, napi_create_string_utf8(env, elementName.GetAbilityName().c_str(), NAPI_AUTO_LENGTH, &nabilityName));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objWantInfo, "abilityName", nabilityName));

    napi_value naction;
    NAPI_CALL_RETURN_VOID(env, napi_create_string_utf8(env, want.GetAction().c_str(), NAPI_AUTO_LENGTH, &naction));
    NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objWantInfo, "action", naction));

    auto entities = want.GetEntities();
    napi_value nGetEntities;
    NAPI_CALL_RETURN_VOID(env, napi_create_array(env, &nGetEntities));
    if (entities.size() > 0) {
        size_t index = 0;
        for (const auto &item:entities) {
            napi_value objEntities;
            NAPI_CALL_RETURN_VOID(env, napi_create_string_utf8(env, item.c_str(), NAPI_AUTO_LENGTH, &objEntities));
            NAPI_CALL_RETURN_VOID(env, napi_set_element(env, nGetEntities, index, objEntities));
            index++;
        }
        NAPI_CALL_RETURN_VOID(env, napi_set_named_property(env, objWantInfo, "entities", nGetEntities));
    }
}

bool CheckArgumentCount(napi_env env, napi_callback_info info, size_t minArgc, size_t &argc, napi_value* argv)
{
    size_t maxArgc = argc;
    napi_value thisArg = nullptr;
    void *data = nullptr;
    NAPI_CALL(env, napi_get_cb_info(env, info, &argc, argv, &thisArg, &data));
    APP_LOGD("argc = [%{public}zu]", argc);
    if (argc > maxArgc || argc < minArgc) {
        return false;
    } else {
        return true;
    }
}

napi_value SetDisposedStatus(napi_env env, napi_callback_info info)
{
    APP_LOGI("begin to SetDisposedStatus");
    size_t minArgc = ARGS_SIZE_TWO;
    size_t argc = ARGS_SIZE_THREE, maxArgc = argc;
    napi_value argv[ARGS_SIZE_THREE] = {nullptr}; // 两个。但也可能是三个
    // napi_value thisArg = nullptr;
    // void *data = nullptr;
    // NAPI_CALL(env, napi_get_cb_info(env, info ,&argc, argv, &thisArg, &data));
    // if (argc > ARGS_SIZE_TWO) {
    //     APP_LOGE("param count invalid.");
    //     return WrapVoidToJS(env);
    // }
    DisposedStatus *asyncCallbackInfo = new (std::nothrow) DisposedStatus(env);
    if (asyncCallbackInfo == nullptr) {
        APP_LOGE("asyncCallbackInfo is null.");
        return WrapVoidToJS(env);
    }
    if (!CheckArgumentCount(env, info, minArgc, maxArgc, argv)) {
        APP_LOGE("param count invalid.");
        asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
    }
    std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};

    for (size_t i = 0; i < argc; ++i) {
        napi_valuetype valueType = napi_undefined;
        napi_typeof(env, argv[i], &valueType);
        if ((i == ARGS_SIZE_ONE) && (valueType == napi_string)) {
            ParseString(env, argv[i], asyncCallbackInfo->appId);
        } else if ((i == ARGS_SIZE_ONE) && (valueType == napi_object)) {
            ParseElementName(env, argv[i], asyncCallbackInfo->want);
        } else if ((i == ARGS_SIZE_TWO) && (valueType == napi_function)){
            NAPI_CALL(env, napi_create_reference(env, argv[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callback));
        } else {
            asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
        }
    }
    // if (argc < ARGS_SIZE_TWO) {
    //     APP_LOGE("param less than 2.");
    //     asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
    // }

    napi_value promise = nullptr;
    if (asyncCallbackInfo->callback == nullptr) {
        NAPI_CALL(env, napi_create_promise(env, &asyncCallbackInfo->deferred, &promise));
    } else {
        NAPI_CALL(env, napi_get_undefined(env, &promise));
    }
    napi_value resource = nullptr;
    NAPI_CALL(env, napi_create_string_utf8(env, "SetDisposedStatus", NAPI_AUTO_LENGTH, &resource));
    NAPI_CALL(env, napi_create_async_work(
        env, nullptr, resource,
        [](napi_env env, void *data) {
            DisposedStatus *asyncCallbackInfo = (DisposedStatus *)data;
            if (asyncCallbackInfo->errCode == NO_ERROR) {
                asyncCallbackInfo->result = InnerSetDisposedStatus(env, asyncCallbackInfo->appId,
                    asyncCallbackInfo->want);
            }
        },
        [](napi_env env, napi_status status, void *data) {
            DisposedStatus *asyncCallbackInfo = (DisposedStatus *)data;
            std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};
            if (asyncCallbackInfo->errCode == NO_ERROR && !asyncCallbackInfo->result) {
                asyncCallbackInfo->errCode = EXECUTE_ERROR;
            }
            napi_value result[1] = {0};
            if (asyncCallbackInfo->errCode != NO_ERROR) {
                NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, static_cast<uint32_t>(asyncCallbackInfo->errCode),
                    &result[0]));
                NAPI_CALL_RETURN_VOID(env, napi_create_string_utf8(env, "type mismatch",
                    NAPI_AUTO_LENGTH, &result[1]));
            }
            if (asyncCallbackInfo->deferred) {
                if (asyncCallbackInfo->errCode == NO_ERROR) {
                    NAPI_CALL_RETURN_VOID(env, napi_get_undefined(env, &result[0]));
                    NAPI_CALL_RETURN_VOID(env, napi_resolve_deferred(env, asyncCallbackInfo->deferred, result[0]));
                } else {
                    NAPI_CALL_RETURN_VOID(env, napi_reject_deferred(env, asyncCallbackInfo->deferred, result[0]));
                }        
            } else {
                napi_value callback = nullptr;
                napi_value placeHolder = nullptr;
                NAPI_CALL_RETURN_VOID(env, napi_get_reference_value(env, asyncCallbackInfo->callback, &callback));
                NAPI_CALL_RETURN_VOID(env, napi_call_function(env, nullptr, callback,
                    sizeof(result) / sizeof(result[0]), result, &placeHolder));
            }
        },
        (void*)asyncCallbackInfo, &asyncCallbackInfo->asyncWork));
    NAPI_CALL(env, napi_queue_async_work(env, asyncCallbackInfo->asyncWork));
    callbackPtr.release();
    APP_LOGI("call SetDisposedStatus done.");
    return promise;
}

napi_value SetDisposedStatusWithTplt(napi_env env, napi_callback_info info) {
    APP_LOGI("begin to SetDisposedStatus");
    size_t minArgc = ARGS_SIZE_TWO;
    size_t argc = ARGS_SIZE_THREE, &maxArgc = argc;
    napi_value argv[ARGS_SIZE_THREE] = {nullptr};
    DisposedStatus *asyncCallbackInfo = new (std::nothrow) DisposedStatus(env);
    if (asyncCallbackInfo == nullptr) {
        APP_LOGE("asyncCallbackInfo is null.");
        return WrapVoidToJS(env);
    }
    if (!CheckArgumentCount(env, info, minArgc, maxArgc, argv)) {
        APP_LOGE("param count invalid.");
        asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
    }
    for (size_t i = 0; i < argc; ++i) {
        napi_valuetype valueType = napi_undefined;
        napi_typeof(env, argv[i], &valueType);
        if ((i == ARGS_SIZE_ONE) && (valueType == napi_string)) {
            ParseString(env, argv[i], asyncCallbackInfo->appId);
        } else if ((i == ARGS_SIZE_ONE) && (valueType == napi_object)) {
            ParseElementName(env, argv[i], asyncCallbackInfo->want);
        } else if ((i == ARGS_SIZE_TWO) && (valueType == napi_function)){
            NAPI_CALL(env, napi_create_reference(env, argv[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callback));
        } else {
            asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
        }
    }
    NapiDataWrapper<DisposedStatus> tplt(env, asyncCallbackInfo, PARAM_ONE);
    return tplt.CallNativeMethod("SetDisposedStatus", InnerSetDisposedStatus, PARSE_TYPE_OTHERS, nullptr);
}

napi_value DeleteDisposedStatus(napi_env env, napi_callback_info info)
{
    APP_LOGI("begin to DeleteDisposedStatus.");
    size_t minArgc = ARGS_SIZE_ONE;
    size_t argc = ARGS_SIZE_TWO, &maxArgc = argc;
    napi_value argv[ARGS_SIZE_TWO] = {nullptr};
    // CheckArgumentCount(env, argc, argv);
    // napi_value thisArg = nullptr;
    // void *data = nullptr;
    // NAPI_CALL(env, napi_get_cb_info(env, info, &argc, argv, &thisArg, &data));
    // APP_LOGD("argc = [%{public}zu]", argc);
    DisposedStatus *asyncCallbackInfo = new (std::nothrow) DisposedStatus(env);
    if (asyncCallbackInfo == nullptr) {
        APP_LOGE("asyncCallbackInfo is null.");
        return WrapVoidToJS(env);
    }
    if (!CheckArgumentCount(env, info, minArgc, maxArgc, argv)) {
        APP_LOGE("param count invalid.");
        asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
    }
    std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};
    
    for (size_t i = 0; i < argc; ++i) {
        napi_valuetype valueType = napi_undefined;
        napi_typeof(env, argv[i], &valueType);
        if ((i == ARGS_SIZE_ZERO) && (valueType == napi_string)) {
            ParseString(env, argv[i], asyncCallbackInfo->appId);
        } else if ((i == ARGS_SIZE_ONE) && (valueType == napi_function)) {
            NAPI_CALL(env, napi_create_reference(env, argv[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callback));
        } else {
            asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
        }
    }
    // if (argc == ARGS_SIZE_ZERO) {
    //     APP_LOGE("param is zero");
    //     asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
    // }
    napi_value promise = nullptr;
    if (asyncCallbackInfo->callback == nullptr) {
        NAPI_CALL(env, napi_create_promise(env, &asyncCallbackInfo->deferred, &promise));
    } else {
        NAPI_CALL(env, napi_get_undefined(env, &promise));
    }
    napi_value resource = nullptr;
    NAPI_CALL(env, napi_create_string_utf8(env, "DeleteDisposedStatus", NAPI_AUTO_LENGTH, &resource));
    NAPI_CALL(env, napi_create_async_work(
        env, nullptr, resource,
        [](napi_env env, void* data) {
            DisposedStatus *asyncCallbackInfo = (DisposedStatus *)data;
            if (asyncCallbackInfo->errCode == NO_ERROR) {
                asyncCallbackInfo->result = InnerDeleteDisposedStatus(env, asyncCallbackInfo->appId);
            }
        },
        [](napi_env env, napi_status status, void *data) {
            DisposedStatus *asyncCallbackInfo = (DisposedStatus *)data;
            std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};
            if (asyncCallbackInfo->errCode == NO_ERROR && !asyncCallbackInfo->result) {
                asyncCallbackInfo->errCode = EXECUTE_ERROR;
            }
            napi_value result[1] = {0};
            if (asyncCallbackInfo->errCode != NO_ERROR) {
                NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, static_cast<uint32_t>(asyncCallbackInfo->errCode),
                    &result[0]));
            }
            if (asyncCallbackInfo->deferred) {
                if (asyncCallbackInfo->errCode == NO_ERROR) {
                    NAPI_CALL_RETURN_VOID(env, napi_get_undefined(env, &result[0]));
                    NAPI_CALL_RETURN_VOID(env, napi_resolve_deferred(env, asyncCallbackInfo->deferred, result[0]));
                }
            } else {
                napi_value callback = nullptr;
                napi_value placeHolder = nullptr;
                NAPI_CALL_RETURN_VOID(env, napi_get_reference_value(env, asyncCallbackInfo->callback, &callback));
                NAPI_CALL_RETURN_VOID(env, napi_call_function(env, nullptr, callback,
                    sizeof(result) / sizeof(result[0]), result, &placeHolder));
            }
        },
        (void*)asyncCallbackInfo, &asyncCallbackInfo->asyncWork));
    NAPI_CALL(env, napi_queue_async_work(env, asyncCallbackInfo->asyncWork));
    callbackPtr.release();
    APP_LOGI("call DeleteDisposedStatus done.");
    return promise;    
}

napi_value DeleteDisposedStatusWithTplt(napi_env env, napi_callback_info info)
{
    APP_LOGI("begin to DeleteDisposedStatus.");
    size_t minArgc = ARGS_SIZE_ONE;
    size_t argc = ARGS_SIZE_TWO, &maxArgc = argc;
    napi_value argv[ARGS_SIZE_TWO] = {nullptr};
    // CheckArgumentCount(env, argc, argv);
    // napi_value thisArg = nullptr;
    // void *data = nullptr;
    // NAPI_CALL(env, napi_get_cb_info(env, info, &argc, argv, &thisArg, &data));
    // APP_LOGD("argc = [%{public}zu]", argc);
    DisposedStatus *asyncCallbackInfo = new (std::nothrow) DisposedStatus(env);
    if (asyncCallbackInfo == nullptr) {
        APP_LOGE("asyncCallbackInfo is null.");
        return WrapVoidToJS(env);
    }
    if (!CheckArgumentCount(env, info, minArgc, maxArgc, argv)) {
        APP_LOGE("param count invalid.");
        asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
    }
    std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};
    
    for (size_t i = 0; i < argc; ++i) {
        napi_valuetype valueType = napi_undefined;
        napi_typeof(env, argv[i], &valueType);
        if ((i == ARGS_SIZE_ZERO) && (valueType == napi_string)) {
            ParseString(env, argv[i], asyncCallbackInfo->appId);
        } else if ((i == ARGS_SIZE_ONE) && (valueType == napi_function)) {
            NAPI_CALL(env, napi_create_reference(env, argv[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callback));
        } else {
            asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
        }
    }
    NapiDataWrapper<DisposedStatus> tplt(env, asyncCallbackInfo, PARAM_ONE);
    return tplt.CallNativeMethod("DeleteDisposedStatus", InnerDeleteDisposedStatus, PARSE_TYPE_OTHERS, nullptr);
}

napi_value GetDisposedStatus(napi_env env, napi_callback_info info)
{
    APP_LOGD("NAPI GetDisposedStatus called");
    size_t minArgc = ARGS_SIZE_ONE;
    size_t argc = ARGS_SIZE_TWO, &maxArgc = argc;
    napi_value argv[ARGS_SIZE_TWO] = {nullptr};
    // napi_value thisArg = nullptr;
    // void *data = nullptr;
    // NAPI_CALL(env, napi_get_cb_info(env, info, &argc, argv, &thisArg, &data));
    // APP_LOGD("argc = [%{public}zu]", argc);
    DisposedStatus *asyncCallbackInfo = new (std::nothrow) DisposedStatus(env);
    if (asyncCallbackInfo == nullptr) {
        APP_LOGE("asyncCallbackInfo is null.");
        return WrapVoidToJS(env);
    }
    if (!CheckArgumentCount(env, info, minArgc, maxArgc, argv)) {
        APP_LOGE("param count invalid.");
        asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
    }
    std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};
    for (size_t i = 0; i < argc; i++) {
        napi_valuetype valueType = napi_undefined;
        napi_typeof(env, argv[1], &valueType);
        if ((i == ARGS_SIZE_ZERO) && (valueType == napi_string)) {
            ParseString(env, argv[i], asyncCallbackInfo->appId);
        } else if ((i == ARGS_SIZE_ONE) && (valueType == napi_function)) {
            NAPI_CALL(env, napi_create_reference(env, argv[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callback));
        } else {
            asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
        }
    }
    napi_value promise = nullptr;
    if (asyncCallbackInfo->callback == nullptr) {
        NAPI_CALL(env, napi_create_promise(env, &asyncCallbackInfo->deferred, &promise));
    } else {
        NAPI_CALL(env, napi_get_undefined(env, &promise));
    }
    napi_value resource = nullptr;
    NAPI_CALL(env, napi_create_string_utf8(env, "GetDisposedStatus", NAPI_AUTO_LENGTH, &resource));
    NAPI_CALL(env, napi_create_async_work(
        env, nullptr, resource,
        [](napi_env env, void *data) {
            DisposedStatus *asyncCallbackInfo = (DisposedStatus *)data;
            if (asyncCallbackInfo->errCode == NO_ERROR) {
                asyncCallbackInfo->result = InnerGetDisposedStatus(env, asyncCallbackInfo->appId,
                    asyncCallbackInfo->want);
            }
        },
        [](napi_env env, napi_status status, void *data) {
            DisposedStatus *asyncCallbackInfo = (DisposedStatus *) data;
            std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};
            napi_value result[2] = {0};
            if (asyncCallbackInfo->errCode != NO_ERROR) {
                NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, static_cast<uint32_t>(asyncCallbackInfo->errCode),
                    &result[0]));
                NAPI_CALL_RETURN_VOID(env, napi_create_string_utf8(env, "failed to get disposed data",
                    NAPI_AUTO_LENGTH, &result[1]));
            } else {
                if (asyncCallbackInfo->result) {
                    NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, 0, &result[0]));
                    NAPI_CALL_RETURN_VOID(env, napi_create_object(env, &result[1]));
                    ConvertWantInfo(env, result[1], asyncCallbackInfo->want);
                } else {
                    NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, EXECUTE_ERROR, &result[0]));
                    NAPI_CALL_RETURN_VOID(env, napi_get_undefined(env, &result[1]));
                }
            }
            if (asyncCallbackInfo->deferred) {
                if (asyncCallbackInfo->result) {
                    NAPI_CALL_RETURN_VOID(env, napi_resolve_deferred(env, asyncCallbackInfo->deferred, result[1]));
                } else {
                    NAPI_CALL_RETURN_VOID(env, napi_reject_deferred(env, asyncCallbackInfo->deferred, result[0]));
                }
            } else {
                napi_value callback = nullptr;
                napi_value placeHolder = nullptr;
                NAPI_CALL_RETURN_VOID(env, napi_get_reference_value(env, asyncCallbackInfo->callback, &callback));
                NAPI_CALL_RETURN_VOID(env, napi_call_function(env, nullptr, callback,
                    sizeof(result) / sizeof(result[0]), result, &placeHolder));
            }
        },
        (void *)asyncCallbackInfo, &asyncCallbackInfo->asyncWork));
    NAPI_CALL(env, napi_queue_async_work(env, asyncCallbackInfo->asyncWork));
    callbackPtr.release();
    APP_LOGI("call GetDisposedStatus done.");
    return promise;
}

napi_value GetDisposedStatusWithTplt(napi_env env, napi_callback_info info)
{
    APP_LOGD("NAPI GetDisposedStatus called");
    size_t minArgc = ARGS_SIZE_ONE;
    size_t argc = ARGS_SIZE_TWO, &maxArgc = argc;
    napi_value argv[ARGS_SIZE_TWO] = {nullptr};
    DisposedStatus *asyncCallbackInfo = new (std::nothrow) DisposedStatus(env);
    if (asyncCallbackInfo == nullptr) {
        APP_LOGE("asyncCallbackInfo is null.");
        return WrapVoidToJS(env);
    }
    if (!CheckArgumentCount(env, info, minArgc, maxArgc, argv)) {
        APP_LOGE("param count invalid.");
        asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
    }
    std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};
    for (size_t i = 0; i < argc; i++) {
        napi_valuetype valueType = napi_undefined;
        napi_typeof(env, argv[1], &valueType);
        if ((i == ARGS_SIZE_ZERO) && (valueType == napi_string)) {
            ParseString(env, argv[i], asyncCallbackInfo->appId);
        } else if ((i == ARGS_SIZE_ONE) && (valueType == napi_function)) {
            NAPI_CALL(env, napi_create_reference(env, argv[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callback));
        } else {
            asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
        }
    }
    NapiDataWrapper<DisposedStatus> tplt(env, asyncCallbackInfo, PARAM_ONE);
    return tplt.CallNativeMethod("GetDisposedStatus", InnerGetDisposedStatus, PARSE_TYPE_WANT, nullptr);
}
}
}
#endif