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

#include "appexecfwk_errors.h"
#include "app_log_wrapper.h"
#include "fa_service_code.h"
#include "fa_service_connection.h"
#include "parcel.h"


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
    if (resultCode != ERR_OK) {
        APP_LOGE("OnAbilityConnectDone resultCode = %{public}d", resultCode);
        SendCallBack(FREE_INSTALL_UNDEFINED_ERROR, want_, userId_, callBack_);
        return;
    }

    if (remoteObject == nullptr) {
        APP_LOGE("OnAbilityConnectDone resultCode is nullptr");
        SendCallBack(FREE_INSTALL_UNDEFINED_ERROR, want_, userId_, callBack_);
        return;
    }

    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteParcelable(&targetAbilityInfo_)) {
        APP_LOGE("%{public}s failed to WriteParcelable targetAbilityInfo_ ", __func__);
        SendCallBack(FREE_INSTALL_UNDEFINED_ERROR, want_, userId_, callBack_);
        return;
    }

    int result = remoteObject->SendRequest(flag_, data, reply, option);

    APP_LOGI("SendRequest result = %{public}d", result);

    if (result != ERR_OK) {
        APP_LOGE("failed to sendRequest, result = %{public}d", result);
        SendCallBack(FREE_INSTALL_UNDEFINED_ERROR, want_, userId_, callBack_);
        return;
    }

    
    int32_t mgs = reply.ReadInt32();
    APP_LOGI("OnAbilityConnectDone , reply mgs = %{public}d" , mgs );
    //TODO: result code 

    if (flag_ == FA_SERVICE_CONNECT_SILENT_INSTALL) {
        SendCallBack(FREE_INSTALL_OK, want_, userId_, callBack_);
    } else if (flag_ == FA_SERVICE_CONNECT_UPGRADE_CHECK) {
        SendCallBack(FREE_INSTALL_OK, want_, userId_, callBack_);
    } else if (flag_ == APPEXECFWK_MODULE_UPGRADE_INSTALL) {
        SendCallBack(FREE_INSTALL_OK, want_, userId_, callBack_);
    } else {
        SendCallBack(FREE_INSTALL_UNDEFINED_ERROR, want_, userId_, callBack_);
    }
}

void FAServiceConnection::OnAbilityDisconnectDone(const AppExecFwk::ElementName &element, int resultCode)
{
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

int FAServiceConnection::TransformFACode(int resultCode)
{
    switch (resultCode) {
        case 0 :
            return FREE_INSTALL_OK;
        case -1 :    
            return FREE_INSTALL_QUERY_ERROR;
        case -2 :    
            return FREE_INSTALL_INTERNET_ERROR;
        case -3 :    
            return FREE_INSTALL_SERVICE_ERROR;
        case -4 :    
            return FREE_INSTALL_QUERY_ERROR;
        case -5 :    
            return FREE_INSTALL_INSTALL_ERROR;
        case -6 :    
            return FREE_INSTALL_TASK_BLOCK;
        case -7 :    
            return FREE_INSTALL_INSTALL_ERROR;
        case -8 :    
            return FREE_INSTALL_SERVICE_ERROR;
        case -9 :    
            return FREE_INSTALL_INSTALL_ERROR;
        case -10 :    
            return FREE_INSTALL_NOT_SUPPORT;
        case -11 :    
            return FREE_INSTALL_SERVICE_ERROR;
        case -901 :    
            return FREE_INSTALL_QUERY_ERROR_WITH_THIRD_PARTY;
        case 502 :    
            return FREE_INSTALL_DMS_ERROR;    
        case 0x800001 :    
            return FREE_INSTALL_SERVICE_ERROR;
        case 0x800002 :    
            return FREE_INSTALL_SERVICE_ERROR;
        case 0x820001 :    
            return FREE_INSTALL_SERVICE_ERROR;
        case 0x820101 :    
            return FREE_INSTALL_SERVICE_ERROR;
        case 0x820102 :    
            return FREE_INSTALL_SERVICE_ERROR;
        case 0x820103 :    
            return FREE_INSTALL_SERVICE_ERROR;
        case 0x820104 :    
            return FREE_INSTALL_SERVICE_ERROR;
        case 0x830107 :    
            return FREE_INSTALL_SERVICE_ERROR;
        case 0x820111 :    
            return FREE_INSTALL_QUERY_ERROR_WITH_THIRD_PARTY;
        case 29360176 :    
            return FREE_INSTALL_PERMISSION_ERROR ;
        case 29360128 :    
            return FREE_INSTALL_PARAM_ERROR ;
        default :
            return FREE_INSTALL_UNDEFINED_ERROR ;   
    }
}

}  // namespace AppExecFwk
}  // namespace OHOS