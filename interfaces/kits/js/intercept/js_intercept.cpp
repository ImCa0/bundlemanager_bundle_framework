/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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
#include "interceptor.h"

#include "app_log_wrapper.h"
#include "bundle_mgr_interface.h"
#include "bundle_mgr_proxy.h"

namespace OHOS {
namespace AppExecFwk {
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

static napi_value WrapVoidToJS(napi_env env)
{
    napi_value result = nullptr;
    NAPI_CALL(env, napi_get_null(env, &result));
    return result;
}

// static bool InnerGetDisposedStatus(napi_env, )
napi_value SetDisposedStatus(napi_env env, napi_callback_info info);
napi_value DeleteDisposedStatus(napi_env env, napi_callback_info info);
napi_value GetDisposedStatus(napi_env env, napi_callback_info info)
{
    // APP_LOGD("NAPI GetDisposedStatus called");
    // size_t argc = ARGS_SIZE_THREE; //我也不知道是几个
    // napi_value argv[ARGS_SIZE_THREE] = {nullptr};
    // napi_value thisArg = nullptr;
    // void *data = nullptr;
    // NAPI_CALL(env, napi_get_cb_info(env, info, &argc, argv, &thisArg, &data));
    // APP_LOGD("argc = [%{public}zu]", argc);
    // if (argc > ARGS_SIZE_THREE) {
    //     APP_LOGE("param count invalid.");
    //     return WrapVoidToJS(env);
    // }
    // DisposedStatus *asyncCallbackInfo = new (std::nothrow) DisposedStatus(env);
    // if (asyncCallbackInfo == nullptr) {
    //     APP_LOGE("asyncCallbackInfo is null.");
    //     return WrapVoidToJS(env);
    // }
    // std::unique_ptr<DisposedStatus> callbackPtr {asyncCallbackInfo};

    // for (size_t i = 0; i < argc; i++) {
    //     napi_valuetype valueType = napi_undefined;
    //     napi_typeof(env, argv[1], &valueType);
    //     if ((i == ARGS_SIZE_ZERO) && (valueType == napi_string)) {
    //         ParseString(env, argv[i], asyncCallbackInfo->type);
    //     } else if (i == ARGS_SIZE_ONE) {
    //         if (valueType == napi_number) {
    //             napi_get_value_int32(env, argv[i], &asyncCallbackInfo->userId);
    //         } else if (valueType == napi_function) {
    //             NAPI_CALL(env, napi_create_reference(env, argv[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callback));
    //         } else {
    //             asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
    //         }
    //     } else if ((i == ARGS_SIZE_TWO) && (valueType == napi_function)) {
    //         NAPI_CALL(env, napi_create_reference(env, argv[i], NAPI_RETURN_ONE, &asyncCallbackInfo->callback));
    //     } else {
    //         asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
    //     }
    // }
    // if (argc == ARGS_SIZE_ZERO) {
    //    APP_LOGE("param is zero.");
    //    asyncCallbackInfo->errCode = PARAM_TYPE_ERROR;
    // }
    // napi_value promise = nullptr;
    // if (asyncCallbackInfo->callback == nullptr) {
    //     NAPI_CALL(env, napi_create_promise(env, &asyncCallbackInfo->deffered, &promise));
    // } else {
    //     NAPI_CALL(env, napi_get_undefined(env, &promise));
    // }
    // napi_value resource = nullptr;
    // NAPI_CALL(env, napi_create_string_utf8(env, "GetDisposedStatus", NAPI_AUTO_LENGTH, &resource));
    // NAPI_CALL(env, napi_create_async_work(
    //     env, nullptr, resource,
    //     [](napi_env, void *data) {
    //         DisposedStatus *asyncDisposedStatus = (DisposedStatus *)data;
    //         if (asyncCallbackInfo->errCode == NO_ERROR) {
    //             asyncCallbackInfo->result = InnerGetDisposedStatus(env, asyncCallbackInfo->userId,
    //                 asyncCallbackInfo->type, asyncCallbackInfo->);
    //         }
    //     }
    // ))

}
}
}