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

#include "bundle_resource_image_info.h"

#include "nlohmann/json.hpp"
#include "json_util.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const std::string JSON_KEY_WIDTH = "width";
const std::string JSON_KEY_HEIGHT = "height";
const std::string JSON_KEY_SRC_PIXEL_FORMAT = "srcPixelFormat";
const std::string JSON_KEY_PIXEL_FORMAT = "pixelFormat";
const std::string JSON_KEY_ALPHA_TYPE = "alphaType";
const std::string JSON_KEY_LENGTH = "length";
const std::string JSON_KEY_DATA = "data";
}

std::string BundleResourceImageInfo::ToString()
{
    nlohmann::json jsonObject = nlohmann::json {
        {JSON_KEY_WIDTH, bundleResourceImageInfo.width},
        {JSON_KEY_HEIGHT, bundleResourceImageInfo.height},
        {JSON_KEY_SRC_PIXEL_FORMAT, bundleResourceImageInfo.srcPixelFormat},
        {JSON_KEY_PIXEL_FORMAT, bundleResourceImageInfo.pixelFormat},
        {JSON_KEY_ALPHA_TYPE, bundleResourceImageInfo.alphaType},
        {JSON_KEY_LENGTH, bundleResourceImageInfo.length},
        {JSON_KEY_DATA, bundleResourceImageInfo.data},
    };
    return jsonObject.dump();
}

bool BundleResourceImageInfo::FromString(const std::string &imageInfo)
{
    nlohmann::json jsonObject = nlohmann::json::parse(imageInfo, nullptr, false);
    if (jsonObject.is_discarded()) {
        APP_LOGE("failed to parse imageInfo");
        return false;
    }
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd,
        JSON_KEY_WIDTH, bundleResourceImageInfo.width,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);

    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd,
        JSON_KEY_HEIGHT, bundleResourceImageInfo.height,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);

    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd,
        JSON_KEY_SRC_PIXEL_FORMAT, bundleResourceImageInfo.srcPixelFormat,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);

    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd,
        JSON_KEY_PIXEL_FORMAT, bundleResourceImageInfo.pixelFormat,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);

    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd,
        JSON_KEY_ALPHA_TYPE, bundleResourceImageInfo.alphaType,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);

    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd,
        JSON_KEY_LENGTH, bundleResourceImageInfo.length,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);

    GetValueIfFindKey<std::string>>(jsonObject, jsonObjectEnd,
        JSON_KEY_DATA, bundleResourceImageInfo.data,
        JsonType::STRING, false, parseResult, ArrayType::NOT_ARRAY);
    if (parseResult != ERR_OK) {
        APP_LOGE("read bundleResourceImageInfo from jsonObject error, error code : %{public}d", parseResult);
        return false;
    }
    return true;
}
} // AppExecFwk
} // OHOS
