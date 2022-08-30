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

#ifndef NAPI_DATA_WRAPPER_H
#define NAPI_DATA_WRAPPER_H

#include <memory>

#include "common_parse_func.h"
#include "napi/native_api.h"
#include "napi/native_common.h"
#include "napi/native_node_api.h"
#include "if_system_ability_manager.h"


namespace OHOS {
namespace AppExecFwk {
namespace {
constexpr int32_t PARAM_ZERO = 0;
constexpr int32_t PARAM_ONE = 1;
constexpr int32_t PARAM_TWO = 2;

constexpr int32_t PARSE_TYPE_BOOL = 0;
constexpr int32_t PARSE_TYPE_INT = 1;
constexpr int32_t PARSE_TYPE_STRING = 2;
constexpr int32_t PARSE_TYPE_WANT = 3;
constexpr int32_t PARSE_TYPE_OTHERS = -1;

}
    template<typename T>
    OHOS::sptr<T> GetProxy()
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
        auto bundleMgr = OHOS::iface_cast<T>(bundleMgrSa);
        if (bundleMgr == nullptr) {
            APP_LOGE("iface_cast failed.");
            return nullptr;
        }
        auto targetProxy = bundleMgr->GetProxy();
        if (targetAppProxy == nullptr) {
            APP_LOGE("GetpProxy failed.");
            return nullptr;
        }
        return targetProxy;
    }

    template<typename T>
    napi_value AsyncCallNativeMethod(napi_env env,
                                     T *asyncCallbackInfo,
                                     std::string methodName,
                                     void (*execFunc)(napi_env, void *),
                                     void (*completeFunc)(napi_env, napi_status, void *))
    {
        napi_value promise = nullptr;
        if (asyncCallbackInfo->callback == nullptr) {
            NAPI_CALL(env, napi_create_promise(env, &asyncCallbackInfo->deferred, &promise));
        } else {
            NAPI_CALL(env, napi_get_undefined(env, &promise));
        }
        napi_value resource = nullptr;
        NAPI_CALL(env, napi_create_string_utf8(env, methodName, NAPI_AUTO_LENGTH, &resource));
        NAPI_CALL(env, napi_create_async_work(
            env, nullptr, resource, execFunc, completeFunc,
            (void*)asyncCallbackInfo, &asyncCallbackInfo->asyncWork));
        NAPI_CALL(env, napi_queue_async_work(env, asyncCallbackInfo->asyncWork));
        return promise;
    }

    template<typename T>
    napi_value AsyncCallNativeMethod(napi_env env,
                                     T *asyncCallbackInfo,
                                     std::string methodName,
                                     bool (*innerMethod)(napi_env, T*),
                                     size_t parseType,
                                     void (*parseMethod)(napi_env, napi_value, void*))
    {
        napi_value promise = nullptr;
        if (asyncCallbackInfo->callback == nullptr) {
            NAPI_CALL(env, napi_create_promise(env, &asyncCallbackInfo->deferred, &promise));
        } else {
            NAPI_CALL(env, napi_get_undefined(env, &promise));
        }
        napi_value resource = nullptr;
        NAPI_CALL(env, napi_create_string_utf8(env, methodName, NAPI_AUTO_LENGTH, &resource));
        NAPI_CALL(env, napi_create_async_work(
            env, nullptr, resource, GenarateExecuteFunc(innerMethod), GenerateCompelteFunc(parseType, parseMethod, resultSize),
            (void*)asyncCallbackInfo, &asyncCallbackInfo->asyncWork));
        NAPI_CALL(env, napi_queue_async_work(env, asyncCallbackInfo->asyncWork));
        return promise;
    }

    template<typename T>
    napi_value CallNativeMethod(napi_env env,
                                T *asyncCallbackInfo,
                                std::string methodName,
                                bool (*innerMethod)(napi_env, T*))
    {
        napi_value promise = nullptr;
        if (asyncCallbackInfo->callback == nullptr) {
            NAPI_CALL(env, napi_create_promise(env, &asyncCallbackInfo->deferred, &promise));
        } else {
            NAPI_CALL(env, napi_get_undefined(env, &promise));
        }
        napi_value resource = nullptr;
        NAPI_CALL(env, napi_create_string_utf8(env, methodName, NAPI_AUTO_LENGTH, &resource));
        NAPI_CALL(env, napi_create_async_work(
            env, nullptr, resource, GenarateExecuteFunc(innerMethod), GenerateCompelteFunc(resultSize),
            (void*)asyncCallbackInfo, &asyncCallbackInfo->asyncWork));
        NAPI_CALL(env, napi_queue_async_work(env, asyncCallbackInfo->asyncWork));
        return promise;
    }

    template<typename T>
    void* GenarateExecuteFunc(bool (*innerMethod)(napi_env env, T* something))
    {
        return [](napi_env env, void *data) {
            T *asyncCallbackInfo = (T *)data;
            if (asyncCallbackInfo->errCode == NO_ERROR) {
                asyncCallbackInfo->ret = InnerMethod(env, asyncCallbackInfo); // 此处只能传asynCallbackInfo，由内部函数各取所需
            }
        }
    }

    template<typename T>
    void* GenerateCompelteFunc(size_t parseType, void (*parseMethod)(napi_env, napi_value, void*), size_t resultSize)
    {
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
                if (asyncCallbackInfo->ret) {
                    NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, 0, &result[0]));                    
                    if (resultSize == PARAM_TWO) {
                        NAPI_CALL_RETURN_VOID(env, napi_create_object(env, &result[1]));
                        if (parseType == PARSE_TYPE_STRING) {
                            ParseString(env, result[1], asyncCallbackInfo);
                        } else if (parseType == PARSE_TYPE_WANT) {
                            NAPI_CALL_RETURN_VOID(env, napi_create_object(env, &result[1]));
                            ParseWantInfo(env, result[1], asyncCallbackInfo->want);
                        } else if (parseMethod != nullptr) {
                            parseMethod(env, result[1], asyncCallbackInfo);
                        }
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

    template<typename T>
    void* GenerateCompelteFunc(size_t parseType, size_t resultSize)
    {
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
                if (asyncCallbackInfo->ret) {
                    NAPI_CALL_RETURN_VOID(env, napi_create_uint32(env, 0, &result[0]));                    
                    if (resultSize == PARAM_TWO) {
                        NAPI_CALL_RETURN_VOID(env, napi_create_object(env, &result[1]));
                        if (parseType == PARSE_TYPE_STRING) {
                            ParseString(env, result[1], asyncCallbackInfo);
                        } else if (parseType == PARSE_TYPE_WANT) {
                            ParseWantInfo(env, result[1], asyncCallbackInfo);
                        } else {
                            parseMethod(env, result[1], asyncCallbackInfo);
                        }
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

}
}
#endif