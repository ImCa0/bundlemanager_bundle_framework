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

#ifndef FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_CORE_INCLUDE_ABILITY_PIXEL_MAP_PROXY_H
#define FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_CORE_INCLUDE_ABILITY_PIXEL_MAP_PROXY_H

#include "ability_pixel_map_interface.h"
#include "iremote_proxy.h"

namespace OHOS {
namespace AppExecFwk {
class AbilityPixelMapProxy : public IRemoteProxy<IAbilityPixelMap> {
public:
    explicit AbilityPixelMapProxy(const sptr<IRemoteObject>& object);
    virtual ~AbilityPixelMapProxy();

#ifdef BUNDLE_FRAMEWORK_GRAPHICS
    virtual std::shared_ptr<Media::PixelMap> GetAbilityPixelMapIcon(const std::string &bundleName,
        const std::string &abilityName) override;

    virtual std::shared_ptr<Media::PixelMap> GetAbilityPixelMapIcon(const std::string &bundleName,
        const std::string &moduleName, const std::string &abilityName) override;
#endif
private:
    bool SendTransactCmd(IAbilityPixelMap::Message code, MessageParcel& data, MessageParcel& reply);
    static inline BrokerDelegator<AbilityPixelMapProxy> delegator_;
};
} // AppExecFwk
} // OHOS

#endif // FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_CORE_INCLUDE_ABILITY_PIXEL_MAP_PROXY_H