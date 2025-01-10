/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FIRST_INSTALL_DATA_BUNDLE_INFO_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FIRST_INSTALL_DATA_BUNDLE_INFO_H

#include "json_util.h"

namespace OHOS {
namespace AppExecFwk {
struct FirstInstallBundleUserInfo {
    int64_t firstInstallTime = 0;
};

struct FirstInstallBundleInfo {
    std::map<std::string, FirstInstallBundleUserInfo> userInfos;

    std::string ToString() const;
    void ToJson(nlohmann::json &jsonObject) const;
    int32_t FromJson(const nlohmann::json &jsonObject);
};

void from_json(const nlohmann::json& jsonObject, FirstInstallBundleUserInfo& firstInstallBundleUserInfo);
void to_json(nlohmann::json& jsonObject, const FirstInstallBundleUserInfo& firstInstallBundleUserInfo);
} // namespace AppExecFwk
} // namespace OHOS
#endif // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FIRST_INSTALL_DATA_BUNDLE_INFO_H