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
#include "bundle_mgr_service.h"
#include "fa_service_code.h"
#include "fa_service_status_callback.h"
#include "json_util.h"
#include "parcel.h"
#include "string_ex.h"
#include "task_dispatcher.h"
#include "task_dispatcher_context.h"

namespace OHOS {
namespace AppExecFwk {
const std::u16string ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN = u"ohos.aafwk.IAtomicServiceStatusCallback";
const std::string FABundleName = "com.example.myapplication";
const std::string FAAbilityName = "com.example.myapplication.ServiceAbility";
constexpr uint32_t IAtomicServiceStatusCallback_ON_FREE_INSTALL_DONE = 0;
sptr<FAServiceStatusCallback> fACallback;

BundleConnectAbilityMgr::BundleConnectAbilityMgr()
{
    connectState = FAServiceConnectState::FA_SERVICE_DISCONNECTED;
    sem_init(&connectStateSem_, 0, 0);
}

BundleConnectAbilityMgr::~BundleConnectAbilityMgr()
{
}

bool BundleConnectAbilityMgr::GetDispatcherVersion(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId)
{
    return true;
}

bool BundleConnectAbilityMgr::SilentInstallSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId)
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
        int32_t flag = FAServiceFunction::FA_SERVICE_CONNECT_SILENT_INSTALL;
        bool result = RunnableFun(flag, targetAbilityInfo, want, userId, callerToken);
        return result;
    });
    auto task = ptrGlobalTaskDispatcher->AsyncDispatch(func);
    if (!task) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely Asunc task is nullptr");
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR,
            want, userId, targetAbilityInfo.targetInfo.transactId);
        return false;
    }
    return true;
}

bool BundleConnectAbilityMgr::UpgradeCheckSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId)
{
    APP_LOGI("start to create UpgradeCheckSafely");
    std::shared_ptr<TaskDispatcherContext> context = std::make_shared<TaskDispatcherContext>();
    TaskPriority defaultPriority = TaskPriority::DEFAULT;
    std::shared_ptr<TaskDispatcher> ptrGlobalTaskDispatcher = context->GetGlobalTaskDispatcher(defaultPriority);

    if (!ptrGlobalTaskDispatcher) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely ptrGlobalTaskDispatcher is nullptr");
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR,
            want, userId, targetAbilityInfo.targetInfo.transactId);
        return false;
    }

    std::shared_ptr<Runnable> func = std::make_shared<Runnable>([&]() {
        int32_t flag = FAServiceFunction::FA_SERVICE_CONNECT_UPGRADE_CHECK;
        bool result = RunnableFun(flag, targetAbilityInfo, want, userId, callerToken);
        return result;
    });

    auto task = ptrGlobalTaskDispatcher->AsyncDispatch(func);
    if (!task) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely Asunc task is nullptr");
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR,
            want, userId, targetAbilityInfo.targetInfo.transactId);
        return false;
    }
    return true;
}

bool BundleConnectAbilityMgr::UpgradeInstallSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId)
{
    APP_LOGI("start to create UpgradeInstallSafely");
    std::shared_ptr<TaskDispatcherContext> context = std::make_shared<TaskDispatcherContext>();
    TaskPriority defaultPriority = TaskPriority::DEFAULT;
    std::shared_ptr<TaskDispatcher> ptrGlobalTaskDispatcher = context->GetGlobalTaskDispatcher(defaultPriority);

    if (!ptrGlobalTaskDispatcher) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely ptrGlobalTaskDispatcher is nullptr");
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR,
            want, userId, targetAbilityInfo.targetInfo.transactId);
        return false;
    }

    std::shared_ptr<Runnable> func = std::make_shared<Runnable>([&]() {
        int32_t flag = FAServiceFunction::FA_SERVICE_CONNECT_UPGRADE_INSTALL;
        bool result = RunnableFun(flag, targetAbilityInfo, want, userId, callerToken);
        return result;
    });
    auto task = ptrGlobalTaskDispatcher->AsyncDispatch(func);
    if (!task) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeInstallSafely Asunc task is nullptr");
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR,
            want, userId, targetAbilityInfo.targetInfo.transactId);
        return false;
    }
    return true;
}

bool BundleConnectAbilityMgr::RunnableFun(int32_t flag, const TargetAbilityInfo &targetAbilityInfo,
    const Want &want, int32_t userId, const sptr<IRemoteObject> &callerToken)
    {
        if (!FARemoteObjectSendRequest(flag, targetAbilityInfo, want, userId)) {
            sptr<FAServiceConnection> mFAServiceConnection = CreateConnection(targetAbilityInfo,
                want, userId);
            if (!mFAServiceConnection) {
                APP_LOGE("fail to create FAServiceConnection");
                SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR,
                    want, userId, targetAbilityInfo.targetInfo.transactId);
                return false;
            }
            bool isConnectSuccess = ConnectAbility(mFAServiceConnection, callerToken);
            if (!isConnectSuccess) {
                APP_LOGE("fail to connect FAService");
                SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR,
                    want, userId, targetAbilityInfo.targetInfo.transactId);
                return false;
            }

            if (connectState == FAServiceConnectState::FA_SERVICE_CONNECTING) {
                APP_LOGD("FAServiceConnectState :  FAServiceConnectState::FA_SERVICE_CONNECTING");
                sem_wait(&connectStateSem_);
                APP_LOGD("FAServiceConnectState :  change from CONNECTING");
            }

            if (connectState == FAServiceConnectState::FA_SERVICE_CONNECTED) {
                SendRequest(flag, targetAbilityInfo, want, userId);
                return true;
            }
            return false;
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

void BundleConnectAbilityMgr::DisconnectAbility()
{
    if (mFAServiceConnection_ != nullptr) {
        sptr<AAFwk::IAbilityManager> abilityMgrProxy =
        iface_cast<AAFwk::IAbilityManager>(SystemAbilityHelper::GetSystemAbility(ABILITY_MGR_SERVICE_ID));
        if ((abilityMgrProxy == nullptr) || (abilityMgrProxy->AsObject() == nullptr)) {
            APP_LOGE("fail to find the app mgr service to connect ability");
        }
        APP_LOGI("DisconnectAbility .");
        abilityMgrProxy->DisconnectAbility(mFAServiceConnection_);
    }
}

sptr<FAServiceConnection> BundleConnectAbilityMgr::CreateConnection(const TargetAbilityInfo &targetAbilityInfo,
    const Want &want, int32_t userId)
{
    sptr<FAServiceConnection> mFAServiceConnection = new FAServiceConnection(&connectState, &connectStateSem_);
    if (!mFAServiceConnection) {
        APP_LOGE("fail to create FAServiceConnection");
        return nullptr;
    }
    mFAServiceConnection_ = mFAServiceConnection;
    return mFAServiceConnection_;
}

bool BundleConnectAbilityMgr::SendCallBack(
    int32_t resultCode, const AAFwk::Want &want, int32_t userId, std::string transactId)
{
    APP_LOGD("SendCallBack : send result to ams");
    sptr<IRemoteObject> amsCallBack = GetAMSCallBack(transactId);
    if (amsCallBack == nullptr) {
        APP_LOGW("failed to SendCallBack , amsCallBack is null .");
        DisconnectAbility();
        return false;
    }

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
    MessageParcel reply;
    MessageOption option;
    amsCallBack->SendRequest(IAtomicServiceStatusCallback_ON_FREE_INSTALL_DONE, data, reply, option);
    return true;
}

bool BundleConnectAbilityMgr::FARemoteObjectSendRequest(int32_t flag,
    const TargetAbilityInfo &targetAbilityInfo, const Want &want, int32_t userId)
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (connectState == FAServiceConnectState::FA_SERVICE_CONNECTED
        && FARemoteObject != nullptr) {
        SendRequest(flag, targetAbilityInfo, want, userId);
        return true;
    }

    if (connectState == FAServiceConnectState::FA_SERVICE_CONNECTING) {
        APP_LOGD("FAServiceConnectState :  FAServiceConnectState::FA_SERVICE_CONNECTING");
        sem_wait(&connectStateSem_);
        APP_LOGD("FAServiceConnectState :  change from CONNECTING");
        if (connectState == FAServiceConnectState::FA_SERVICE_CONNECTED
            && FARemoteObject != nullptr) {
            SendRequest(flag, targetAbilityInfo, want, userId);
            return true;
        }
        return false;
    }
    return false;
}

void BundleConnectAbilityMgr::OnFACall(std::string installResultStr)
{
    APP_LOGD("OnFACall  start ");
    APP_LOGD("OnFACall , installResultStr = %{public}s ", installResultStr.c_str());
    InstallResult installResult;
    if (!ParseInfoFromJsonStr(installResultStr.c_str(), installResult)) {
        APP_LOGE("Parse info from json fail ");
        return;
    }
    APP_LOGD("OnFACall, retCode = %{public}d ", installResult.result.retCode);
    std::shared_ptr<FreeInstallParamsMap> freeInstallParamsMap =
    DelayedSingleton<FreeInstallParamsMap>::GetInstance();
    FreeInstallParams freeInstallParams;
    freeInstallParamsMap->GetFreeInstallParams(installResult.result.transactId, freeInstallParams);
    APP_LOGD("OnFACall, freeInstallParamsMap size  = %{public}d ", freeInstallParamsMap->GetFreeInstallParamsMapSize());
    int32_t resultCode = installResult.result.retCode;
    if (resultCode == FAServiceResultCode::FREE_INSTALL_DOWNLOADING) {
        APP_LOGD("FAService is downloading, downloadSize = %{public}d ,totalSize = %{public}d ",
            installResult.progress.downloadSize, installResult.progress.totalSize);
        return;
    }
    std::string bundleName = freeInstallParams.want.GetElement().GetBundleName();
    std::string moduleName = freeInstallParams.want.GetStringParam("moduleName");
    std::shared_ptr<BundleMgrService> bms = DelayedSingleton<BundleMgrService>::GetInstance();
    APP_LOGD("OnFACall, freeInstallParams faServiceFunction  = %{public}d ", freeInstallParams.faServiceFunction);
    if (resultCode == FAServiceResultCode::FREE_INSTALL_OK&&
        (freeInstallParams.faServiceFunction == FAServiceFunction::FA_SERVICE_CONNECT_SILENT_INSTALL||
        freeInstallParams.faServiceFunction == FAServiceFunction::FA_SERVICE_CONNECT_UPGRADE_INSTALL)) {
        bms->GetDataMgr()->SetApplicationNeedUpdate(bundleName, moduleName, false);
        SendCallBack(FAServiceResultCode::FREE_INSTALL_OK, freeInstallParams.want,
            freeInstallParams.userId, installResult.result.transactId);
        freeInstallParamsMap->RemoveFreeInstallParamsMap(installResult.result.transactId);
        if (freeInstallParamsMap->GetFreeInstallParamsMapSize() == 0) {
            APP_LOGD("Disconnect Ability.");
            DisconnectAbility();
        }
        return;
    }
    if (resultCode == FAServiceResultCode::FREE_INSTALL_OK&&
        freeInstallParams.faServiceFunction == FAServiceFunction::FA_SERVICE_CONNECT_UPGRADE_CHECK) {
        bms->GetDataMgr()->SetApplicationNeedUpdate(bundleName, moduleName, false);
    }
    APP_LOGD("OnFACall, end ");
}

void BundleConnectAbilityMgr::SendRequest(int32_t flag, const TargetAbilityInfo &targetAbilityInfo,
    const Want &want, int32_t userId)
{
    APP_LOGI("start to SendRequest");
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_ASYNC);
    const std::string  dataString = GetJsonStrFromInfo(targetAbilityInfo);
    APP_LOGD("TargetAbilityInfo - > ToJsonString : %{public}s ", dataString.c_str());

    if (!data.WriteString16(Str8ToStr16(dataString))) {
        APP_LOGE("%{public}s failed to WriteParcelable targetAbilityInfo ", __func__);
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR,
            want, userId, targetAbilityInfo.targetInfo.transactId);
        return;
    }

    if (fACallback == nullptr) {
        fACallback = new FAServiceStatusCallback(weak_from_this());
    }
    if (flag != FAServiceFunction::FA_SERVICE_CONNECT_DISPATCHER_INFO) {
        if (!data.WriteRemoteObject(fACallback)) {
            APP_LOGE("%{public}s failed to WriteRemoteObjectmote callbcak ", __func__);
            SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR,
                want, userId, targetAbilityInfo.targetInfo.transactId);
            return;
        }
    }

    APP_LOGI("FARemoteObject->SendRequest");

    FARemoteObject = mFAServiceConnection_ -> GetIRemoteObject();
    int32_t result = FARemoteObject->SendRequest(flag, data, reply, option);

    if (FARemoteObject == nullptr) {
        APP_LOGE("FARemoteObject  is null");
    }

    APP_LOGI("SendRequest result = %{public}d", result);
    if (result != ERR_OK) {
        APP_LOGE("failed to sendRequest, result = %{public}d", result);
        SendCallBack(FAServiceResultCode::FREE_INSTALL_UNDEFINED_ERROR,
            want, userId, targetAbilityInfo.targetInfo.transactId);
        return;
    }

    if (flag == FAServiceFunction::FA_SERVICE_CONNECT_DISPATCHER_INFO) {
        std::string resultObj = reply.ReadString();
        DispatcherInfo dispatcherInfo;
        if (!ParseInfoFromJsonStr(resultObj.c_str(), dispatcherInfo)) {
            APP_LOGE("Parse info from json fail ");
            return;
        }
    }
}

std::shared_ptr<FreeInstallParamsMap>  BundleConnectAbilityMgr::GetAmsCallBackMap()
{
    APP_LOGI("start to GetAmsCallBackMap");
    if (freeInstallParamsMap_ == nullptr) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (freeInstallParamsMap_ == nullptr) {
            std::shared_ptr<FreeInstallParamsMap> freeInstallParamsMap =
            DelayedSingleton<FreeInstallParamsMap>::GetInstance();
            if (freeInstallParamsMap == nullptr) {
                APP_LOGE("failed to GetFreeInstallParamsMap");
            }
            freeInstallParamsMap_ = freeInstallParamsMap;
        }
    }
    return freeInstallParamsMap_;
}

sptr<IRemoteObject> BundleConnectAbilityMgr::GetAMSCallBack(std::string transactId)
{
    APP_LOGI("start to GetAMSCallBack");
    if (freeInstallParamsMap_ == nullptr) {
        GetAmsCallBackMap();
    }
    FreeInstallParams freeInstallParams;
    freeInstallParamsMap_->GetFreeInstallParams(transactId, freeInstallParams);
    return freeInstallParams.callback;
}
}  // namespace AppExecFwk
}  // namespace OHOS