/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_ABILITY_PIXEL_MAP_CLIENT_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_ABILITY_PIXEL_MAP_CLIENT_H

#include "ability_pixel_map_interface.h"
#include "ability_pixel_map_proxy.h"
#include "bundle_mgr_interface.h"

namespace OHOS {
namespace AppExecFwk {
class AbilityPixelMapClient {
public:
    AbilityPixelMapClient();
    virtual ~AbilityPixelMapClient();

#ifdef BUNDLE_FRAMEWORK_GRAPHICS
    std::shared_ptr<Media::PixelMap> GetAbilityPixelMapIcon(const std::string &bundleName,
        const std::string &abilityName);

    std::shared_ptr<Media::PixelMap> GetAbilityPixelMapIcon(const std::string &bundleName,
        const std::string &moduleName, const std::string &abilityName);
#endif

private:
    ErrCode Connect();

    std::mutex mutex_;
    sptr<IBundleMgr> bundleMgr_ = nullptr;
    sptr<IAbilityPixelMap> abilityPixelMapProxy_ = nullptr;
};
} // AppExecFwk
} // OHOS
#endif // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_ABILITY_PIXEL_MAP_CLIENT_H