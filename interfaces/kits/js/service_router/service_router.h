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

#ifndef JS_SERVICE_ROUTER_H
#define JS_SERVICE_ROUTER_H

#include "application_info.h"
#include "base_cb_info.h"
#include "napi/native_api.h"
#include "napi/native_common.h"
#include "napi/native_node_api.h"
#include "want.h"

namespace OHOS {
namespace AppExecFwk {
enum ServiceType {
    SHARE = 0,
};
struct ServiceInfo {
    std::string bundleName;
    std::string moduleName;
    std::string name;
    int32_t labelId;
    int32_t descriptionId;
    int32_t iconId;
    ServiceType serviceType;
    std::vector<std::string> permissions;
    ApplicationInfo applicationInfo;
    std::string readPermission;
    std::string writePermission;
};
struct QueryServiceInfosCallbackInfo : public BaseCallbackInfo {
    explicit QueryServiceInfosCallbackInfo(napi_env napiEnv) : BaseCallbackInfo(napiEnv) {}

    OHOS::AAFwk::Want want;
    ServiceType serviceType;
    ServiceInfo serviceInfo;
};

napi_value QueryServiceInfos(napi_env env, napi_callback_info info);
}  // namespace AppExecFwk
}  // namespace OHOS
#endif /* JS_SERVICE_ROUTER_H */