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

#include "fa_service_connection.h"

#include "appexecfwk_errors.h"
#include "app_log_wrapper.h"
#include "fa_service_code.h"
#include "parcel.h"

namespace OHOS{
namespace AppExecFwk{

const std::u16string ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN = u"ohos.aafwk.IAtomicServiceStatusCallback";

FAServiceConnection::FAServiceConnection(const TargetAbilityInfo &targetAbilityInfo, 
    const AAFwk::Want &want, int32_t userId, int32_t *connectState )
{
    targetAbilityInfo_ = targetAbilityInfo;
    want_ = want;
    userId_ = userId;
    connectState_=connectState;
}

FAServiceConnection::FAServiceConnection(int32_t *connectState,sem_t *connectStateSem )
{
    connectState_=connectState;
    connectStateSem_= connectStateSem;
}

FAServiceConnection::~FAServiceConnection()
{
}

void FAServiceConnection::OnAbilityConnectDone(
    const AppExecFwk::ElementName &element, const sptr<IRemoteObject> &remoteObject, int32_t resultCode)
{   
    APP_LOGI("OnAbilityConnectDone start");
    if (resultCode != ERR_OK) {
        APP_LOGE("OnAbilityConnectDone resultCode = %{public}d", resultCode);
        return;
    }

    if (remoteObject == nullptr) {
        APP_LOGE("OnAbilityConnectDone resultCode is nullptr");
        return;
    }
    FARemoteObject_ =  remoteObject;
    *connectState_ = FAServiceConnectState::FA_SERVICE_CONNECTED;

    sem_post(connectStateSem_);
    APP_LOGI("OnAbilityConnectDone end");
}

void FAServiceConnection::OnAbilityDisconnectDone(const AppExecFwk::ElementName &element, int32_t resultCode)
{   
    *connectState_ = FAServiceConnectState::FA_SERVICE_DISCONNECTED;
    FARemoteObject_ = nullptr;

    sem_post(connectStateSem_);
    APP_LOGI("OnAbilityDisconnectDone end");
}

sptr<IRemoteObject> FAServiceConnection::GetIRemoteObject()
{
    return FARemoteObject_;
}

}  // namespace AppExecFwk
}  // namespace OHOS