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
const std::string JSON_KEY_DATA = "data:";
}

std::string BundleResourceImageInfo::ToString() const
{
    nlohmann::json jsonObject = nlohmann::json {
        {JSON_KEY_WIDTH, width},
        {JSON_KEY_HEIGHT, height},
        {JSON_KEY_SRC_PIXEL_FORMAT, srcPixelFormat},
        {JSON_KEY_PIXEL_FORMAT, pixelFormat},
        {JSON_KEY_ALPHA_TYPE, alphaType},
        {JSON_KEY_LENGTH, length}
    };
    std::string imageInfo = jsonObject.dump();
    imageInfo += JSON_KEY_DATA + data;
    return imageInfo;
}

bool BundleResourceImageInfo::FromString(const std::string &imageInfo)
{
    auto pos = imageInfo.find(JSON_KEY_DATA);
    if (pos == std::string::npos) {
        APP_LOGE("pos is invalid");
        return false;
    }
    data = imageInfo.substr(pos + JSON_KEY_DATA.length());
    std::string newImageInfo = imageInfo.substr(0, pos);
    nlohmann::json jsonObject = nlohmann::json::parse(newImageInfo, nullptr, false);
    if (jsonObject.is_discarded()) {
        APP_LOGE("wtt failed to parse imageInfo");
        return false;
    }
    const auto &jsonObjectEnd = jsonObject.end();
    int32_t parseResult = ERR_OK;
    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd,
        JSON_KEY_WIDTH, width,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);

    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd,
        JSON_KEY_HEIGHT, height,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);

    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd,
        JSON_KEY_SRC_PIXEL_FORMAT, srcPixelFormat,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);

    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd,
        JSON_KEY_PIXEL_FORMAT, pixelFormat,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);

    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd,
        JSON_KEY_ALPHA_TYPE, alphaType,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);

    GetValueIfFindKey<int32_t>(jsonObject, jsonObjectEnd,
        JSON_KEY_LENGTH, length,
        JsonType::NUMBER, false, parseResult, ArrayType::NOT_ARRAY);

    GetValueIfFindKey<std::string>(jsonObject, jsonObjectEnd,
        JSON_KEY_DATA, data,
        JsonType::STRING, false, parseResult, ArrayType::NOT_ARRAY);
    if (parseResult != ERR_OK) {
        APP_LOGE("read from jsonObject failed, error: %{public}d", parseResult);
        return false;
    }
    return true;
}

bool BundleResourceImageInfo::BundleResourceImageInfoToPixelMap(
    std::shared_ptr<Media::PixelMap> &PixelMap)
{
    // to create pixelMap
    APP_LOGE("wtt Create pixelMap start");
    Media::InitializationOptions option;
    option.size.width = width;
    option.size.height = height;
    option.srcPixelFormat = static_cast<Media::PixelFormat>(srcPixelFormat);
    option.pixelFormat = static_cast<Media::PixelFormat>(pixelFormat);
    option.alphaType = static_cast<Media::AlphaType>(alphaType);
    char *str = const_cast<char*>(data.c_str());
    uint32_t *addr = reinterpret_cast<uint32_t *>(str);
    std::unique_ptr<Media::PixelMap> pixelMapPtr = Media::PixelMap::Create(addr, length, option);
    if (pixelMapPtr == nullptr) {
        APP_LOGE("wtt Create pixelMap failed");
        return false;
    }
    PixelMap = std::move(pixelMapPtr);
    APP_LOGE("wtt Create pixelMap end");
    return true;
}

bool BundleResourceImageInfo::PixelMapToBundleResourceImageInfo(
    const std::shared_ptr<Media::PixelMap> pixelMap)
{
    if (pixelMap == nullptr) {
        APP_LOGE("pixelMap is nullptr");
        return false;
    }
    width = pixelMap->GetWidth();
    height = pixelMap->GetHeight();
    srcPixelFormat = static_cast<int32_t>(pixelMap->GetPixelFormat());
    pixelFormat = static_cast<int32_t>(pixelMap->GetPixelFormat());
    alphaType = static_cast<int32_t>(pixelMap->GetAlphaType());
    length = pixelMap->GetByteCount();
    uint8_t *imageData = const_cast<uint8_t*>(pixelMap->GetPixels());
    if (imageData == nullptr) {
        APP_LOGE("imageData is nullptr");
        return false;
    }
    data = std::string(reinterpret_cast<char*>(imageData), length);
    return true;
}
} // AppExecFwk
} // OHOS
