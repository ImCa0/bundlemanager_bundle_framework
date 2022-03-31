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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_FA_SERVICE_CONNECTION_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_FA_SERVICE_CONNECTION_H

#include <semaphore.h>

#include "ability_connect_callback_stub.h"
#include "ohos/aafwk/content/want.h"
#include "target_ability_info.h"

namespace OHOS {
namespace AppExecFwk {
class FAServiceConnection : public AAFwk::AbilityConnectionStub {
public:
    FAServiceConnection(const TargetAbilityInfo &targetAbilityInfo, const AAFwk::Want &want,
            int32_t userId, int32_t *connectState);
    FAServiceConnection(int32_t *connectState, sem_t *connectStateSem);
    virtual ~FAServiceConnection();
    /**
     * OnAbilityConnectDone, AbilityMs notify caller ability the result of connect.
     * @param element Service ability's ElementName.
     * @param remoteObject The session proxy of service ability.
     * @param resultCode ERR_OK on success, others on failure.
     */
    void OnAbilityConnectDone(
        const AppExecFwk::ElementName &element, const sptr<IRemoteObject> &remoteObject, int32_t resultCode) override;

    /**
     * OnAbilityDisconnectDone, AbilityMs notify caller ability the result of disconnect.
     * @param element Service ability's ElementName.
     * @param resultCode ERR_OK on success, others on failure.
     */
    void OnAbilityDisconnectDone(const AppExecFwk::ElementName &element, int32_t resultCode) override;

    sptr<IRemoteObject> GetIRemoteObject();

private:
    TargetAbilityInfo targetAbilityInfo_;
    sptr<IRemoteObject> faRemoteObject;
    AAFwk::Want want_;
    int32_t userId_;
    int32_t *connectState_;
    sem_t *connectStateSem_;
};
}  //  namespace AppExecFwk
}  //  namespace OHOS
#endif  //  FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_FREE_INSTALL_FA_SERVICE_CONNECTION_H