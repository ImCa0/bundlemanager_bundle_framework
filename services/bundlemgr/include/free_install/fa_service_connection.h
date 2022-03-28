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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_FA_SERVICE_CONNECTION_H
#define FOUNDATION_APPEXECFWK_SERVICES_FA_SERVICE_CONNECTION_H

#include "ability_connect_callback_stub.h"
#include "ohos/aafwk/content/want.h"
#include "target_ability_Info.h"

namespace OHOS{
namespace AppExecFwk{
class FAServiceConnection : public AAFwk::AbilityConnectionStub
{
public:
    FAServiceConnection(const TargetAbilityInfo &targetAbilityInfo, const sptr<IRemoteObject> &FARemoteObject,
                        const AAFwk::Want &want, int32_t userId,int32_t *connectState);
    virtual ~FAServiceConnection();
    /**
    * OnAbilityConnectDone, AbilityMs notify caller ability the result of connect.
    *
    * @param element, service ability's ElementName.
    * @param remoteObject,.the session proxy of service ability.
    * @param resultCode, ERR_OK on success, others on failure.
    */
    void OnAbilityConnectDone(
        const AppExecFwk::ElementName &element, const sptr<IRemoteObject> &remoteObject, int resultCode) override;

    /**
    * OnAbilityDisconnectDone, AbilityMs notify caller ability the result of disconnect.
    *
    * @param element, service ability's ElementName.
    * @param resultCode, ERR_OK on success, others on failure.
    */
    void OnAbilityDisconnectDone(const AppExecFwk::ElementName &element, int resultCode) override;

    /**
    * @brief Send  atomic service status callback to AMS
    * @param resultCode resultCode
    * @param want want
    * @param flags flags
    * @param userId userId
    * @return Returns  true if successfully  send message.
    */
    bool SendCallBack(int resultCode, const AAFwk::Want &want, int32_t userId, const sptr<IRemoteObject> &callBack);

    /**
     * @brief Convert FA service center code to installation free code
     * 
     * @param resultCode  FA service result code
     * @return Free install result code
     */
    // int TransformFACode(int resultCode);

private:
    TargetAbilityInfo targetAbilityInfo_;
    sptr<IRemoteObject> FARemoteObject_;
    AAFwk::Want want_;
    int32_t userId_;
    int32_t *connectState_;
};

}  //  namespace AppExecFwk
}  //  namespace OHOS

#endif  //  FOUNDATION_APPEXECFWK_SERVICES_FA_SERVICE_CONNECTION_H