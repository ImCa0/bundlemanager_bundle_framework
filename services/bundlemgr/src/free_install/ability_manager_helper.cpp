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

#include "ability_manager_helper.h"

#include "app_log_wrapper.h"
#include "iservice_registry.h"
#include "service_center_connection.h"
#include "system_ability_definition.h"

namespace OHOS {
namespace AppExecFwk {
bool AbilityManagerHelper::ConnectAbility(const Want &want, const sptr<IRemoteObject> &callerToken)
{
    count++;
    APP_LOGI("testtest count = %{public}d", count);
    if (count < 20) {
        APP_LOGI("testtest flag == true");
        return false;
    }
    APP_LOGI("ConnectAbility start target bundle = %{public}s", want.GetBundle().c_str());
    std::lock_guard<std::mutex> lock(mutex_);
    APP_LOGI("ConnectAbility lock");

    if (connectState_ == ConnectState::CONNECTING) {
        APP_LOGI("ConnectAbility await start ConnectState::CONNECTING");
        sem_t sem;
        sem_init(&sem, 0, 0);
        semList_.emplace_back(sem);
        sem_wait(&sem);
        APP_LOGI("ConnectAbility await end ConnectState::CONNECTING");
    } else if (connectState_ == ConnectState::DISCONNECTED) {
        connectState_ = ConnectState::CONNECTING;
        if (!GetAbilityMgrProxy()) {
            APP_LOGE("failed to get ability manager proxy!");
            return false;
        }
        sem_t sem;
        sem_init(&sem, 0, 0);
        sptr<ServiceCenterConnection> connection(new (std::nothrow) ServiceCenterConnection(connectState_, sem));
        int result = abilityMgr_->ConnectAbility(want, connection, callerToken);
        if (result == ERR_OK) {
            if (connectState_ != ConnectState::CONNECTED) {
                APP_LOGI("ConnectAbility await start ConnectState::DISCONNECTED");
                sem_wait(&sem);
                semList_.emplace_back(sem);
                remoteObject_ = connection->GetRemoteObject();
                if (remoteObject_ == nullptr) {
                    APP_LOGE("remoteObject_ is nullptr");
                }
                APP_LOGI("ConnectAbility await end ConnectState::DISCONNECTED");
            }
        } else {
            APP_LOGE("ConnectAbility fail result = %{public}d", result);
        }
    }

    PostAll();

    APP_LOGI("ConnectAbility end");
    if (connectState_ == ConnectState::CONNECTED) {
        return true;
    } else {
        connectState_ = ConnectState::DISCONNECTED;
        return false;
    }
}

void AbilityManagerHelper::PostAll()
{
    for (auto sem : semList_) {
        sem_post(&sem);
    }
    semList_.clear();
}

bool AbilityManagerHelper::GetAbilityMgrProxy()
{
    APP_LOGI("GetAbilityMgrProxy enter");
    if (abilityMgr_ == nullptr) {
        sptr<ISystemAbilityManager> systemAbilityManager =
            SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
        if (systemAbilityManager == nullptr) {
            APP_LOGE("Failed to get system ability mgr.");
            return false;
        }

        sptr<IRemoteObject> remoteObject = systemAbilityManager->GetSystemAbility(ABILITY_MGR_SERVICE_ID);
        if (remoteObject == nullptr) {
            APP_LOGE("Failed to get ability manager service.");
            return false;
        }

        abilityMgr_ = iface_cast<AAFwk::IAbilityManager>(remoteObject);
        if ((abilityMgr_ == nullptr) || (abilityMgr_->AsObject() == nullptr)) {
            APP_LOGE("Failed to get system ability manager services ability");
            return false;
        }

        // deathRecipient_ = (new (std::nothrow) AbilityManagerDeathRecipient());
        // if (deathRecipient_ == nullptr) {
        //     APP_LOGE("Failed to create AbilityManagerDeathRecipient");
        //     return false;
        // }
        // if (!abilityMgr_->AsObject()->AddDeathRecipient(deathRecipient_)) {
        //     APP_LOGE("Failed to add AbilityManagerDeathRecipient");
        // }
    }

    return true;
}

void AbilityManagerHelper::Clear()
{
    APP_LOGI("enter");
    std::lock_guard<std::mutex> lock(mutex_);

    // if ((abilityMgr_ != nullptr) && (abilityMgr_->AsObject() != nullptr)) {
    //     abilityMgr_->AsObject()->RemoveDeathRecipient(deathRecipient_);
    // }
    abilityMgr_ = nullptr;
}
}  // namespace AppExecFwk
}  // namespace OHOS