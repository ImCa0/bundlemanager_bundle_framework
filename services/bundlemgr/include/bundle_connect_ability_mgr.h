/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_BUNDLE_CONNECT_ABILITY_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_BUNDLE_CONNECT_ABILITY_H

#include <iremote_broker.h>
#include <string>
#include "ohos/aafwk/content/want.h"
#include "system_ability_helper.h"
#include "system_ability_definition.h"
#include "ability_connect_callback_interface.h"
#include "ability_manager_interface.h"
#include "fa_service_connection.h"

namespace OHOS{
namespace AppExecFwk {
class BundleConnectAbilityMgr{
public:
    BundleConnectAbilityMgr();
    ~BundleConnectAbilityMgr();

    /** 
     * @brief Notify the FA service center to start the installation free process.
     * @return Returns true if create async task successfully called; returns false otherwise.
     */
    bool SilentInstallSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
        const sptr<IRemoteObject> &callerToken, int32_t userId, const sptr<IRemoteObject>  &callBack);

    /**
     * @brief Notify the FA service center to check for updates.
     * @return Returns true if create async task successfully called; returns false otherwise.
     */
    bool UpgradeCheckSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
        const sptr<IRemoteObject> &callerToken, int32_t userId, const sptr<IRemoteObject>  &callBack);

    /**
     * @brief  Notify the FA service center to install new ability.
     * @return Returns true if create async task successfully called; returns false otherwise.
     */
    bool UpgradeInstallSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
        const sptr<IRemoteObject> &callerToken, int32_t userId, const sptr<IRemoteObject>  &callBack);

    /**
     * @brief  Connecte FA service center
     * @return Returns true if successfully connected to FA service center; returns false otherwise. 
     */
    bool ConnectAbility(const Want &want, const sptr<OHOS::AAFwk::IAbilityConnection> &connect,
        const sptr<IRemoteObject> &callerToken, int32_t userId);

    /**
     * @brief Create the connection for FA service center.
     * @return FAServiceConnection
     */
    sptr<FAServiceConnection>  CreateConnection(const TargetAbilityInfo &targetAbilityInfo,
        int32_t flag, const sptr<IRemoteObject>  &callBack, const Want &want, int32_t userId);

    /**
     * @brief Send  atomic service status callback to AMS
     * @param resultCode result cod.
     * @param want want.
     * @param flags flags.
     * @param userId userId.
     * @return Returns  true if successfully  send message.
     */
    bool SendCallBack(int resultCode, const Want &want, int32_t userId, const sptr<IRemoteObject>  &callBack);
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_BUNDLE_CONNECT_ABILITY_H
