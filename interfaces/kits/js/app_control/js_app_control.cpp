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
#include "js_app_control.h"

#include <string>

#include "app_log_wrapper.h"
#include "app_control_interface.h"
#include "bundle_mgr_proxy.h"
#include "bundle_mgr_interface.h"
#include "bundle_mgr_proxy.h"
#include "../common/common_parse_func.h"
#include "ipc_skeleton.h"
#include "../common/napi_arg.h"

#ifdef USING_FUNC_TEMPLATE
#include "napi_data_wrapper.h"
#endif

#include "iservice_registry.h"
#include "system_ability_definition.h"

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
}

static OHOS::sptr<OHOS::AppExecFwk::IAppControlMgr> GetAppControlProxy()
{
    auto systemAbilityManager = OHOS::SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
    if (systemAbilityManager == nullptr) {
        APP_LOGE("systemAbilityManager is null.");
        return nullptr;        
    }
    auto bundleMgrSa = systemAbilityManager->GetSystemAbility(OHOS::BUNDLE_MGR_SERVICE_SYS_ABILITY_ID);
    if (bundleMgrSa == nullptr) {
        APP_LOGE("bundleMgrSa is null.");
        return nullptr;
    }
    auto bundleMgr = OHOS::iface_cast<IBundleMgr>(bundleMgrSa);
    if (bundleMgr == nullptr) {
        APP_LOGE("iface_cast failed.");
        return nullptr;
    }
    auto appControlProxy = bundleMgr->GetAppControlProxy();
    if (appControlProxy == nullptr) {
        APP_LOGE("GetAppControlProxy failed.");
        return nullptr;
    }
    return appControlProxy;
}

static napi_value WrapVoidToJS(napi_env env)
{
    napi_value result = nullptr;
    NAPI_CALL(env, napi_get_null(env, &result));
    return result;
}

static bool InnerGetDisposedStatus(napi_env, const std::string& appId, Want& disposedWant)
{
    auto AppControlProxy = GetAppControlProxy();
    if (AppControlProxy == nullptr) {
        APP_LOGE("AppControlProxy is null.");
        return false;
    }
    return AppControlProxy->GetDisposedStatus(appId, disposedWant);
}

static bool InnerSetDisposedStatus(napi_env, const std::string& appId, Want& disposedWant)
{
    auto AppControlProxy = GetAppControlProxy();
    if (AppControlProxy == nullptr) {
        APP_LOGE("AppControlProxy is null.");
        return false;
    }
    return AppControlProxy->SetDisposedStatus(appId, disposedWant);
}

static bool InnerDeleteDisposedStatus(napi_env, const std::string& appId)
{
    auto AppControlProxy = GetAppControlProxy();
    if (AppControlProxy == nullptr) {
        APP_LOGE("AppControlProxy is null.");
        return false;
    }
    return AppControlProxy->DeleteDisposedStatus(appId);
}

void SetDisposedStatusExec(napi_env env, void *data) {
    DisposedStatus *asyncCallbackInfo = (DisposedStatus *)data;
    APP_LOGI("SetDisposedStatus init sucess!==>16");
    if (asyncCallbackInfo->err == NO_ERROR) {
        asyncCallbackInfo->ret = InnerSetDisposedStatus(env, asyncCallbackInfo->appId,
            asyncCallbackInfo->want);
    }
    APP_LOGI("SetDisposedStatus init sucess!==>17");
    return;
}

void SetDisposedStatusComplete(napi_env env, napi_status status, void *data) {
    DisposedStatus *asyncCallbackInfo = (DisposedStatus *)data;
    APP_LOGI("SetDisposedStatus init sucess!==>18");
    std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};
    if (asyncCallbackInfo->err == NO_ERROR && !asyncCallbackInfo->ret) {
        asyncCallbackInfo->err = EXECUTE_ERROR;
    }
    APP_LOGI("SetDisposedStatus init sucess!==>19");
    napi_value result[1] = {0};
    if (asyncCallbackInfo->err != NO_ERROR) {
        NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, static_cast<uint32_t>(asyncCallbackInfo->err),
            &result[0]));
    }
    APP_LOGI("SetDisposedStatus init sucess!==>20");
    if (asyncCallbackInfo->deferred) {
        if (asyncCallbackInfo->err == NO_ERROR) {
            NAPI_CALL_RETURN_VOID(env, napi_get_undefined(env, &result[0]));
            NAPI_CALL_RETURN_VOID(env, napi_resolve_deferred(env, asyncCallbackInfo->deferred, result[0]));
        } else {
            NAPI_CALL_RETURN_VOID(env, napi_reject_deferred(env, asyncCallbackInfo->deferred, result[0]));
        }
        APP_LOGI("SetDisposedStatus init sucess!==>21");
        
    } else {
        napi_value callback = nullptr;
        napi_value placeHolder = nullptr;
        NAPI_CALL_RETURN_VOID(env, napi_get_reference_value(env, asyncCallbackInfo->callback, &callback));
        APP_LOGI("SetDisposedStatus init sucess!==>22");

        NAPI_CALL_RETURN_VOID(env, napi_call_function(env, nullptr, callback,
            sizeof(result) / sizeof(result[0]), result, &placeHolder));
        APP_LOGI("SetDisposedStatus init sucess!==>23");

    }    
}

napi_value SetDisposedStatus(napi_env env, napi_callback_info info)
{
    APP_LOGI("begin to SetDisposedStatus");
    NapiArg args(env, info);
    APP_LOGI("SetDisposedStatus napi_args sucess!");

    DisposedStatus *asyncCallbackInfo = new (std::nothrow) DisposedStatus(env);
    if (asyncCallbackInfo == nullptr) {
        APP_LOGE("asyncCallbackInfo is null.");
        return WrapVoidToJS(env);
    }
    if (!args.Init(ARGS_SIZE_TWO, ARGS_SIZE_THREE)) {
        APP_LOGE("Napi func init failed");
        asyncCallbackInfo->err = PARAM_TYPE_ERROR;
    }
    APP_LOGI("SetDisposedStatus init sucess!");

    std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};

    for (size_t i = 0; i < args.GetArgc(); ++i) {
        APP_LOGI("SetDisposedStatus init sucess!==>1");
        napi_valuetype valueType = napi_undefined;
        APP_LOGI("SetDisposedStatus init sucess!==>2");
        napi_typeof(env, args.GetArgv(i), &valueType);
        APP_LOGI("SetDisposedStatus init sucess!==>3");
        if ((i == ARGS_SIZE_ZERO) && (valueType == napi_string)) {
            APP_LOGI("SetDisposedStatus init sucess!==>4");
            ParseString(env, args.GetArgv(i), asyncCallbackInfo->appId);
            APP_LOGI("SetDisposedStatus init sucess!==>5");
        } else if ((i == ARGS_SIZE_ONE) && (valueType == napi_object)) {
            APP_LOGI("SetDisposedStatus init sucess!==>6");
            ParseElementName(env, args.GetArgv(i), asyncCallbackInfo->want);
            APP_LOGI("SetDisposedStatus init sucess!==>7");
        } else if ((i == ARGS_SIZE_TWO) && (valueType == napi_function)){
            APP_LOGI("SetDisposedStatus init sucess!==>8");
            NAPI_CALL(env, napi_create_reference(env, args.GetArgv(i), NAPI_RETURN_ONE, &asyncCallbackInfo->callback));
            APP_LOGI("SetDisposedStatus init sucess!==>9");
        } else {
            APP_LOGI("SetDisposedStatus init sucess!==>10");
            asyncCallbackInfo->err = PARAM_TYPE_ERROR;
        }
        APP_LOGI("SetDisposedStatus init sucess!==>11");
    }
    APP_LOGI("SetDisposedStatus check arg type success!");

    napi_value promise = nullptr;
    APP_LOGI("SetDisposedStatus init sucess!==>12");
    if (asyncCallbackInfo->callback == nullptr) {
        APP_LOGI("SetDisposedStatus init sucess!==>13");
        NAPI_CALL(env, napi_create_promise(env, &asyncCallbackInfo->deferred, &promise));
    } else {
        APP_LOGI("SetDisposedStatus init sucess!==>14");
        NAPI_CALL(env, napi_get_undefined(env, &promise));
    }
    napi_value resource = nullptr;
    APP_LOGI("SetDisposedStatus before napi_call!");

    NAPI_CALL(env, napi_create_string_utf8(env, "SetDisposedStatus", NAPI_AUTO_LENGTH, &resource));
    APP_LOGI("SetDisposedStatus init sucess!==>15");
    NAPI_CALL(env, napi_create_async_work(
        env, nullptr, resource, SetDisposedStatusExec,
        SetDisposedStatusComplete, (void*)asyncCallbackInfo,
        &asyncCallbackInfo->asyncWork));
    NAPI_CALL(env, napi_queue_async_work(env, asyncCallbackInfo->asyncWork));
    callbackPtr.release();
    APP_LOGI("call SetDisposedStatus done.");
    return promise;
}

void DeleteDisposedStatusExec(napi_env env, void *data)
{
    DisposedStatus *asyncCallbackInfo = (DisposedStatus *)data;
    if (asyncCallbackInfo->err == NO_ERROR) {
        asyncCallbackInfo->ret = InnerDeleteDisposedStatus(env, asyncCallbackInfo->appId);
    }   
}

void DeleteDisposedStatusComplete(napi_env env, napi_status, void *data)
{
    DisposedStatus *asyncCallbackInfo = (DisposedStatus *)data;
    std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};
    if (asyncCallbackInfo->err == NO_ERROR && !asyncCallbackInfo->ret) {
        asyncCallbackInfo->err = EXECUTE_ERROR;
    }
    napi_value result[1] = {0};
    if (asyncCallbackInfo->err != NO_ERROR) {
        NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, static_cast<uint32_t>(asyncCallbackInfo->err),
            &result[0]));
    }
    if (asyncCallbackInfo->deferred) {
        if (asyncCallbackInfo->err == NO_ERROR) {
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
}

napi_value DeleteDisposedStatus(napi_env env, napi_callback_info info)
{
    APP_LOGI("begin to DeleteDisposedStatus.");
    NapiArg args(env, info);
    DisposedStatus *asyncCallbackInfo = new (std::nothrow) DisposedStatus(env);
    if (asyncCallbackInfo == nullptr) {
        APP_LOGE("asyncCallbackInfo is null.");
        return WrapVoidToJS(env);
    }
    if (!args.Init(ARGS_SIZE_ONE, ARGS_SIZE_TWO)) {
        APP_LOGE("param count invalid.");
        asyncCallbackInfo->err = PARAM_TYPE_ERROR;
    }
    std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};
    
    for (size_t i = 0; i < args.GetArgc(); ++i) {
        napi_valuetype valueType = napi_undefined;
        napi_typeof(env, args[i], &valueType);
        if ((i == ARGS_SIZE_ZERO) && (valueType == napi_string)) {
            ParseString(env, args[i], asyncCallbackInfo->appId);
        } else if ((i == ARGS_SIZE_ONE) && (valueType == napi_function)) {
            NAPI_CALL(env, napi_create_reference(env, args[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callback));
        } else {
            asyncCallbackInfo->err = PARAM_TYPE_ERROR;
        }
    }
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
        DeleteDisposedStatusExec, DeleteDisposedStatusComplete,
        (void*)asyncCallbackInfo, &asyncCallbackInfo->asyncWork));
    NAPI_CALL(env, napi_queue_async_work(env, asyncCallbackInfo->asyncWork));
    callbackPtr.release();
    APP_LOGI("call DeleteDisposedStatus done.");
    return promise;    
}

void GetDisposedStatusExec(napi_env env, void *data)
{
    DisposedStatus *asyncCallbackInfo = (DisposedStatus *)data;
    if (asyncCallbackInfo->err == NO_ERROR) {
        asyncCallbackInfo->ret = InnerGetDisposedStatus(env, asyncCallbackInfo->appId,
            asyncCallbackInfo->want);
    }
}

void GetDisposedStatusComplete(napi_env env, napi_status status, void *data)
{
    DisposedStatus *asyncCallbackInfo = (DisposedStatus *) data;
    std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};
    napi_value result[2] = {0};
    if (asyncCallbackInfo->err != NO_ERROR) {
        NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, static_cast<uint32_t>(asyncCallbackInfo->err),
            &result[0]));
        NAPI_CALL_RETURN_VOID(env, napi_create_string_utf8(env, "failed to get disposed data",
            NAPI_AUTO_LENGTH, &result[1]));
    } else {
        if (asyncCallbackInfo->ret) {
            NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, 0, &result[0]));
            NAPI_CALL_RETURN_VOID(env, napi_create_object(env, &result[1]));
            ConvertWantInfo(env, result[1], asyncCallbackInfo->want);
        } else {
            NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, EXECUTE_ERROR, &result[0]));
            NAPI_CALL_RETURN_VOID(env, napi_get_undefined(env, &result[1]));
        }
    }
    if (asyncCallbackInfo->deferred) {
        if (asyncCallbackInfo->ret) {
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
}

napi_value GetDisposedStatus(napi_env env, napi_callback_info info)
{
    APP_LOGD("NAPI GetDisposedStatus called");
    NapiArg args(env, info);
    DisposedStatus *asyncCallbackInfo = new (std::nothrow) DisposedStatus(env);
    if (asyncCallbackInfo == nullptr) {
        APP_LOGE("asyncCallbackInfo is null.");
        return WrapVoidToJS(env);
    }
    if (!args.Init(ARGS_SIZE_ONE, ARGS_SIZE_TWO)) {
        APP_LOGE("param count invalid.");
        asyncCallbackInfo->err = PARAM_TYPE_ERROR;
    }
    std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};
    for (size_t i = 0; i < args.GetArgc(); i++) {
        napi_valuetype valueType = napi_undefined;
        napi_typeof(env, args[1], &valueType);
        if ((i == ARGS_SIZE_ZERO) && (valueType == napi_string)) {
            ParseString(env, args[i], asyncCallbackInfo->appId);
        } else if ((i == ARGS_SIZE_ONE) && (valueType == napi_function)) {
            NAPI_CALL(env, napi_create_reference(env, args[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callback));
        } else {
            asyncCallbackInfo->err = PARAM_TYPE_ERROR;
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
        GetDisposedStatusExec, GetDisposedStatusComplete,
        (void *)asyncCallbackInfo, &asyncCallbackInfo->asyncWork));
    NAPI_CALL(env, napi_queue_async_work(env, asyncCallbackInfo->asyncWork));
    callbackPtr.release();
    APP_LOGI("call GetDisposedStatus done.");
    return promise;
}
#ifdef USING_FUNC_TEMPLATE
static bool InnerGetDisposedStatus(napi_env, DisposedStatus *callbackInfo)
{
    auto AppControlProxy = GetAppControlProxy();
    if (AppControlProxy == nullptr) {
        APP_LOGE("AppControlProxy is null.");
        return false;
    }
    return AppControlProxy->GetDisposedStatus(callbackInfo->appId, callbackInfo->want);
}

static bool InnerSetDisposedStatus(napi_env, DisposedStatus *callbackInfo)
{
    auto AppControlProxy = GetAppControlProxy();
    if (AppControlProxy == nullptr) {
        APP_LOGE("AppControlProxy is null.");
        return false;
    }
    return AppControlProxy->SetDisposedStatus(callbackInfo->appId, callbackInfo->want);
}
static bool InnerDeleteDisposedStatus(napi_env, DisposedStatus* callbackInfo)
{
    auto AppControlProxy = GetAppControlProxy();
    if (AppControlProxy == nullptr) {
        APP_LOGE("AppControlProxy is null.");
        return false;
    }
    return AppControlProxy->DeleteDisposedStatus(callbackInfo->appId);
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

napi_value DeleteDisposedStatusWithTplt(napi_env env, napi_callback_info info)
{
    APP_LOGI("begin to DeleteDisposedStatus.");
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
    return tplt.CallNativeMethod("DeleteDisposedStatus", InnerDeleteDisposedStatus);
}
#endif
}
}