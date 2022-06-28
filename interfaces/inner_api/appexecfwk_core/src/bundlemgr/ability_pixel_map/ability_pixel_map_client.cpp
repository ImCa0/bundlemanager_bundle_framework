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

#include "ability_pixel_map_client.h"

#include "app_log_wrapper.h"
#include "bundle_mgr_interface.h"
#include "bundle_mgr_proxy.h"

#include "iservice_registry.h"
#include "system_ability_definition.h"

namespace OHOS {
namespace AppExecFwk {
AbilityPixelMapClient::AbilityPixelMapClient()
{
    APP_LOGI("create AbilityPixelMapClient");
}

AbilityPixelMapClient::~AbilityPixelMapClient()
{
    APP_LOGI("destory AbilityPixelMapClient");
}

#ifdef BUNDLE_FRAMEWORK_GRAPHICS
std::shared_ptr<Media::PixelMap> AbilityPixelMapClient::GetAbilityPixelMapIcon(const std::string &bundleName,
    const std::string &abilityName)
{
    ErrCode result = Connect();
    if (result != ERR_OK) {
        APP_LOGE("failed to connect");
        return nullptr;
    }

    return abilityPixelMapProxy_->GetAbilityPixelMapIcon(bundleName, abilityName);
}

std::shared_ptr<Media::PixelMap> AbilityPixelMapClient::GetAbilityPixelMapIcon(const std::string &bundleName,
    const std::string &moduleName, const std::string &abilityName)
{
    ErrCode result = Connect();
    if (result != ERR_OK) {
        APP_LOGE("failed to connect");
        return nullptr;
    }

    return abilityPixelMapProxy_->GetAbilityPixelMapIcon(bundleName, moduleName, abilityName);
}
#endif

ErrCode AbilityPixelMapClient::Connect()
{
    APP_LOGI("connect begin");
    std::lock_guard<std::mutex> lock(mutex_);
    if (bundleMgr_ == nullptr) {
        sptr<ISystemAbilityManager> systemAbilityManager =
            SystemAbilityManagerClient::GetInstance().GetSystemAbilityManager();
        if (systemAbilityManager == nullptr) {
            APP_LOGE("failed to get system ability manager");
            return ERR_APPEXECFWK_SERVICE_NOT_CONNECTED;
        }

        sptr<IRemoteObject> remoteObject_ = systemAbilityManager->GetSystemAbility(BUNDLE_MGR_SERVICE_SYS_ABILITY_ID);
        if (remoteObject_ == nullptr || (bundleMgr_ = iface_cast<IBundleMgr>(remoteObject_)) == nullptr) {
            APP_LOGE("failed to get bundle mgr service remote object");
            return ERR_APPEXECFWK_SERVICE_NOT_CONNECTED;
        }
    }

    if (abilityPixelMapProxy_ == nullptr) {
        abilityPixelMapProxy_ = bundleMgr_->GetAbilityPixelMapProxy();
        if ((abilityPixelMapProxy_ == nullptr) || (abilityPixelMapProxy_->AsObject() == nullptr)) {
            APP_LOGE("failed to get bundle abilityPixelMap proxy");
            return ERR_APPEXECFWK_SERVICE_NOT_CONNECTED;
        }
    }
    APP_LOGI("connect end");
    return ERR_OK;
}
} // AppExecFwk
} // OHOS