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
#include "fa_service_connection.h"
#include "appexecfwk_errors.h"
#include "app_log_wrapper.h"
#include "parcel.h"
#include "fa_service_code.h"

namespace OHOS{
namespace AppExecFwk{

const std::u16string ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN = u"ohos.aafwk.IAtomicServiceStatusCallback";
constexpr uint32_t IAtomicServiceStatusCallback_ON_FREE_INSTALL_DONE = 0;

FAServiceConnection::FAServiceConnection(const TargetAbilityInfo &targetAbilityInfo, int flag,
    const sptr<IRemoteObject> &callBack, const AAFwk::Want &want, int32_t userId)
{
    targetAbilityInfo_ = targetAbilityInfo;
    flag_ = flag;
    callBack_ = callBack;
    want_ = want;
    userId_ = userId;
}

FAServiceConnection::~FAServiceConnection()
{
}

void FAServiceConnection::OnAbilityConnectDone(
    const AppExecFwk::ElementName &element, const sptr<IRemoteObject> &remoteObject, int resultCode)
{
    if (resultCode != ERR_OK)
    {
        APP_LOGE("OnAbilityConnectDone resultCode = %{public}d", resultCode);
        // TODO   AMS的 callBack
        SendCallBack(-1, want_, userId_, callBack_);
        return;
    }

    if (remoteObject == nullptr)
    {
        APP_LOGE("OnAbilityConnectDone resultCode is nullptr");
        SendCallBack(-2, want_, userId_, callBack_);
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteParcelable(&targetAbilityInfo_))
    {
        APP_LOGE("%{public}s failed to WriteParcelable targetAbilityInfo_ ", __func__);
        // TODO   AMS的 callBack
        SendCallBack(-1, want_, userId_, callBack_);
        return;
    }

    int result = remoteObject->SendRequest(1, data, reply, option);

    APP_LOGI("SendRequest result = %{public}d", result);

    if (result != ERR_OK)
    {
        APP_LOGE("failed to sendRequest, result = %{public}d", result);
        // TODO   AMS的 callBack
        SendCallBack(-1, want_, userId_, callBack_);
        return;
    }

    // int32_t mgs = reply.ReadInt32();
    // APP_LOGI("OnAbilityConnectDone , reply mgs = %{public}d" , mgs );

    if (flag_ == FA_SERVICE_CONNECT_SILENT_INSTALL)
    {SendCallBack(0, want_, userId_, callBack_);}
    else if (flag_ == FA_SERVICE_CONNECT_UPGRADE_CHECK)
    {SendCallBack(1, want_, userId_, callBack_);}
    else if (flag_ == APPEXECFWK_MODULE_UPGRADE_INSTALL)
    {SendCallBack(2, want_, userId_, callBack_);}
    else
    {
        // TODO   AMS的 callBack
        SendCallBack(-1, want_, userId_, callBack_);
    }
}

void FAServiceConnection::OnAbilityDisconnectDone(const AppExecFwk::ElementName &element, int resultCode)
{
    APP_LOGI("OnAbilityDisconnectDone end");
}

bool FAServiceConnection::SendCallBack(int resultCode, const AAFwk::Want &want,
                                       int32_t userId, const sptr<IRemoteObject> &callBack)
{
    // TODO
    MessageParcel data;
    if (!data.WriteInterfaceToken(ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN))
    {
        APP_LOGE("Write interface token failed.");
        return false;
    }
    if (!data.WriteInt32(resultCode))
    {
        APP_LOGE("Write result code error.");
        return false;
    }
    if (!data.WriteParcelable(&want))
    {
        APP_LOGE("want write failed.");
        return false;
    }
    if (!data.WriteInt32(userId))
    {
        APP_LOGE("Write userId error.");
        return false;
    }
    if (!data.WriteInt32(resultCode))
    {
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