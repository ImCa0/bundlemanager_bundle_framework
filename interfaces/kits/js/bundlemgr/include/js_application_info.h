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

#ifndef JS_APPLICATION_INFO_H
#define JS_APPLICATION_INFO_H

#include <memory>
#include <string>

#include "application_info.h"
#include "napi/native_api.h"
#include "napi/native_common.h"
#include "napi/native_node_api.h"

namespace OHOS {
namespace AppExecFwk {
class JsApplicationInfo {
public:
    JsApplicationInfo() = default;
    ~JsApplicationInfo() = default;
    JsApplicationInfo(std::shared_ptr<ApplicationInfo> applicationInfo);
    static napi_value NewInstance(napi_env env, std::shared_ptr<ApplicationInfo> applicationInfo);
private:
    static std::shared_ptr<ApplicationInfo> &GetInnerApplicationInfo(napi_env env, napi_callback_info info);
    static napi_value GetConstructor(napi_env env);
    static napi_value Initialize(napi_env env, napi_callback_info info);
    static napi_value JsName(napi_env env, napi_callback_info info);
    static napi_value JsDescription(napi_env env, napi_callback_info info);

    std::shared_ptr<ApplicationInfo> applicationInfo_;
};
} // AppExecFwk
} // OHOS
#endif // JS_APPLICATION_INFO_H