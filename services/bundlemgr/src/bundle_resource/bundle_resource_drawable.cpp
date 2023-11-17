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

#include "bundle_resource_drawable.h"
#include "bundle_resource_image_info.h"
#include "drawable_descriptor.h"

namespace OHOS {
namespace AppExecFwk {
bool BundleResourceDrawable::GetIconResourceByDrawable(
    const uint32_t iconId,
    const int32_t density,
    std::shared_ptr<Global::Resource::ResourceManager> resourceManager,
    std::string &imageInfo)
{
    OHOS::Ace::Napi::DrawableDescriptor::DrawableType drawableType;
    Global::Resource::RState state;
    auto drawableDescriptor = Ace::Napi::DrawableDescriptorFactory::Create(
        iconId, resourceManager, state, drawableType, 0);
    if ((drawableDescriptor == nullptr) || (state != Global::Resource::SUCCESS)) {
        return false;
    }
    auto pixelMap = drawableDescriptor->GetPixelMap();
    if (pixelMap == nullptr) {
        return false;
    }
    BundleResourceImageInfo bundleResourceImageInfo;
    bundleResourceImageInfo.width = pixelMap->GetWidth();
    bundleResourceImageInfo.height = pixelMap->GetHeight();
    bundleResourceImageInfo.srcPixelFormat = static_cast<int32_t>(pixelMap->GetPixelFormat());
    bundleResourceImageInfo.pixelFormat = static_cast<int32_t>(pixelMap->GetPixelFormat());
    bundleResourceImageInfo.alphaType = static_cast<int32_t>(pixelMap->GetAlphaType());
    bundleResourceImageInfo.length = pixelMap->GetByteCount();
    uint8_t *data = const_cast<uint8_t*>(pixelMap->GetPixels());
    if (data != nullptr) {
        bundleResourceImageInfo.data = std::string(reinterpret_cast<char*>(data), bundleResourceImageInfo.length);
    }
    imageInfo = bundleResourceImageInfo.ToString();
    return true;
}

bool BundleResourceDrawable::GetIconResourceByDrawable(
    const uint32_t iconId,
    const int32_t density,
    std::shared_ptr<Global::Resource::ResourceManager> resourceManager,
    BundleResourceImageInfo &bundleResourceImageInfo)
{
    OHOS::Ace::Napi::DrawableDescriptor::DrawableType drawableType;
    Global::Resource::RState state;
    auto drawableDescriptor = Ace::Napi::DrawableDescriptorFactory::Create(
        iconId, resourceManager, state, drawableType, 0);
    if ((drawableDescriptor == nullptr) || (state != Global::Resource::SUCCESS)) {
        return false;
    }
    auto pixelMap = drawableDescriptor->GetPixelMap();
    if (pixelMap == nullptr) {
        return false;
    }
    bundleResourceImageInfo.width = pixelMap->GetWidth();
    bundleResourceImageInfo.height = pixelMap->GetHeight();
    bundleResourceImageInfo.srcPixelFormat = static_cast<int32_t>(pixelMap->GetPixelFormat());
    bundleResourceImageInfo.pixelFormat = static_cast<int32_t>(pixelMap->GetPixelFormat());
    bundleResourceImageInfo.alphaType = static_cast<int32_t>(pixelMap->GetAlphaType());
    bundleResourceImageInfo.length = pixelMap->GetByteCount();
    uint8_t *data = const_cast<uint8_t*>(pixelMap->GetPixels());
    if (data != nullptr) {
        bundleResourceImageInfo.data = std::string(reinterpret_cast<char*>(data), bundleResourceImageInfo.length);
    }
    return true;
}
} // AppExecFwk
} // OHOS
