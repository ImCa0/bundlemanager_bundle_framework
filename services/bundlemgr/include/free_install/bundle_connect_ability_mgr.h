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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_BUNDLE_CONNECT_ABILITY_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_BUNDLE_CONNECT_ABILITY_H

#include <iremote_broker.h>
#include <mutex>
#include <semaphore.h>
#include <string>

#include "ability_connect_callback_interface.h"
#include "ability_manager_interface.h"
#include "fa_service_connection.h"
#include "free_install_params_map.h"
#include "install_result.h"
#include "ohos/aafwk/content/want.h"
#include "system_ability_definition.h"
#include "system_ability_helper.h"

namespace OHOS {
namespace AppExecFwk {
class BundleConnectAbilityMgr : public std::enable_shared_from_this<BundleConnectAbilityMgr> {
public:
    BundleConnectAbilityMgr();
    ~BundleConnectAbilityMgr();

    /**
     * @brief Compatibility interfaces.
     * @param targetAbilityInfo Indicates the information which will be send to FA service.
     * @param want Indicates the information of the need start ability.
     * @param callerToken Caller form extension token.
     * @param userId Designation User ID.
     * @return Returns true if create async task successfully called; returns false otherwise.
     */
    bool GetDispatcherVersion(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
        const sptr<IRemoteObject> &callerToken, int32_t userId);

    /**
     * @brief Notify the FA service center to start the installation free process.
     * @param targetAbilityInfo Indicates the information which will be send to FA service.
     * @param want Indicates the information of the need start ability.
     * @param callerToken Caller form extension token.
     * @param userId Designation User ID.
     * @return Returns true if create async task successfully called; returns false otherwise.
     */
    bool SilentInstallSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
        const sptr<IRemoteObject> &callerToken, int32_t userId);

    /**
     * @brief Notify the FA service center to check for updates.
     * @param targetAbilityInfo Indicates the information  which will be send to FA service.
     * @param want Indicates the information of the need start ability.
     * @param callerToken Caller form extension token.
     * @param userId Designation User ID.
     * @return Returns true if create async task successfully called; returns false otherwise.
     */
    bool UpgradeCheckSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
        const sptr<IRemoteObject> &callerToken, int32_t userId);

    /**
     * @brief Notify the FA service center to install new ability.
     * @param targetAbilityInfo Indicates the information  which will be send to FA service.
     * @param want Indicates the information of the need start ability.
     * @param callerToken Caller form extension token.
     * @param userId Designation User ID.
     * @return Returns true if create async task successfully called; returns false otherwise.
     */
    bool UpgradeInstallSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
        const sptr<IRemoteObject> &callerToken, int32_t userId);

    /**
     * @brief Connecte FA service center
     * @param connect Indicates the callback object when the FA service is connected.
     * @param callerToken Caller form extension token.
     * @return Returns true if successfully connected to FA service center; returns false otherwise.
     */
    bool ConnectAbility(const sptr<OHOS::AAFwk::IAbilityConnection> &connect,
        const sptr<IRemoteObject> &callerToken);

    /**
     * @brief Disconnect FA service center
     */
    void DisconnectAbility();

    /**
     * @brief Create the connection for FA service center.
     * @param targetAbilityInfo Indicates the information  which will be send to FA service.
     * @param want Indicates the information of the need start ability.
     * @param userId Designation User ID.
     * @return FAServiceConnection
     */
    sptr<FAServiceConnection>  CreateConnection(const TargetAbilityInfo &targetAbilityInfo,
        const Want &want, int32_t userId);

    /**
     * @brief Send atomic service status callback to ability manager service
     * @param resultCode The result code to ability manager service call back
     * @param want Indicates the information of the need start ability.
     * @param userId Designation User ID.
     * @param transactId The key of  ability manager service Call Back Map
     * @return Returns  true if successfully  send message.
     */
    bool SendCallBack(int32_t resultCode, const Want &want, int32_t userId,  std::string transactId);

    /**
     * @brief Send param to FA service
     * @param flag Indicates FA service function
     * @param targetAbilityInfo Indicates the information of the FAability.
     * @param want Indicates the information of the need start ability.
     * @param userId Designation User ID.
     * @return Returns true if successfully Send request with FA RemoteObject
     */
    bool FARemoteObjectSendRequest(int32_t flag, const TargetAbilityInfo &targetAbilityInfo,
        const Want &want, int32_t userId);

    /**
     * @brief Executed when a FA service callback is retrieved
     * @param installResult The json string of InstallResult
     */
    void OnFACall(std::string installResult);

    /**
     * @brief Determine whether there are reusable connection
     * @param flag Indicates FA service function
     * @param targetAbilityInfo Indicates the information of the FAability.
     * @param want Indicates the information of the need start ability.
     * @param userId Designation User ID.
     * @param callerToken Caller form extension token.
     * @return Returns true if successfully Send request with FA RemoteObject
     */
    bool RunnableFun(int32_t flag, const TargetAbilityInfo &targetAbilityInfo,
        const Want &want, int32_t userId, const sptr<IRemoteObject> &callerToken);

    /**
     * @brief Send request with FA RemoteObject;
     * @param flag Indicates FA service function
     * @param targetAbilityInfo  Indicates the information of the FAability.
     * @param want Indicates the information of the need start ability.
     * @param userId Designation User ID.
     */
    void SendRequest(int32_t flag, const TargetAbilityInfo &targetAbilityInfo, const Want &want,
        int32_t userId);

    /**
     * @brief Get the ability manager service Call Back Map object
     * @return Return a map, key is transactId,value is ability manager service callBack
     */
    std::shared_ptr<FreeInstallParamsMap>  GetAmsCallBackMap();

   /**
    * @brief Get the ability manager service Call Back with transactId
    * @param transactId  The key of ability manager service callback.
    * @return Return the Indicates callback to be invoked for return ability manager service the operation result.
    */
    sptr<IRemoteObject> GetAMSCallBack(std::string transactId);

    sptr<IRemoteObject> FARemoteObject;
    int32_t connectState;

private:
    std::mutex mutex_;
    std::shared_ptr<FreeInstallParamsMap> freeInstallParamsMap_;
    sptr<FAServiceConnection> mFAServiceConnection_;
    sem_t connectStateSem_;
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_BUNDLE_CONNECT_ABILITY_H
