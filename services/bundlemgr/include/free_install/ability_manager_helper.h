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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_ABILITY_MANAGER_HELPER_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_ABILITY_MANAGER_HELPER_H

#include <string>

#include "ability_connect_callback_interface.h"
#include "ability_manager_interface.h"
// #include "ability_manager_death_recipient.h"
#include "singleton.h"

namespace OHOS {
namespace AppExecFwk {
class AbilityManagerHelper : public DelayedSingleton<AbilityManagerHelper> {
public:
    AbilityManagerHelper() {}

    virtual ~AbilityManagerHelper() {}

    int ConnectAbility(const AAFwk::Want &want, const sptr<IRemoteObject> &callerToken);

    void Clear();
private:
    bool GetAbilityMgrProxy();

    int count = 0;

    std::mutex mutex_;
    sptr<AAFwk::IAbilityManager> abilityMgr_;
    // sptr<AbilityManagerDeathRecipient> deathRecipient_;
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_ABILITY_MANAGER_HELPER_H