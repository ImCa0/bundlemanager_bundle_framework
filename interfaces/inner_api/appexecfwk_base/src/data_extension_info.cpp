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

#include "data_extension_info.h"

#include "app_log_wrapper.h"
#include "json_util.h"
#include "nlohmann/json.hpp"
#include "parcel_macro.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const std::string BUNDLE_NAME = "bundleName";
const std::string MODULE_NAME = "moduleName";
const std::string EXTENSION_NAME = "extensionName";
const std::string USER_ID = "userId";
}  // namespace

bool DataExtensionInfo::ReadFromParcel(Parcel &parcel)
{
    bundleName = Str16ToStr8(parcel.ReadString16());
    moduleName = Str16ToStr8(parcel.ReadString16());
    extensionName = Str16ToStr8(parcel.ReadString16());
    userId = parcel.ReadInt32();

    return true;
}

bool DataExtensionInfo::Marshalling(Parcel &parcel) const
{

    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(bundleName));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(moduleName));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(String16, parcel, Str8ToStr16(extensionName));
    WRITE_PARCEL_AND_RETURN_FALSE_IF_FAIL(Int32, parcel, userId);

    return true;
}

DataExtensionInfo *DataExtensionInfo::Unmarshalling(Parcel &parcel)
{
    DataExtensionInfo *info = new (std::nothrow) DataExtensionInfo();
    if (info && !info->ReadFromParcel(parcel)) {
        APP_LOGW("read from parcel failed");
        delete info;
        info = nullptr;
    }
    return info;
}

void to_json(nlohmann::json &jsonObject, const DataExtensionInfo &dataExtensionInfo)
{
    jsonObject = nlohmann::json {
        {BUNDLE_NAME, dataExtensionInfo.bundleName},
        {MODULE_NAME, dataExtensionInfo.moduleName},
        {EXTENSION_NAME, dataExtensionInfo.extensionName},
        {USER_ID, dataExtensionInfo.userId}
    };
}

void from_json(const nlohmann::json &jsonObject, DataExtensionInfo &dataExtensionInfo)
{
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<std::string>(jsonObject,
        jsonObjectEnd,
        BUNDLE_NAME,
        dataExtensionInfo.bundleName,
        JsonType::STRING,
        false,
        parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::string>(jsonObject,
        jsonObjectEnd,
        MODULE_NAME,
        dataExtensionInfo.moduleName,
        JsonType::STRING,
        false,
        parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<std::string>(jsonObject,
        jsonObjectEnd,
        EXTENSION_NAME,
        dataExtensionInfo.extensionName,
        JsonType::STRING,
        false,
        parseResult,
        ArrayType::NOT_ARRAY);
    GetValueIfFindKey<int32_t>(jsonObject,
        jsonObjectEnd,
        USER_ID,
        dataExtensionInfo.userId,
        JsonType::NUMBER,
        false,
        parseResult,
        ArrayType::NOT_ARRAY);
    if (parseResult != ERR_OK) {
        APP_LOGE("read DataExtensionInfo error, error code : %{public}d", parseResult);
    }
}

std::string DataExtensionInfo::ToString() const
{
    return "[ bundleName = " + bundleName
            + "moduleName = " + moduleName
            + "extensionName = " + extensionName
            + ", userId = " + std::to_string(userId)
            + "]";
}
}  // namespace AppExecFwk
}  // namespace OHOS
