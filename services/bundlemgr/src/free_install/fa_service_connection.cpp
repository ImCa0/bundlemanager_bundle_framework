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
constexpr uint32_t IAtomicServiceStatusCallback_ON_FREE_INSTALL_DONE = 0;

FAServiceConnection::FAServiceConnection(const TargetAbilityInfo &targetAbilityInfo, 
    const sptr<IRemoteObject> &FARemoteObject, const AAFwk::Want &want, int32_t userId,
    int32_t *connectState )
{
    targetAbilityInfo_ = targetAbilityInfo;
    FARemoteObject_ = FARemoteObject;
    want_ = want;
    userId_ = userId;
    connectState_=connectState;
}

FAServiceConnection::~FAServiceConnection()
{
}

void FAServiceConnection::OnAbilityConnectDone(
    const AppExecFwk::ElementName &element, const sptr<IRemoteObject> &remoteObject, int resultCode)
{
    if (resultCode != ERR_OK) {
        APP_LOGE("OnAbilityConnectDone resultCode = %{public}d", resultCode);
        // SendCallBack(FREE_INSTALL_UNDEFINED_ERROR, want_, userId_, callBack_);
        return;
    }

    if (remoteObject == nullptr) {
        APP_LOGE("OnAbilityConnectDone resultCode is nullptr");
        // SendCallBack(FREE_INSTALL_UNDEFINED_ERROR, want_, userId_, callBack_);
        return;
    }
    FARemoteObject_ =  remoteObject;
    *connectState_ = FAServiceConnectState::FA_SERVICE_CONNECTED;
}

void FAServiceConnection::OnAbilityDisconnectDone(const AppExecFwk::ElementName &element, int resultCode)
{   
    *connectState_ = FAServiceConnectState::FA_SERVICE_DISCONNECTED;
    FARemoteObject_ = nullptr;
    APP_LOGI("OnAbilityDisconnectDone end");
}

bool FAServiceConnection::SendCallBack(int resultCode, const AAFwk::Want &want,
                                       int32_t userId, const sptr<IRemoteObject> &callBack)
{
    MessageParcel data;
    if (!data.WriteInterfaceToken(ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN)) {
        APP_LOGE("Write interface token failed.");
        return false;
    }
    if (!data.WriteInt32(resultCode)) {
        APP_LOGE("Write result code error.");
        return false;
    }
    if (!data.WriteParcelable(&want)) {
        APP_LOGE("want write failed.");
        return false;
    }
    if (!data.WriteInt32(userId)) {
        APP_LOGE("Write userId error.");
        return false;
    }
    if (!data.WriteInt32(resultCode)) {
        APP_LOGE("Write resultCode error.");
        return false;
    }
    MessageParcel reply;
    MessageOption option;
    callBack->SendRequest(IAtomicServiceStatusCallback_ON_FREE_INSTALL_DONE, data, reply, option);
    return true;
}

}  // namespace AppExecFwk
}  // namespace OHOS