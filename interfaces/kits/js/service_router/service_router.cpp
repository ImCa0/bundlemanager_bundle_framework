/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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
#include "service_router.h"

#include <string>

#include "app_log_wrapper.h"
#include "bundle_mgr_interface.h"
#include "bundle_mgr_proxy.h"
#include "bundle_errors.h"
#include "business_error.h"
#include "common_func.h"
#include "ipc_skeleton.h"
#include "napi_arg.h"
#include "napi_constants.h"

namespace OHOS {
namespace AppExecFwk {
using namespace OHOS::AAFwk;
namespace {
const std::string BUNDLE_NAME = "bundleName";
const std::string PARAM_TYPE_CHECK_ERROR = "param type check error";
const std::string TYPE_WANT = "want";
const std::string QUERY_SERVICE_FLAG = "ServiceInfosFlag";
const std::string QUERY_SERVICE_INFOS = "queryServiceInfos";
}

static ErrCode InnerQueryServiceInfos(Want& want, ServiceType type, ServiceInfo &serviceInfo)
{
    APP_LOGE("InnerQueryServiceInfos start");
    auto iBundleMgr = CommonFunc::GetBundleMgr();
    if (iBundleMgr == nullptr) {
        APP_LOGE("can not get iBundleMgr");
        return ERROR_BUNDLE_SERVICE_EXCEPTION;
    }
    // auto ret = iBundleMgr->QueryServiceInfos(want, type, serviceInfo);
    // if (ret != ERR_OK) {
    //     APP_LOGE("InnerQueryServiceInfos failed");
    // }
    // return CommonFunc::ConvertErrCode(ret);
    return ERR_OK;
}

void QueryServiceInfosExec(napi_env env, void *data)
{
    APP_LOGE("QueryServiceInfosExec start");
    QueryServiceInfosCallbackInfo *asyncCallbackInfo =
        reinterpret_cast<QueryServiceInfosCallbackInfo*>(data);
    if (asyncCallbackInfo == nullptr) {
        APP_LOGE("%{public}s, asyncCallbackInfo == nullptr.", __func__);
        return;
    }
    asyncCallbackInfo->err = InnerQueryServiceInfos(asyncCallbackInfo->want,
        asyncCallbackInfo->serviceType, asyncCallbackInfo->serviceInfo);
}

void QueryServiceInfosComplete(napi_env env, napi_status status, void *data)
{
    APP_LOGE("QueryServiceInfosComplete start");
    QueryServiceInfosCallbackInfo *asyncCallbackInfo =
        reinterpret_cast<QueryServiceInfosCallbackInfo*>(data);
    if (asyncCallbackInfo == nullptr) {
        APP_LOGE("asyncCallbackInfo is null in %{public}s", __func__);
        return;
    }
    std::unique_ptr<QueryServiceInfosCallbackInfo> callbackPtr {asyncCallbackInfo};
    napi_value result[ARGS_SIZE_TWO] = {0};
    if (asyncCallbackInfo->err == SUCCESS) {
        NAPI_CALL_RETURN_VOID(env, napi_get_null(env, &result[0]));
        CommonFunc::ConvertWantInfo(env, result[ARGS_SIZE_ONE], asyncCallbackInfo->want);
    } else {
        result[0] = BusinessError::CreateCommonError(env, asyncCallbackInfo->err,
            QUERY_SERVICE_INFOS, Constants::PERMISSION_GET_BUNDLE_INFO_PRIVILEGED);
        NAPI_CALL_RETURN_VOID(env, napi_get_null(env, &result[ARGS_SIZE_ONE]));
    }
    if (asyncCallbackInfo->deferred) {
        if (asyncCallbackInfo->err == SUCCESS) {
            NAPI_CALL_RETURN_VOID(env, napi_resolve_deferred(env, asyncCallbackInfo->deferred, result[ARGS_SIZE_ONE]));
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

napi_value QueryServiceInfos(napi_env env, napi_callback_info info)
{
    APP_LOGE("NAPI_QueryServiceInfos start");
    NapiArg args(env, info);
    if (!args.Init(ARGS_SIZE_TWO, ARGS_SIZE_THREE)) {
        BusinessError::ThrowTooFewParametersError(env, ERROR_PARAM_CHECK_ERROR);
        return nullptr;
    }
    QueryServiceInfosCallbackInfo *asyncCallbackInfo = new (std::nothrow) QueryServiceInfosCallbackInfo(env);
    if (asyncCallbackInfo == nullptr) {
        return nullptr;
    }
    std::unique_ptr<QueryServiceInfosCallbackInfo> callbackPtr {asyncCallbackInfo};
    if (args.GetMaxArgc() >= ARGS_SIZE_TWO) {
        if (!CommonFunc::ParseWant(env, args[ARGS_POS_ZERO], asyncCallbackInfo->want)) {
            BusinessError::ThrowParameterTypeError(env, ERROR_PARAM_CHECK_ERROR, BUNDLE_NAME, TYPE_STRING);
            return nullptr;
        }
        auto type = static_cast<int32_t>(asyncCallbackInfo->serviceType);
        if (!CommonFunc::ParseInt(env, args[ARGS_POS_ONE], type)) {
            BusinessError::ThrowParameterTypeError(env, ERROR_PARAM_CHECK_ERROR, QUERY_SERVICE_FLAG, TYPE_NUMBER);
            return nullptr;
        }
        if (args.GetMaxArgc() == ARGS_SIZE_THREE) {
            napi_valuetype valueType = napi_undefined;
            napi_typeof(env, args[ARGS_POS_TWO], &valueType);
            if (valueType == napi_function) {
                NAPI_CALL(env, napi_create_reference(env, args[ARGS_POS_TWO],
                    NAPI_RETURN_ONE, &asyncCallbackInfo->callback));
            }
        }
    } else {
        APP_LOGE("parameters error");
        BusinessError::ThrowTooFewParametersError(env, ERROR_PARAM_CHECK_ERROR);
        return nullptr;
    }
    BusinessError::ThrowParameterTypeError(env, ERROR_PARAM_CHECK_ERROR, QUERY_SERVICE_FLAG, "ServiceInfosFlag");
    return nullptr;
    auto promise = CommonFunc::AsyncCallNativeMethod<QueryServiceInfosCallbackInfo>(
        env, asyncCallbackInfo, QUERY_SERVICE_INFOS,
        QueryServiceInfosExec, QueryServiceInfosComplete);
    callbackPtr.release();
    return promise;
}
} // AppExecFwk
} // OHOS