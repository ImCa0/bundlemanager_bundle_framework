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

#include <mutex>

#include "app_log_wrapper.h"
#include "bms_extension_profile.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
std::mutex g_mutex;
static const std::string BMS_EXTENSION_PROFILE = "bms-extensions";
static const std::string BMS_EXTENSION_PROFILE_BUNDLE_MGR = "bundle-mgr";
static const std::string BUNDLE_MGR_KEY_EXTENSION_NAME = "extension-name";
static const std::string BUNDLE_MGR_KEY_LIB_PATH = "libpath";
static const std::string BUNDLE_MGR_KEY_LIB64_PATH = "lib64path";
}

ErrCode BmsExtensionProfile::TransformTo(const nlohmann::json &jsonObject,
    BmsExtension &bmsExtension) const
{
    std::lock_guard<std::mutex> lock(g_mutex);
    APP_LOGD("transform bms-extension.json stream to BmsExtension");
    if (jsonObject.is_discarded()) {
        APP_LOGE("profile format error");
        return ERR_APPEXECFWK_PARSE_BAD_PROFILE;
    }

    if (jsonObject.find(BMS_EXTENSION_PROFILE) == jsonObject.end()) {
        APP_LOGE("bms-extensions no exist");
        return ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
    }
    nlohmann::json bmsExtensionJson = jsonObject.at(BMS_EXTENSION_PROFILE);
    if (!bmsExtensionJson.is_object()) {
        APP_LOGE("bms-extension.json file lacks of invalid bms-extensions property");
        return ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
    }

    nlohmann::json bundleMgrJson = bmsExtensionJson.at(BMS_EXTENSION_PROFILE_BUNDLE_MGR);
    if (!bundleMgrJson.is_object()) {
        APP_LOGE("bms-extension.json file lacks of invalid bundle-mgr property");
        return ERR_APPEXECFWK_PARSE_PROFILE_PROP_TYPE_ERROR;
    }

    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<std::string>(bundleMgrJson,
        jsonObjectEnd,
        BUNDLE_MGR_KEY_EXTENSION_NAME,
        bmsExtension.bmsExtensionBundleMgr.extensionName,
        JsonType::STRING,
        true,
        parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::string>(bundleMgrJson,
        jsonObjectEnd,
        BUNDLE_MGR_KEY_LIB_PATH,
        bmsExtension.bmsExtensionBundleMgr.libPath,
        JsonType::STRING,
        true,
        parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::string>(bundleMgrJson,
        jsonObjectEnd,
        BUNDLE_MGR_KEY_LIB64_PATH,
        bmsExtension.bmsExtensionBundleMgr.lib64Path,
        JsonType::STRING,
        true,
        parseResult,
        ArrayType::NOT_ARRAY);
    return parseResult;
}
}  // namespace AppExecFwk
}  // namespace OHOS

