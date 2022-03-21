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
#include "bundle_connect_ability_mgr.h"
#include "app_log_wrapper.h"
#include "base_task_dispatcher.h"
#include "task_dispatcher.h"
#include "task_dispatcher_context.h"
#include "fa_service_code.h"
#include "parcel.h"

namespace OHOS{
namespace AppExecFwk{

const std::u16string ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN = u"ohos.aafwk.IAtomicServiceStatusCallback";
const std::string FABundleName = "com.example.myapplication";
const std::string AbilityName = "com.example.myapplication.ServiceAbility";
constexpr uint32_t IAtomicServiceStatusCallback_ON_FREE_INSTALL_DONE = 0;

BundleConnectAbilityMgr::BundleConnectAbilityMgr()
{
    APP_LOGI("");
    // context = std::make_shared<TaskDispatcherContext>();
}

BundleConnectAbilityMgr::~BundleConnectAbilityMgr()
{
    APP_LOGI("");
    // context = nullptr;
}

bool BundleConnectAbilityMgr::SilentInstallSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId, const sptr<IRemoteObject>  &callBack )
{
    APP_LOGE("fail to create SilentInstallSafely");
    std::shared_ptr<TaskDispatcherContext> context = std::make_shared<TaskDispatcherContext>();
    TaskPriority defaultPriority = TaskPriority::DEFAULT;
    std::shared_ptr<TaskDispatcher> ptrGlobalTaskDispatcher = context->GetGlobalTaskDispatcher(defaultPriority);

    if (!ptrGlobalTaskDispatcher) {
        return false;
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely ptrGlobalTaskDispatcher is nullptr");
    }

    std::shared_ptr<Runnable> func = std::make_shared<Runnable>([&]() {
        // TODO  2. connectAbility

    sptr<FAServiceConnection> mFAServiceConnection = CreateConnection(targetAbilityInfo,
        FA_SERVICE_CONNECT_SILENT_INSTALL, callBack, want, userId);
    if (!mFAServiceConnection) {
        APP_LOGE("fail to create FAServiceConnection");
        // TODO callback
        SendCallBack(-1, want, userId, callBack);
        return false;
    }
    Want want_;
    want_.SetElementName(FABundleName, AbilityName);
    bool isConnectSuccess = ConnectAbility(want_, mFAServiceConnection, callerToken, userId);
    if (!isConnectSuccess) {
        APP_LOGE("fail to connect FAService");
        // TODO callback
        SendCallBack(-1, want, userId, callBack);

        return false;
    }

    return true;
    });
    auto task = ptrGlobalTaskDispatcher->AsyncDispatch(func);
    if (!task)
    {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely Asunc task is nullptr");
        SendCallBack(-1, want, userId, callBack);
        return false;
    }
    return true;
}

bool BundleConnectAbilityMgr::UpgradeCheckSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId, const sptr<IRemoteObject> &callBack)
{
    APP_LOGE("fail to create UpgradeCheckSafely");
    std::shared_ptr<TaskDispatcherContext> context = std::make_shared<TaskDispatcherContext>();
    TaskPriority defaultPriority = TaskPriority::DEFAULT;
    std::shared_ptr<TaskDispatcher> ptrGlobalTaskDispatcher = context->GetGlobalTaskDispatcher(defaultPriority);

    if (!ptrGlobalTaskDispatcher)
    {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely ptrGlobalTaskDispatcher is nullptr");
        SendCallBack(-1, want, userId, callBack);
        return false;
    }

    std::shared_ptr<Runnable> func = std::make_shared<Runnable>([&]()
    {
    sptr<FAServiceConnection> mFAServiceConnection = CreateConnection(targetAbilityInfo,
        FA_SERVICE_CONNECT_UPGRADE_CHECK, callBack, want, userId);
    if (!mFAServiceConnection) {
        APP_LOGE("fail to create FAServiceConnection");
        // TODO callback
        SendCallBack(-1, want, userId, callBack);
        return false;
    }
    Want want_;
    want_.SetElementName(FABundleName, AbilityName);
    bool isConnectSuccess = ConnectAbility(want_, mFAServiceConnection, callerToken, userId);
    if (!isConnectSuccess) {
        APP_LOGE("fail to connect FAService");
        // TODO callback
        SendCallBack(-1, want, userId, callBack);
        return false;
    }
        return true;
    });
    auto task = ptrGlobalTaskDispatcher->AsyncDispatch(func);
    if (!task)
    {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely Asunc task is nullptr");
        SendCallBack(-1, want, userId, callBack);
        return false;
    }
    return true;
}

bool BundleConnectAbilityMgr::UpgradeInstallSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId, const sptr<IRemoteObject> &callBack)
{
    APP_LOGE("fail to create UpgradeInstallSafely");
    sptr<FAServiceConnection> mFAServiceConnection = CreateConnection(targetAbilityInfo,
        APPEXECFWK_MODULE_UPGRADE_INSTALL, callBack, want, userId);
    if (!mFAServiceConnection)
    {
        APP_LOGE("fail to create FAServiceConnection");
        // TODO callback
        SendCallBack(-1, want, userId, callBack);
        return false;
    }
    Want want_;
    want_.SetElementName(FABundleName, AbilityName);
    bool isConnectSuccess = ConnectAbility(want_, mFAServiceConnection, callerToken, userId);
    if (!isConnectSuccess)
    {
        APP_LOGE("fail to connect FAService");
        // TODO callback
        SendCallBack(-2, want, userId, callBack);

        return false;
    }
    return true;
}

bool BundleConnectAbilityMgr::ConnectAbility(const Want &want,
    const sptr<OHOS::AAFwk::IAbilityConnection> &connect, const sptr<IRemoteObject> &callerToken, int32_t userId)
{
    sptr<AAFwk::IAbilityManager> abilityMgrProxy =
        iface_cast<AAFwk::IAbilityManager>(SystemAbilityHelper::GetSystemAbility(ABILITY_MGR_SERVICE_ID));
    if ((abilityMgrProxy == nullptr) || (abilityMgrProxy->AsObject() == nullptr))
    {
        APP_LOGE("fail to find the app mgr service to connect ability");
        return false;
    }
    if (abilityMgrProxy->ConnectAbility(want, connect, callerToken, userId) != 0)
    {
        APP_LOGE("connect ability failed");
        return false;
    }
    APP_LOGE("connect ability success");
    return true;
}

sptr<FAServiceConnection> BundleConnectAbilityMgr::CreateConnection(const TargetAbilityInfo &targetAbilityInfo,
    int32_t flag, const sptr<IRemoteObject> &callBack, const Want &want, int32_t userId)
{
    sptr<FAServiceConnection> mFAServiceConnection = new FAServiceConnection(
        targetAbilityInfo, flag, callBack, want, userId);
    if (!mFAServiceConnection)
    {
        APP_LOGE("fail to create FAServiceConnection");
        return nullptr;
    }
    return mFAServiceConnection;
}

bool BundleConnectAbilityMgr::SendCallBack(
    int resultCode, const AAFwk::Want &want, int32_t userId, const sptr<IRemoteObject> &callBack)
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