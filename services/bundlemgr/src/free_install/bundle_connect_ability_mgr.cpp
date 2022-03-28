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

#include "bundle_connect_ability_mgr.h"

#include "app_log_wrapper.h"
#include "base_task_dispatcher.h"
#include "fa_service_code.h"
#include "fa_service_status_callback.h"
#include "map_of_iremote_object_and_transact_id.h"
#include "parcel.h"
#include "task_dispatcher.h"
#include "task_dispatcher_context.h"

namespace OHOS{
namespace AppExecFwk{

const std::u16string ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN = u"ohos.aafwk.IAtomicServiceStatusCallback";
const std::string FABundleName = "com.example.myapplication";
const std::string FAAbilityName = "com.example.myapplication.ServiceAbility";
constexpr uint32_t IAtomicServiceStatusCallback_ON_FREE_INSTALL_DONE = 0;

BundleConnectAbilityMgr::BundleConnectAbilityMgr()
{   
    connectState = FAServiceConnectState::FA_SERVICE_DISCONNECTED;
    APP_LOGI("");
}

BundleConnectAbilityMgr::~BundleConnectAbilityMgr()
{
    APP_LOGI("");
}

bool BundleConnectAbilityMgr::SilentInstallSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId, const sptr<IRemoteObject>  &callBack )
{
    APP_LOGI("start to create SilentInstallSafely");
    std::shared_ptr<TaskDispatcherContext> context = std::make_shared<TaskDispatcherContext>();
    TaskPriority defaultPriority = TaskPriority::DEFAULT;
    std::shared_ptr<TaskDispatcher> ptrGlobalTaskDispatcher = context->GetGlobalTaskDispatcher(defaultPriority);

    if (!ptrGlobalTaskDispatcher) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely ptrGlobalTaskDispatcher is nullptr");
        return false;
    }

    std::shared_ptr<Runnable> func = std::make_shared<Runnable>([&]() {
        int flag = FAServiceFunction::FA_SERVICE_CONNECT_SILENT_INSTALL;
        if (!FARemoteObjectSendRequest(flag,targetAbilityInfo,want,userId,callBack)) {
            sptr<FAServiceConnection> mFAServiceConnection = CreateConnection(targetAbilityInfo,
            callBack, want, userId);
            if (!mFAServiceConnection) {
                APP_LOGE("fail to create FAServiceConnection");
                SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
                return false;
            }
            bool isConnectSuccess = ConnectAbility(mFAServiceConnection, callerToken);
            if (!isConnectSuccess) {
                APP_LOGE("fail to connect FAService");
                SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
                return false;
            }
            SendRequest(flag,targetAbilityInfo,want,userId,callBack);
            return true;
        }
        return true;
    });
    auto task = ptrGlobalTaskDispatcher->AsyncDispatch(func);
    if (!task) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely Asunc task is nullptr");
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
        return false;
    }
    return true;
}

bool BundleConnectAbilityMgr::UpgradeCheckSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId, const sptr<IRemoteObject> &callBack)
{
    APP_LOGI("start to create UpgradeCheckSafely");
    std::shared_ptr<TaskDispatcherContext> context = std::make_shared<TaskDispatcherContext>();
    TaskPriority defaultPriority = TaskPriority::DEFAULT;
    std::shared_ptr<TaskDispatcher> ptrGlobalTaskDispatcher = context->GetGlobalTaskDispatcher(defaultPriority);

    if (!ptrGlobalTaskDispatcher) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely ptrGlobalTaskDispatcher is nullptr");
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
        return false;
    }

    std::shared_ptr<Runnable> func = std::make_shared<Runnable>([&]() {
        int flag = FAServiceFunction::FA_SERVICE_CONNECT_UPGRADE_CHECK;
        if (!FARemoteObjectSendRequest(flag,targetAbilityInfo,want,userId,callBack)) {
            sptr<FAServiceConnection> mFAServiceConnection = CreateConnection(targetAbilityInfo,
            callBack, want, userId);
            if (!mFAServiceConnection) {
                APP_LOGE("fail to create FAServiceConnection");
                SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
                return false;
            }
            bool isConnectSuccess = ConnectAbility(mFAServiceConnection, callerToken);
            if (!isConnectSuccess) {
                APP_LOGE("fail to connect FAService");
                SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
                return false;
            }
            SendRequest(flag,targetAbilityInfo,want,userId,callBack);
            return true;
        }
        return true;
    });

    auto task = ptrGlobalTaskDispatcher->AsyncDispatch(func);
    if (!task) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely Asunc task is nullptr");
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
        return false;
    }
    return true;
}

bool BundleConnectAbilityMgr::UpgradeInstallSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId, const sptr<IRemoteObject> &callBack)
{
    APP_LOGI("start to create UpgradeInstallSafely");

    int flag = FAServiceFunction::FA_SERVICE_CONNECT_UPGRADE_INSTALL;
    if (!FARemoteObjectSendRequest(flag,targetAbilityInfo,want,userId,callBack)) {
        sptr<FAServiceConnection> mFAServiceConnection = CreateConnection(targetAbilityInfo,
        callBack, want, userId);
        if (!mFAServiceConnection) {
            APP_LOGE("fail to create FAServiceConnection");
            SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
            return false;
        }
        bool isConnectSuccess = ConnectAbility(mFAServiceConnection, callerToken);
        if (!isConnectSuccess) {
            APP_LOGE("fail to connect FAService");
            SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
            return false;
        }
        SendRequest(flag,targetAbilityInfo,want,userId,callBack);
        return true;
    }
    return true;
}

bool BundleConnectAbilityMgr::ConnectAbility(const sptr<OHOS::AAFwk::IAbilityConnection> &connect, 
    const sptr<IRemoteObject> &callerToken)
{
    sptr<AAFwk::IAbilityManager> abilityMgrProxy =
        iface_cast<AAFwk::IAbilityManager>(SystemAbilityHelper::GetSystemAbility(ABILITY_MGR_SERVICE_ID));
    if ((abilityMgrProxy == nullptr) || (abilityMgrProxy->AsObject() == nullptr)) {
        APP_LOGE("fail to find the app mgr service to connect ability");
        return false;
    }
    connectState = FAServiceConnectState::FA_SERVICE_CONNECTING;
    Want FAWant;
    FAWant.SetElementName(FABundleName, FAAbilityName);
    if (abilityMgrProxy->ConnectAbility(FAWant, connect, callerToken) != 0) {
        APP_LOGE("connect ability failed");
        connectState = FAServiceConnectState::FA_SERVICE_DISCONNECTED;
        return false;
    }
    APP_LOGI("connect ability success");
    return true;
}

sptr<FAServiceConnection> BundleConnectAbilityMgr::CreateConnection(const TargetAbilityInfo &targetAbilityInfo,
    const sptr<IRemoteObject> &callBack, const Want &want, int32_t userId)
{
    sptr<FAServiceConnection> mFAServiceConnection = new FAServiceConnection(
        targetAbilityInfo, FARemoteObject, want, userId,&connectState);
    if (!mFAServiceConnection) {
        APP_LOGE("fail to create FAServiceConnection");
        return nullptr;
    }
    return mFAServiceConnection;
}

bool BundleConnectAbilityMgr::SendCallBack(
    int resultCode, const AAFwk::Want &want, int32_t userId, const sptr<IRemoteObject> &callBack)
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

bool BundleConnectAbilityMgr::FARemoteObjectSendRequest(int flag,const TargetAbilityInfo &targetAbilityInfo,
    const Want &want,int32_t userId,const sptr<IRemoteObject> &callBack)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (connectState == FAServiceConnectState::FA_SERVICE_CONNECTED 
        && FARemoteObject != nullptr) {
        SendRequest(flag,targetAbilityInfo,want,userId,callBack);
        return true;
    }

    if (connectState == FAServiceConnectState::FA_SERVICE_CONNECTING) {
        // TODO :  
        return false;
    }
    return false;
}

void BundleConnectAbilityMgr::OnFACall(InstallResult installResult){
    //std::shared_ptr<MapOfIRemoteObjectAndTransatId> AmsCallBackMap = DelayedSingleton<MapOfIRemoteObjectAndTransatId>::GetInstance();
    //const sptr<IRemoteObject> &amsCallBack = AmsCallBackMap->GetMap().find(installResult.result.transactId);
    //todo SendRequest 
}

void BundleConnectAbilityMgr::SendRequest(int flag,const TargetAbilityInfo &targetAbilityInfo,const Want &want,
    int32_t userId,const sptr<IRemoteObject> &callBack)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_SYNC);

    if (!data.WriteParcelable(&targetAbilityInfo)) {
        APP_LOGE("%{public}s failed to WriteParcelable targetAbilityInfo ", __func__);
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
        return;
    }

    // sptr<FAServiceStatusCallback> fACallback = new FAServiceStatusCallback(this);
    // if (!data.WriteParcelable(fACallback)) {
    //     APP_LOGE("%{public}s failed to WriteParcelable callbcak ", __func__);
    //     SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
    //     return;
    // }

    int result = FARemoteObject->SendRequest(flag, data, reply, option);

    APP_LOGI("SendRequest result = %{public}d", result);

    if (result != ERR_OK) {
        APP_LOGE("failed to sendRequest, result = %{public}d", result);
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
        return;
    }
   
    if (flag == FAServiceFunction::FA_SERVICE_CONNECT_DISPATCHER_INFO) {
        // TODO: 
        std::string resultObj = reply.ReadString();
       // APP_LOGI("SendRequest, reply resultObj = %{public}s" , resultObj);

    } else if (flag == FAServiceFunction::FA_SERVICE_CONNECT_SILENT_INSTALL) {
        SendCallBack(FAServiceResultCode::FREE_INSTALL_OK, want, userId, callBack);
    } else if (flag == FAServiceFunction::FA_SERVICE_CONNECT_UPGRADE_CHECK) {
        SendCallBack(FAServiceResultCode::FREE_INSTALL_OK, want, userId, callBack);
    } else if (flag == FAServiceFunction::FA_SERVICE_CONNECT_UPGRADE_INSTALL) {
        SendCallBack(FAServiceResultCode::FREE_INSTALL_OK, want, userId, callBack);
    } else {
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
    }
}

}  // namespace AppExecFwk
}  // namespace OHOS