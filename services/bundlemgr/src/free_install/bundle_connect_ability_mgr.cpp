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
#include "service_center_status_callback.h"
#include "json_util.h"
#include "parcel.h"
#include "service_center_code.h"
#include "string_ex.h"
#include "task_dispatcher.h"
#include "task_dispatcher_context.h"

namespace OHOS {
namespace AppExecFwk {
const std::u16string ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN = u"ohos.aafwk.IAtomicServiceStatusCallback";
const std::string serviceCenterBundleName = "com.example.myapplication";
const std::string serviceCenterAbilityName = "com.example.myapplication.ServiceAbility";
constexpr uint32_t IAtomicServiceStatusCallback_ON_FREE_INSTALL_DONE = 0;
constexpr uint32_t CALLING_TYPE_HARMONY = 2;
constexpr uint32_t BIT_ONE_COMPATIBLE = 0;
constexpr uint32_t BIT_TWO_BACK_MODE = 1;
constexpr uint32_t BIT_THREE_CUSTOM = 0;
constexpr uint32_t BIT_ONE_FIVE_AZ_DEVICE = 0;
constexpr uint32_t BIT_ONE_SEVEN_SAME_BUNDLE = 0;
constexpr uint32_t BIT_TWO = 2;
constexpr uint32_t BIT_THREE = 4;
constexpr uint32_t BIT_FOUR = 8;
constexpr uint32_t BIT_FIVE = 16;
constexpr uint32_t BIT_SIX = 32;
constexpr uint32_t BIT_SEVEN = 64;
sptr<ServiceCenterStatusCallback> serviceCenterCallback;

BundleConnectAbilityMgr::BundleConnectAbilityMgr()
{
    connectState = ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED;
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
        int32_t flag = ServiceCenterFunction::SERVICE_CENTER_CONNECT_SILENT_INSTALL;
        bool result = RunnableFun(flag, targetAbilityInfo, want, userId, callerToken);
        return result;
    });
    auto task = ptrGlobalTaskDispatcher->AsyncDispatch(func);
    if (!task) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely Asunc task is nullptr");
        SendCallBack(
            ServiceCenterResultCode::FREE_INSTALL_CONNECT_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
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
        SendCallBack(
            ServiceCenterResultCode::FREE_INSTALL_CONNECT_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
        return false;
    }
    std::shared_ptr<Runnable> func = std::make_shared<Runnable>([&]() {
        int32_t flag = ServiceCenterFunction::SERVICE_CENTER_CONNECT_UPGRADE_CHECK;
        bool result = RunnableFun(flag, targetAbilityInfo, want, userId, callerToken);
        return result;
    });

    auto task = ptrGlobalTaskDispatcher->AsyncDispatch(func);
    if (!task) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely Async task is nullptr");
        SendCallBack(
            ServiceCenterResultCode::FREE_INSTALL_CONNECT_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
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
        SendCallBack(
            ServiceCenterResultCode::FREE_INSTALL_CONNECT_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
        return false;
    }

    std::shared_ptr<Runnable> func = std::make_shared<Runnable>([&]() {
        int32_t flag = ServiceCenterFunction::SERVICE_CENTER_CONNECT_UPGRADE_INSTALL;
        bool result = RunnableFun(flag, targetAbilityInfo, want, userId, callerToken);
        return result;
    });
    auto task = ptrGlobalTaskDispatcher->AsyncDispatch(func);
    if (!task) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeInstallSafely Asunc task is nullptr");
        SendCallBack(
            ServiceCenterResultCode::FREE_INSTALL_CONNECT_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
        return false;
    }
    APP_LOGI("end to create UpgradeInstallSafely");
    return true;
}

bool BundleConnectAbilityMgr::RunnableFun(int32_t flag, const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    int32_t userId, const sptr<IRemoteObject> &callerToken)
{
    if (!FARemoteObjectSendRequest(flag, targetAbilityInfo, want, userId)) {
        sptr<ServiceCenterConnection> mServiceCenterConnection = CreateConnection(targetAbilityInfo, want, userId);
        if (!mServiceCenterConnection) {
            APP_LOGE("fail to create ServiceCenterConnection");
            SendCallBack(ServiceCenterResultCode::FREE_INSTALL_CONNECT_ERROR, want, userId,
                targetAbilityInfo.targetInfo.transactId);
            return false;
        }
        bool isConnectSuccess = ConnectAbility(mServiceCenterConnection, callerToken);
        if (!isConnectSuccess) {
            APP_LOGE("fail to connect ServiceCenter");
            SendCallBack(ServiceCenterResultCode::FREE_INSTALL_CONNECT_ERROR, want, userId,
                targetAbilityInfo.targetInfo.transactId);
            return false;
        }
        if (connectState == ServiceCenterConnectState::SERVICE_CENTER_CONNECTED) {
            SendRequest(flag, targetAbilityInfo, want, userId);
            return true;
        }
        return false;
    }
    return true;
}

bool BundleConnectAbilityMgr::ConnectAbility(
    const sptr<OHOS::AAFwk::IAbilityConnection> &connect, const sptr<IRemoteObject> &callerToken)
{
    sptr<AAFwk::IAbilityManager> abilityMgrProxy =
        iface_cast<AAFwk::IAbilityManager>(SystemAbilityHelper::GetSystemAbility(ABILITY_MGR_SERVICE_ID));
    if ((abilityMgrProxy == nullptr) || (abilityMgrProxy->AsObject() == nullptr)) {
        APP_LOGE("fail to find the app mgr service to connect ability");
        return false;
    }
    connectState = ServiceCenterConnectState::SERVICE_CENTER_CONNECTING;
    Want serviceCenterWant;
    serviceCenterWant.SetElementName(serviceCenterBundleName, serviceCenterAbilityName);
    if (abilityMgrProxy->ConnectAbility(serviceCenterWant, connect, callerToken) != 0) {
        APP_LOGE("connect ability failed");
        connectState = ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED;
        return false;
    }
    APP_LOGI("connect ability success");
    return true;
}

void BundleConnectAbilityMgr::DisconnectAbility()
{
    if (mServiceCenterConnection_ != nullptr) {
        sptr<AAFwk::IAbilityManager> abilityMgrProxy =
            iface_cast<AAFwk::IAbilityManager>(SystemAbilityHelper::GetSystemAbility(ABILITY_MGR_SERVICE_ID));
        if ((abilityMgrProxy == nullptr) || (abilityMgrProxy->AsObject() == nullptr)) {
            APP_LOGE("fail to find the app mgr service to connect ability");
        }
        APP_LOGI("DisconnectAbility .");
        abilityMgrProxy->DisconnectAbility(mServiceCenterConnection_);
    }
}

sptr<ServiceCenterConnection> BundleConnectAbilityMgr::CreateConnection(
    const TargetAbilityInfo &targetAbilityInfo, const Want &want, int32_t userId)
{
    sptr<ServiceCenterConnection> mServiceCenterConnection = new ServiceCenterConnection(connectState, cv_);
    if (!mServiceCenterConnection) {
        APP_LOGE("fail to create ServiceCenterConnection");
        return nullptr;
    }
    mServiceCenterConnection_ = mServiceCenterConnection;
    return mServiceCenterConnection_;
}

bool BundleConnectAbilityMgr::SendCallBack(
    int32_t resultCode, const AAFwk::Want &want, int32_t userId, std::string transactId)
{
    sptr<IRemoteObject> amsCallBack = GetAMSCallBack(transactId);
    if (amsCallBack == nullptr) {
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

bool BundleConnectAbilityMgr::FARemoteObjectSendRequest(
    int32_t flag, const TargetAbilityInfo &targetAbilityInfo, const Want &want, int32_t userId)
{
    std::unique_lock<std::mutex> lock(mutex_);
    if (connectState == ServiceCenterConnectState::SERVICE_CENTER_CONNECTED && serviceCenterRemoteObject != nullptr) {
        SendRequest(flag, targetAbilityInfo, want, userId);
        return true;
    }

    if (connectState == ServiceCenterConnectState::SERVICE_CENTER_CONNECTING) {
        APP_LOGD("ServiceCenterConnectState :  ServiceCenterConnectState::SERVICE_CENTER_CONNECTING");
        cv_.wait(lock);
        APP_LOGD("ServiceCenterConnectState :  change from CONNECTING");
        if (connectState == ServiceCenterConnectState::SERVICE_CENTER_CONNECTED &&
            serviceCenterRemoteObject != nullptr) {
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
    FreeInstallParams freeInstallParams;
    auto node = freeInstallParamsMap_.find(installResult.result.transactId);
    if (node == freeInstallParamsMap_.end()) {
        return;
    }
    freeInstallParams = node->second;
    int32_t resultCode = installResult.result.retCode;
    if (resultCode == ServiceCenterResultCode::FREE_INSTALL_DOWNLOADING) {
        APP_LOGD("ServiceCenter is downloading, downloadSize = %{public}d ,totalSize = %{public}d ",
        installResult.progress.downloadSize, installResult.progress.totalSize);
        return;
    }
    std::string bundleName = freeInstallParams.want.GetElement().GetBundleName();
    std::string moduleName = freeInstallParams.want.GetStringParam("moduleName");
    std::shared_ptr<BundleMgrService> bms = DelayedSingleton<BundleMgrService>::GetInstance();
    APP_LOGD("OnFACall, freeInstallParams ServiceCenterFunction  = %{public}d ",
        freeInstallParams.serviceCenterFunction);
    if (resultCode == ServiceCenterResultCode::FREE_INSTALL_OK &&
        (freeInstallParams.serviceCenterFunction == ServiceCenterFunction::SERVICE_CENTER_CONNECT_SILENT_INSTALL ||
            freeInstallParams.serviceCenterFunction == ServiceCenterFunction::SERVICE_CENTER_CONNECT_UPGRADE_INSTALL)) {
        SendCallBack(ServiceCenterResultCode::FREE_INSTALL_OK, freeInstallParams.want, freeInstallParams.userId,
            installResult.result.transactId);
        if (freeInstallParamsMap_.erase(installResult.result.transactId) || freeInstallParamsMap_.size() == 0) {
            APP_LOGD("Disconnect Ability.");
            DisconnectAbility();
        }
        return;
    }
    APP_LOGD("OnFACall, end ");
}

void BundleConnectAbilityMgr::SendRequest(
    int32_t flag, const TargetAbilityInfo &targetAbilityInfo, const Want &want, int32_t userId)
{
    APP_LOGI("start to SendRequest");
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_ASYNC);
    const std::string dataString = GetJsonStrFromInfo(targetAbilityInfo);
    APP_LOGD("TargetAbilityInfo - > ToJsonString : %{public}s ", dataString.c_str());

    if (!data.WriteString16(Str8ToStr16(dataString))) {
        APP_LOGE("%{public}s failed to WriteParcelable targetAbilityInfo ", __func__);
        SendCallBack(ServiceCenterResultCode::FREE_INSTALL_PARCEABLE_ERROR, want, userId,
            targetAbilityInfo.targetInfo.transactId);
        return;
    }

    if (serviceCenterCallback == nullptr) {
        serviceCenterCallback = new ServiceCenterStatusCallback(weak_from_this());
    }
    if (flag != ServiceCenterFunction::SERVICE_CENTER_CONNECT_DISPATCHER_INFO) {
        if (!data.WriteRemoteObject(serviceCenterCallback)) {
            APP_LOGE("%{public}s failed to WriteRemoteObject callbcak ", __func__);
            SendCallBack(ServiceCenterResultCode::FREE_INSTALL_PARCEABLE_ERROR, want, userId,
                targetAbilityInfo.targetInfo.transactId);
            return;
        }
    }

    APP_LOGI("serviceCenterRemoteObject->SendRequest");

    serviceCenterRemoteObject = mServiceCenterConnection_->GetIRemoteObject();
    int32_t result = serviceCenterRemoteObject->SendRequest(flag, data, reply, option);

    if (serviceCenterRemoteObject == nullptr) {
        APP_LOGE("serviceCenterRemoteObject  is null");
    }

    APP_LOGI("SendRequest result = %{public}d", result);
    if (result != ERR_OK) {
        APP_LOGE("failed to sendRequest, result = %{public}d", result);
        SendCallBack(
            ServiceCenterResultCode::FREE_INSTALL_CONNECT_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
        return;
    }

    if (flag == ServiceCenterFunction::SERVICE_CENTER_CONNECT_DISPATCHER_INFO) {
        std::string resultObj = reply.ReadString();
        DispatcherInfo dispatcherInfo;
        if (!ParseInfoFromJsonStr(resultObj.c_str(), dispatcherInfo)) {
            APP_LOGE("Parse info from json fail ");
            return;
        }
    }
}

sptr<IRemoteObject> BundleConnectAbilityMgr::GetAMSCallBack(std::string transactId)
{
    APP_LOGI("start to GetAMSCallBack");
    FreeInstallParams freeInstallParams;
    auto node = freeInstallParamsMap_.find(transactId);
    if (node == freeInstallParamsMap_.end()) {
        return nullptr;
    }
    freeInstallParams = node->second;
    return freeInstallParams.callback;
}


void BundleConnectAbilityMgr::GetCallingInfo(InnerBundleInfo &innerBundleInfo,
    std::vector<std::string> &bundleNames, std::vector<std::string> &callingAppIds)
{
    bundleNames.emplace_back(innerBundleInfo.GetBundleName());
    callingAppIds.emplace_back(innerBundleInfo.GetBaseBundleInfo().appId);
}

bool ExistBundleNameInCallingBundles(std::string &bundleName, std::vector<std::string> &callingBundleNames)
{
    for (auto bundleNameItem : callingBundleNames) {
        if (bundleNameItem == bundleName) {
            return true;
        }
    }
    return false;
}

bool BundleConnectAbilityMgr::GetTargetAbilityInfo(const Want &want, InnerBundleInfo &innerBundleInfo,
    sptr<TargetAbilityInfo> &targetAbilityInfo, sptr<TargetInfo> &targetInfo)
{
    if (targetAbilityInfo == nullptr) {
        APP_LOGE("QueryAbilityInfo targetAbilityInfo is nullptr");
        return false;
    }
    ElementName element = want.GetElement();
    std::string bundleName = element.GetBundleName();
    std::string abilityName = element.GetAbilityName();
    std::string deviceId = element.GetDeviceID();
    std::vector<std::string> callingBundleNames;
    std::vector<std::string> callingAppids;
    targetAbilityInfo->targetExtSetting = want.GetStringParam("targetExtSetting");
    targetInfo->transactId = std::to_string(this->GetTransactId());
    targetInfo->bundleName = bundleName;
    targetInfo->moduleName = want.GetStringParam("moduleName");
    targetInfo->abilityName = abilityName;
    // make int from bits.
    targetInfo->flags = BIT_ONE_COMPATIBLE + BIT_TWO_BACK_MODE * BIT_TWO + BIT_THREE_CUSTOM * BIT_THREE +
                        deviceId.empty() * BIT_FOUR + BIT_ONE_FIVE_AZ_DEVICE * BIT_FIVE +
                        !ExistBundleNameInCallingBundles(bundleName, callingBundleNames) * BIT_SIX +
                        BIT_ONE_SEVEN_SAME_BUNDLE * BIT_SEVEN;
    targetInfo->callingUid = IPCSkeleton::GetCallingUid();
    targetInfo->callingAppType = CALLING_TYPE_HARMONY;
    targetAbilityInfo->targetInfo = *targetInfo;
    this->GetCallingInfo(innerBundleInfo, callingBundleNames, callingAppids);
    targetAbilityInfo->version = innerBundleInfo.GetVersionCode();
    targetInfo->callingBundleNames = callingBundleNames;
    targetInfo->callingAppIds = callingAppids;
    return true;
}

bool BundleConnectAbilityMgr::QueryAbilityInfo(const Want &want, int32_t flags,
    int32_t userId, AbilityInfo &abilityInfo, const sptr<IRemoteObject> &callBack)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    int32_t resultCode = ServiceCenterResultCode::FREE_INSTALL_OK;
    ElementName element = want.GetElement();
    std::string bundleName = element.GetBundleName();
    std::string abilityName = element.GetAbilityName();
    std::string deviceId = element.GetDeviceID();
    if (bundleName == "" || abilityName == "" || want.GetStringParam("moduleName") == "") {
        resultCode = ServiceCenterResultCode::FREE_INSTALL_PARAMS_ERROR;
    }
    std::shared_ptr<BundleMgrService> bms = DelayedSingleton<BundleMgrService>::GetInstance();
    std::shared_ptr<BundleDataMgr> bundleDataMgr_ = bms->GetDataMgr();
    InnerBundleInfo innerBundleInfo;
    sptr<TargetAbilityInfo> targetAbilityInfo = new TargetAbilityInfo();
    sptr<TargetInfo> targetInfo = new TargetInfo();
    sptr<FreeInstallParams> freeInstallParams = new FreeInstallParams();
    freeInstallParams->callback = callBack;
    freeInstallParams->want = want;
    freeInstallParams->userId = userId;
    bool getInnerBundleInfoWithFlags = bundleDataMgr_->GetInnerBundleInfoWithFlags(bundleName,
                                           flags, innerBundleInfo, userId);
    bool getTargetAbilityInfo = GetTargetAbilityInfo(want, innerBundleInfo, targetAbilityInfo, targetInfo);
    bool QueryAbilityInfo = bundleDataMgr_->QueryAbilityInfo(want, flags, userId, abilityInfo);
    if (!getInnerBundleInfoWithFlags || !getTargetAbilityInfo || !QueryAbilityInfo) {
        freeInstallParams->serviceCenterFunction = ServiceCenterFunction::SERVICE_CENTER_CONNECT_SILENT_INSTALL;
        freeInstallParamsMap_.emplace(targetInfo->transactId, *freeInstallParams);
        APP_LOGD("QueryAbilityInfo SilentInstallSafely");
        this->SilentInstallSafely(*targetAbilityInfo, want, nullptr, userId);
        return false;
    }
    APP_LOGD("GetModuleNeedUpdate %{public}d",
    innerBundleInfo.IsModuleNeedUpdate(want.GetStringParam("moduleName")));
    if (innerBundleInfo.IsModuleNeedUpdate(want.GetStringParam("moduleName"))) {
        freeInstallParams->serviceCenterFunction = ServiceCenterFunction::SERVICE_CENTER_CONNECT_UPGRADE_INSTALL;
        freeInstallParamsMap_.emplace(targetInfo->transactId, *freeInstallParams);
        APP_LOGD("QueryAbilityInfo UpgradeInstallSafely");
        this->UpgradeInstallSafely(*targetAbilityInfo, want, nullptr, userId);
        return true;
    }
    data.WriteInterfaceToken(ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN);
    data.WriteInt32(resultCode);
    data.WriteParcelable(&want);
    data.WriteInt32(userId);
    callBack->SendRequest(IAtomicServiceStatusCallback_ON_FREE_INSTALL_DONE, data, reply, option);
    return true;
}

void BundleConnectAbilityMgr::UpgradeAtomicService(const Want &want, int32_t userId)
{
    APP_LOGD("start UpgradeAtomicService");
    std::shared_ptr<BundleMgrService> bms = DelayedSingleton<BundleMgrService>::GetInstance();
    std::shared_ptr<BundleDataMgr> bundleDataMgr_ = bms->GetDataMgr();
    ElementName element = want.GetElement();
    std::string bundleName = element.GetBundleName();
    InnerBundleInfo innerBundleInfo;
    sptr<TargetAbilityInfo> targetAbilityInfo = new TargetAbilityInfo();
    sptr<TargetInfo> targetInfo = new TargetInfo();
    sptr<FreeInstallParams> freeInstallParams = new FreeInstallParams();
    bundleDataMgr_->GetInnerBundleInfoWithFlags(bundleName, want.GetFlags(), innerBundleInfo, userId);
    GetTargetAbilityInfo(want, innerBundleInfo, targetAbilityInfo, targetInfo);
    freeInstallParams->want = want;
    freeInstallParams->userId = userId;
    freeInstallParams->serviceCenterFunction = ServiceCenterFunction::SERVICE_CENTER_CONNECT_UPGRADE_CHECK;
    freeInstallParamsMap_.emplace(targetInfo->transactId, *freeInstallParams);
    targetAbilityInfo->version = innerBundleInfo.GetVersionCode();
    this->UpgradeCheckSafely(*targetAbilityInfo, want, nullptr, userId);
}

}  // namespace AppExecFwk
}  // namespace OHOS