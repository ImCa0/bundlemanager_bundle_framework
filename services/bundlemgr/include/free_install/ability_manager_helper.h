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

#include <list>
#include <semaphore.h>
#include <string>

#include "ability_connect_callback_interface.h"
#include "ability_manager_interface.h"
// #include "ability_manager_death_recipient.h"
#include "singleton.h"

namespace OHOS {
namespace AppExecFwk {
enum ConnectState {
    DISCONNECTED = 0,
    CONNECTING = 1,
    CONNECTED = 2
};

class AbilityManagerHelper : public DelayedSingleton<AbilityManagerHelper> {
public:
    AbilityManagerHelper() {}

    virtual ~AbilityManagerHelper() {}

    bool ConnectAbility(const AAFwk::Want &want, const sptr<IRemoteObject> &callerToken);

    void Clear();

    sptr<IRemoteObject> GetRemoteObject() {
        return remoteObject_;
    }
private:
    bool GetAbilityMgrProxy();
    void PostAll();
    ConnectState connectState_ = ConnectState::DISCONNECTED;
    std::list<sem_t> semList_;
    // sem_t sem_;

    int count = 0;

    std::mutex mutex_;
    std::mutex semListmutex_;
    sptr<AAFwk::IAbilityManager> abilityMgr_;
    sptr<IRemoteObject> remoteObject_ = nullptr;
    // sptr<AbilityManagerDeathRecipient> deathRecipient_;
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_ABILITY_MANAGER_HELPER_H