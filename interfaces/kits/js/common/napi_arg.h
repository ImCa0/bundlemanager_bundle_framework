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
#ifndef NAPI_ARG_H
#define NAPI_ARG_H

#include <memory>

#include "app_log_wrapper.h"
#include "napi/native_api.h"
#include "napi/native_common.h"
#include "napi/native_node_api.h"

namespace OHOS {
namespace AppExecFwk {

class NapiArg {
public:
    NapiArg(napi_env env_, napi_callback_info info_): env(env_) info(info_) {}
    ~NapiArg() {}

    bool Init(size_t expectedArgc)
    {
        argv = std::make_unique<napi_value[]>(argc);
        napi_value thisVar = nullptr;
        napi_status status = napi_get_cb_info(env, info, &argc, argv, &thisVar, nullptr);
        if (status != napi_ok) {
            APP_LOGE("Cannot get num of func args for %{public}d", status);
            return false;
        }
        if (argc != expectedArgc) {
            APP_LOGE("Incorrect number of arguments for %{public}d", status);
            return false;
        } else {
            return true;
        }
    }

    bool Init(size_t minArgc, size_t maxArgc)
    {
        argv = std::make_unique<napi_value[]>(argc);
        napi_value thisVar = nullptr;
        napi_status status = napi_get_cb_info(env, info, &argc, argv, &thisVar, nullptr);
        if (status != napi_ok) {
            APP_LOGE("Cannot get num of func args for %{public}d", status);
            return false;
        }
        if (argc < minArgc || argc > maxArgc) {
            APP_LOGE("Incorrect number of arguments for %{public}d", status);
            return false;
        } else {
            return true;
        }
    }

    size_t GetArgc() const
    {
        return argc;
    }

    void SetArgc(size_t argc_)
    {
        argc = argc_;
    }

    napi_value GetThisArg() const
    {
        return thisArg;
    }

    napi_value GetArgv(size_t pos) const
    {
        return pos < argc ? argv[pos] : nullptr;
    }

    napi_value operator[](size_t pos) const
    {
        return GetArgv(pos);
    }

private:
    napi_env env = nullptr;
    napi_callback_info info = nullptr;

    size_t argc = 0;
    std::unique_ptr<napi_value[]> argv = { nullptr };
    napi_value thisArg = nullptr;
};

}
}
#endif