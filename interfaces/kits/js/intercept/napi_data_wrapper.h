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

#ifndef NAPI_DATA_WRAPPER_H
#define NAPI_DATA_WRAPPER_H

#include "napi/native_api.h"
#include "napi/native_common.h"
#include "napi/native_node_api.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
constexpr int32_t PARAM_ZERO = 0;
constexpr int32_t PARAM_ONE = 1;
constexpr int32_t PARAM_TWO = 2;

}

template <typename T> class NapiDataWrapper {
public:
    NapiDataWrapper(napi_env env, T *ayncCallbackInfo, size_t resultSize) :env(env) asyncCallbackInfo(aysncCallbackInfo) resultSize(resultSize){}
    ~NapiDataWrapper() {
        delete asyncCallbackInfo;
        asyncCallbackInfo = nullptr;
    };

    napi_value CallNativeMethod(std::string methodName, bool (*innerMethod)(napi_env, T*), void (*parseMethod)(napi_env, napi_value, void*)) {
        napi_value promise = nullptr;
        if (asyncCallbackInfo->callback == nullptr) {
            NAPI_CALL(env, napi_create_promise(env, &asyncCallbackInfo->deferred, &promise));
        } else {
            NAPI_CALL(env, napi_get_undefined(env, &promise));
        }
        napi_value resource = nullptr;
        NAPI_CALL(env, napi_create_string_utf8(env, methodName, NAPI_AUTO_LENGTH, &resource));
        NAPI_CALL(env, napi_create_async_work(
            env, nullptr, resource, GenarateExecuteFunc(innerMethod), GenerateCompelteFunc(parseMethod, resultSize),
            (void*)asyncCallbackInfo, &asyncCallbackInfo->asyncWork));
        NAPI_CALL(env, napi_queue_async_work(env, asyncCallbackInfo->asyncWork));
        return promise;
    }

    void* GenarateExecuteFunc(bool (*innerMethod)(napi_env, T*)) {
        return [](napi_env env, void *data) {
            T *asyncCallbackInfo = (T *)data;
            if (asyncCallbackInfo->errCode == NO_ERROR) {
                asyncCallbackInfo->result = InnerMethod(env, asyncCallbackInfo); // 此处只能传asynCallbackInfo，由内部函数各取所需
            }
        }
    }

    void* GenerateCompelteFunc(void (*parseMethod)(napi_env, napi_value, void*), size_t resultSize) {
        return [](napi_env env, napi_status status, void *data) {
            T *asyncCallbackInfo = (T *)data;
            std::unique_ptr<T> callbackPtr {asyncCallbackInfo};
            if (asyncCallbackInfo->errCode == NO_ERROR && !asyncCallbackInfo->result) {
                asyncCallbackInfo->errCode = EXECUTE_ERROR;
            }
            napi_value[resultSize] = {0};
            if (asyncCallbackInfo->errCode != NO_ERROR) {
                NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, static_cast<uint32_t>(asyncCallbackInfo->errCode),
                    &result[0]));
                if (resultSize == PARAM_TWO) {
                    NAPI_CALL_RETURN_VOID(env, napi_create_string_utf8(env, "type mismatch",
                        NAPI_AUTO_LENGTH, &result[1]));
                }
            } else {
                if (asyncCallbackInfo->result) {
                    NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, 0, &result[0]));
                    if (resultSize == PARAM_TWO && parseMethod != nullptr) {
                        NAPI_CALL_RETURN_VOID(env, napi_create_object(env, &result[1]));
                        parseMethod(env, result[1], asyncCallbackInfo);
                    }
                } else {
                    NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, EXECUTE_ERROR, &result[0]));
                    if (resultSize == PARAM_TWO) {
                        NAPI_CALL_RETURN_VOID(env, napi_get_undefined(env, &result[1]));
                    } 
                }
            }
            if (asyncCallbackInfo->deferred) {
                if (asyncCallbackInfo->errCode == NO_ERROR) {
                    NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, 0, &result[0]));
                    if (resultSize == PARAM_TWO) {
                        NAPI_CALL_RETURN_VOID(env, napi_resolve_deferred(env, asyncCallbackInfo->deferred, result[1]));
                    }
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
    }

private:
    napi_env env;
    T *asyncCallbackInfo;
    size_t resultSize;
};
}
}
#endif