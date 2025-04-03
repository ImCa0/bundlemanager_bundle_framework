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

#include "bundle_resource_drawable_utils.h"

#include "nlohmann/json.hpp"
#include "bundle_resource_info.h"
#ifdef BUNDLE_FRAMEWORK_GRAPHICS
#include "js_drawable_descriptor.h"
#include "resource_manager.h"
#endif
#include "parameters.h"
namespace OHOS {
namespace AppExecFwk {
constexpr const char* DRAWABLE_ICON_SIZE = "const.bms.drawableIconSize";
constexpr const char* DECODE_SIZE_CONFIG = "{\"decoderSize:\"0,\"filterSize\"0}";
constexpr const char* DECODER_SIZE = "decoderSize";
constexpr const char* FILTER_SIZE = "filterSize";
#ifdef BUNDLE_FRAMEWORK_GRAPHICS
std::shared_ptr<Global::Resource::ResourceManager> BundleResourceDrawableUtils::resourceManager_ = nullptr;
std::mutex BundleResourceDrawableUtils::resMutex_;

void BundleResourceDrawableUtils::InitResourceManager()
{
    std::lock_guard<std::mutex> lock(resMutex_);
    if (resourceManager_ == nullptr) {
        std::unique_ptr<Global::Resource::ResConfig> resConfig(Global::Resource::CreateResConfig());
        if (resConfig == nullptr) {
            return;
        }
        resourceManager_ =
            std::shared_ptr<Global::Resource::ResourceManager>(Global::Resource::CreateResourceManager(
                "bundleName", "moduleName", "", std::vector<std::string>(), *resConfig));
    }
}
#endif

napi_value BundleResourceDrawableUtils::ConvertToDrawableDescriptor(napi_env env,
    const std::vector<uint8_t> &foreground, const std::vector<uint8_t> &background, int32_t flags)
{
#ifdef BUNDLE_FRAMEWORK_GRAPHICS
    if (foreground.empty() && background.empty()) {
        return nullptr;
    }
    InitResourceManager();
    size_t lenForeground = foreground.size();
    std::unique_ptr<uint8_t[]> foregroundPtr = std::make_unique<uint8_t[]>(lenForeground);
    for (size_t index = 0; index < lenForeground; ++index) {
        foregroundPtr[index] = foreground[index];
    }
    Ace::Napi::DrawableDecodeConfig decodeConfig = GetDecodeConfig();
    if (background.empty()) {
        // base-icon
        std::unique_ptr<Ace::Napi::DrawableDescriptor> drawableDescriptor =
            std::make_unique<Ace::Napi::DrawableDescriptor>(std::move(foregroundPtr), lenForeground);
        if (CheckFlag(flags)) {
            drawableDescriptor->SetDecodeSize(decodeConfig);
        }
        return Ace::Napi::JsDrawableDescriptor::ToNapi(env, drawableDescriptor.release(),
            Ace::Napi::DrawableDescriptor::DrawableType::BASE);
    }
    // layered-icon
    size_t lenBackground = background.size();
    std::unique_ptr<uint8_t[]> backgroundPtr = std::make_unique<uint8_t[]>(lenBackground);
    for (size_t index = 0; index < lenBackground; ++index) {
        backgroundPtr[index] = background[index];
    }
    std::unique_ptr<uint8_t[]> jsonBuf;
    std::string themeMask = (resourceManager_ == nullptr) ? "" : resourceManager_->GetThemeMask();

    std::pair<std::unique_ptr<uint8_t[]>, size_t> foregroundPair;
    foregroundPair.first = std::move(foregroundPtr);
    foregroundPair.second = lenForeground;
    std::pair<std::unique_ptr<uint8_t[]>, size_t> backgroundPair;
    backgroundPair.first = std::move(backgroundPtr);
    backgroundPair.second = lenBackground;
    std::unique_ptr<Ace::Napi::DrawableDescriptor> drawableDescriptor;
    if (!CheckFlag(flags)) {
        drawableDescriptor = std::make_unique<Ace::Napi::LayeredDrawableDescriptor>(std::move(jsonBuf), 0,
            resourceManager_, themeMask, 1, foregroundPair, backgroundPair);
    } else {
        drawableDescriptor = std::make_unique<Ace::Napi::LayeredDrawableDescriptor>(std::move(jsonBuf), 0,
            resourceManager_, themeMask, 1, foregroundPair, backgroundPair, decodeConfig);
    }
    
    return Ace::Napi::JsDrawableDescriptor::ToNapi(env, drawableDescriptor.release(),
        Ace::Napi::DrawableDescriptor::DrawableType::LAYERED);
#else
    return nullptr;
#endif
}

Ace::Napi::DrawableDecodeConfig BundleResourceDrawableUtils::GetDecodeConfig()
{
    std::string decodeSizeConfig = OHOS::system::GetIntParameter(DRAWABLE_ICON_SIZE, DECODE_SIZE_CONFIG);
    auto jsonObject = nlohmann::json::parse(decodeSizeConfig);
    int32_t decodeSize = jsonObject[DECODER_SIZE];
    int32_t filter = jsonObject[FILTER_SIZE];
    std::pair<int32_t, int32_t> decoderSize;
    decoderSize.first = decodeSize;
    decoderSize.second = decodeSize;
    std::pair<int32_t, int32_t> filterSize;
    filterSize.first = filter;
    filterSize.second = filter;
    Ace::Napi::DrawableDecodeConfig decodeConfig = Ace::Napi::DrawableDecodeConfig(decoderSize, filterSize);
    return decodeConfig;
}

bool BundleResourceDrawableUtils::CheckFlag(int32_t flags)
{
    bool result = (static_cast<uint32_t>(flags) &
        static_cast<uint32_t>(ResourceFlag::GET_RESOURCE_INFO_WITH_DRAWABLE_DESCRIPTOR)) &&
        (static_cast<uint32_t>(flags) &
        static_cast<uint32_t>(ResourceFlag::GET_DRAWABLE_DESCRIPTOR_WITH_DECODE_SIZE));
    return result;
}
}
}
