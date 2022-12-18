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

#include "pre_install_bundle_info.h"

#include "common_profile.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const std::string BUNDLE_NAME = "bundleName";
const std::string VERSION_CODE = "versionCode";
const std::string BUNDLE_PATHS = "bundlePaths";
const std::string APP_TYPE = "appType";
const std::string REMOVABLE = "removable";
const std::string APP_PRIVILEGE_CAPABILITY = "appPrivilegeCapability";
// sub APP_PRIVILEGE_CAPABILITY
const std::string ALLOW_MULTI_PROCESS = "allowMultiProcess";
const std::string ALLOW_QUERY_PRIORITY = "allowQueryPriority";
const std::string ALLOW_EXCLUDE_FROM_MISSIONS = "allowExcludeFromMissions";
const std::string ALLOW_USER_PRIVILEGE_EXTENSION = "allowUsePrivilegeExtension";
const std::string USER_DATA_CLEARABLE = "userDataClearable";
const std::string HIDE_DESKTOP_ICON = "hideDesktopIcon";
const std::string FORM_VISIBLE_NOTIFY = "formVisibleNotify";
}  // namespace

void to_json(nlohmann::json &jsonObject, const AppPrivilegeCapability &appPrivilegeCapability)
{
    jsonObject = nlohmann::json {
            {ALLOW_MULTI_PROCESS, appPrivilegeCapability.allowMultiProcess},
            {ALLOW_QUERY_PRIORITY, appPrivilegeCapability.allowQueryPriority},
            {ALLOW_EXCLUDE_FROM_MISSIONS, appPrivilegeCapability.allowExcludeFromMissions},
            {ALLOW_USER_PRIVILEGE_EXTENSION, appPrivilegeCapability.allowUsePrivilegeExtension},
            {USER_DATA_CLEARABLE, appPrivilegeCapability.userDataClearable},
            {HIDE_DESKTOP_ICON, appPrivilegeCapability.hideDesktopIcon},
            {FORM_VISIBLE_NOTIFY, appPrivilegeCapability.formVisibleNotify}
    };
}

void PreInstallBundleInfo::ToJson(nlohmann::json &jsonObject) const
{
    jsonObject[BUNDLE_NAME] = bundleName_;
    jsonObject[VERSION_CODE] = versionCode_;
    jsonObject[BUNDLE_PATHS] = bundlePaths_;
    jsonObject[APP_TYPE] = appType_;
    jsonObject[REMOVABLE] = removable_;
    jsonObject[APP_PRIVILEGE_CAPABILITY] = appPrivilegeCapability_;
}

void from_json(const nlohmann::json &jsonObject, AppPrivilegeCapability &appPrivilegeCapability)
{
    const auto &jsonObjectEnd = jsonObject.end();
    GetValueIfFindKey<bool>(jsonObject,
        jsonObjectEnd,
        ALLOW_MULTI_PROCESS,
        appPrivilegeCapability.allowMultiProcess,
        JsonType::BOOLEAN,
        false,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<bool>(jsonObject,
        jsonObjectEnd,
        ALLOW_QUERY_PRIORITY,
        appPrivilegeCapability.allowQueryPriority,
        JsonType::BOOLEAN,
        false,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<bool>(jsonObject,
        jsonObjectEnd,
        ALLOW_EXCLUDE_FROM_MISSIONS,
        appPrivilegeCapability.allowExcludeFromMissions,
        JsonType::BOOLEAN,
        false,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<bool>(jsonObject,
        jsonObjectEnd,
        ALLOW_USER_PRIVILEGE_EXTENSION,
        appPrivilegeCapability.allowUsePrivilegeExtension,
        JsonType::BOOLEAN,
        false,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<bool>(jsonObject,
        jsonObjectEnd,
        USER_DATA_CLEARABLE,
        appPrivilegeCapability.userDataClearable,
        JsonType::BOOLEAN,
        false,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<bool>(jsonObject,
        jsonObjectEnd,
        HIDE_DESKTOP_ICON,
        appPrivilegeCapability.hideDesktopIcon,
        JsonType::BOOLEAN,
        false,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<bool>(jsonObject,
        jsonObjectEnd,
        FORM_VISIBLE_NOTIFY,
        appPrivilegeCapability.formVisibleNotify,
        JsonType::BOOLEAN,
        false,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
}

int32_t PreInstallBundleInfo::FromJson(const nlohmann::json &jsonObject)
{
    const auto &jsonObjectEnd = jsonObject.end();
    GetValueIfFindKey<std::string>(jsonObject,
        jsonObjectEnd,
        BUNDLE_NAME,
        bundleName_,
        JsonType::STRING,
        true,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<uint32_t>(jsonObject,
        jsonObjectEnd,
        VERSION_CODE,
        versionCode_,
        JsonType::NUMBER,
        true,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::vector<std::string>>(jsonObject,
        jsonObjectEnd,
        BUNDLE_PATHS,
        bundlePaths_,
        JsonType::ARRAY,
        true,
        ProfileReader::parseResult,
        ArrayType::STRING);
    GetValueIfFindKey<Constants::AppType>(jsonObject,
        jsonObjectEnd,
        APP_TYPE,
        appType_,
        JsonType::NUMBER,
        false,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<bool>(jsonObject,
        jsonObjectEnd,
        REMOVABLE,
        removable_,
        JsonType::BOOLEAN,
        false,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<AppPrivilegeCapability>(jsonObject,
        jsonObjectEnd,
        APP_PRIVILEGE_CAPABILITY,
        appPrivilegeCapability_,
        JsonType::OBJECT,
        false,
        ProfileReader::parseResult,
        ArrayType::NOT_ARRAY);
    int32_t ret = ProfileReader::parseResult;
    // need recover parse result to ERR_OK
    ProfileReader::parseResult = ERR_OK;
    return ret;
}

std::string PreInstallBundleInfo::ToString() const
{
    nlohmann::json j;
    j[BUNDLE_NAME] = bundleName_;
    j[VERSION_CODE] = versionCode_;
    j[BUNDLE_PATHS] = bundlePaths_;
    j[APP_TYPE] = appType_;
    j[REMOVABLE] = removable_;
    j[APP_PRIVILEGE_CAPABILITY] = appPrivilegeCapability_;
    return j.dump();
}
}  // namespace AppExecFwk
}  // namespace OHOS
