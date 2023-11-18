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

#ifndef FOUNDATION_BUNDLEMANAGER_BUNDLE_FRAMEWORK_SERVICES_BUNDLEMGR_BUNDLE_RESOURCE_IMAGE_INFO_H
#define FOUNDATION_BUNDLEMANAGER_BUNDLE_FRAMEWORK_SERVICES_BUNDLEMGR_BUNDLE_RESOURCE_IMAGE_INFO_H

#include <string>

#include "pixel_map.h"

namespace OHOS {
namespace AppExecFwk {
struct BundleResourceImageInfo {
    int32_t width = 0;
    int32_t height = 0;
    int32_t srcPixelFormat = 0;
    int32_t pixelFormat = 0;
    int32_t alphaType = 0;
    int32_t length = 0;
    std::string data;
    std::string ToString() const;
    bool FromString(const std::string &imageInfo);
    bool BundleResourceImageInfoToPixelMap(std::shared_ptr<Media::PixelMap> &pixelMap);
    bool PixelMapToBundleResourceImageInfo(const std::shared_ptr<Media::PixelMap> pixelMap);
};
} // AppExecFwk
} // OHOS
#endif // FOUNDATION_BUNDLEMANAGER_BUNDLE_FRAMEWORK_SERVICES_BUNDLEMGR_BUNDLE_RESOURCE_IMAGE_INFO_H
