/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
#include "first_install_bundle_info.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const char* const KEY_FIRST_INSTALL_TIME = "firstInstallTime";
const char* const KEY_USER_INFOS = "userInfos";
} // namespace

void to_json(nlohmann::json& jsonObject, const FirstInstallBundleUserInfo& firstInstallBundleUserInfo)
{
    jsonObject = nlohmann::json {
        {KEY_FIRST_INSTALL_TIME, firstInstallBundleUserInfo.firstInstallTime},
    };
}

void from_json(const nlohmann::json& jsonObject, FirstInstallBundleUserInfo& firstInstallBundleUserInfo)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<int64_t>(jsonObject, jsonObjectEnd, KEY_FIRST_INSTALL_TIME,
        firstInstallBundleUserInfo.firstInstallTime, JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);
    if (parseResult != ERR_OK) {
        APP_LOGE("read firstInstallBundleUserInfo from jsonObject error, error code : %{public}d", parseResult);
    }
}

void FirstInstallBundleInfo::ToJson(nlohmann::json& jsonObject) const
{
    jsonObject = nlohmann::json {
        {KEY_USER_INFOS, userInfos},
    };
}

int32_t FirstInstallBundleInfo::FromJson(const nlohmann::json& jsonObject)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<std::map<std::string, FirstInstallBundleUserInfo>>(jsonObject, jsonObjectEnd, KEY_USER_INFOS,
        userInfos, JsonType::OBJECT, false, parseResult, ArrayType::NOT_ARRAY);
    if (parseResult != ERR_OK) {
        APP_LOGE("read bundleFirstInstallInfo from jsonObject error, error code : %{public}d", parseResult);
    }
    return parseResult;
}

std::string FirstInstallBundleInfo::ToString() const
{
    nlohmann::json jsonObject;
    ToJson(jsonObject);
    return jsonObject.dump();
}
} // namespace AppExecFwk
} // namespace OHOS