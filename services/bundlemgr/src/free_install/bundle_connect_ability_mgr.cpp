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
#include "bundle_mgr_service.h"
#include "event_handler.h"
#include "event_runner.h"
#include "free_install_code.h"
#include "json_util.h"
#include "parcel.h"
#include "service_center_death_recipient.h"
#include "service_center_status_callback.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {
const std::u16string ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN = u"ohos.aafwk.IAtomicServiceStatusCallback";
const std::string serviceCenterBundleName = "com.ohos.hag.famanager";
const std::string serviceCenterAbilityName = "com.ohos.hag.famanager.HapInstallServiceAbility";
constexpr uint32_t FREE_INSTALL_DONE = 0;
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
constexpr uint32_t OUT_TIME = 30000;

BundleConnectAbilityMgr::BundleConnectAbilityMgr()
{
    runner_ = EventRunner::Create(true);
    if (runner_ == nullptr) {
        APP_LOGE("Create runner failed");
    } else {
        handler_ = std::make_shared<AppExecFwk::EventHandler>(runner_);
        if (handler_ == nullptr) {
            APP_LOGE("Create handler failed");
        }
    }
}

BundleConnectAbilityMgr::~BundleConnectAbilityMgr()
{
    if (handler_ != nullptr) {
        handler_.reset();
    }
    if (runner_ != nullptr) {
        runner_.reset();
    }
}

bool BundleConnectAbilityMgr::SilentInstallSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId)
{
    APP_LOGI("SilentInstallSafely");
    if (handler_ == nullptr) {
        SendCallBack(FreeInstallErrorCode::FREE_INSTALL_UNDEFINED_ERROR, want,
            userId, targetAbilityInfo.targetInfo.transactId);
        APP_LOGE("handler is null");
        return false;
    }
    auto SilentInstallSafelyFunc = [this, targetAbilityInfo, want, userId, callerToken]() {
        int32_t flag = ServiceCenterFunction::SERVICE_CENTER_CONNECT_SILENT_INSTALL;
        this->CheckReusableConnection(flag, targetAbilityInfo, want, userId, callerToken);
    };
    handler_->PostTask(SilentInstallSafelyFunc, targetAbilityInfo.targetInfo.transactId.c_str());
    return true;
}

bool BundleConnectAbilityMgr::UpgradeCheckSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId)
{
    APP_LOGI("UpgradeCheckSafely");
    if (handler_ == nullptr) {
        SendCallBack(FreeInstallErrorCode::FREE_INSTALL_UNDEFINED_ERROR, want,
            userId, targetAbilityInfo.targetInfo.transactId);
        APP_LOGE("handler is null");
        return false;
    }
    auto UpgradeCheckSafelyFunc = [this, targetAbilityInfo, want, userId, callerToken]() {
        int32_t flag = ServiceCenterFunction::SERVICE_CENTER_CONNECT_UPGRADE_CHECK;
        this->CheckReusableConnection(flag, targetAbilityInfo, want, userId, callerToken);
    };
    handler_->PostTask(UpgradeCheckSafelyFunc, targetAbilityInfo.targetInfo.transactId.c_str());
    return true;
}

bool BundleConnectAbilityMgr::UpgradeInstallSafely(const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    const sptr<IRemoteObject> &callerToken, int32_t userId)
{
    APP_LOGI("UpgradeInstallSafely");
    if (handler_ == nullptr) {
        SendCallBack(FreeInstallErrorCode::FREE_INSTALL_UNDEFINED_ERROR, want,
            userId, targetAbilityInfo.targetInfo.transactId);
        APP_LOGE("handler is null");
        return false;
    }
    auto UpgradeInstallSafelyFunc = [this, targetAbilityInfo, want, userId, callerToken]() {
        int32_t flag = ServiceCenterFunction::SERVICE_CENTER_CONNECT_UPGRADE_INSTALL;
        this->CheckReusableConnection(flag, targetAbilityInfo, want, userId, callerToken);
    };
    handler_->PostTask(UpgradeInstallSafelyFunc, targetAbilityInfo.targetInfo.transactId.c_str());
    return true;
}

bool BundleConnectAbilityMgr::CheckReusableConnection(int32_t flag,
    const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    int32_t userId, const sptr<IRemoteObject> &callerToken)
{
    APP_LOGI("CheckReusableConnection");
    Want serviceCenterWant;
    serviceCenterWant.SetElementName(serviceCenterBundleName, serviceCenterAbilityName);
    bool isConnectSuccess = ConnectAbility(serviceCenterWant, callerToken);
    if (!isConnectSuccess) {
        APP_LOGE("Fail to connect ServiceCenter");
        SendCallBack(FreeInstallErrorCode::FREE_INSTALL_CONNECT_ERROR, want,
            userId, targetAbilityInfo.targetInfo.transactId);
        return false;
    } else {
        SendRequest(flag, targetAbilityInfo, want, userId);
        return true;
    }
}

void BundleConnectAbilityMgr::DisconnectAbility()
{
    if (serviceCenterConnection_ != nullptr) {
        APP_LOGI("DisconnectAbility");
        bool result = abilityMgrProxy_->DisconnectAbility(serviceCenterConnection_);
        if (result != ERR_OK) {
            APP_LOGE("BundleConnectAbilityMgr::DisconnectAbility fail");
        }
    }
}

void BundleConnectAbilityMgr::WaitFormConnecting(std::unique_lock<std::mutex> &lock)
{
    APP_LOGI("ConnectAbility await start SERVICE_CENTER_CONNECTING");
    while (connectState_ == ServiceCenterConnectState::SERVICE_CENTER_CONNECTING) {
            cv_.wait(lock);
    }
    APP_LOGI("ConnectAbility await end SERVICE_CENTER_CONNECTING");
}

void BundleConnectAbilityMgr::WaitFormConnected(std::unique_lock<std::mutex> &lock)
{
    APP_LOGI("ConnectAbility await start SERVICE_CENTER_CONNECTED");
    while (connectState_ != ServiceCenterConnectState::SERVICE_CENTER_CONNECTED) {
        cv_.wait(lock);
    }
    APP_LOGI("ConnectAbility await end SERVICE_CENTER_CONNECTED");
}

bool BundleConnectAbilityMgr::ConnectAbility(const Want &want, const sptr<IRemoteObject> &callerToken)
{
    APP_LOGI("ConnectAbility start target bundle = %{public}s", want.GetBundle().c_str());
    std::unique_lock<std::mutex> lock(mutex_);
    APP_LOGI("ConnectAbility lock");
    if (connectState_ == ServiceCenterConnectState::SERVICE_CENTER_CONNECTING) {
        WaitFormConnecting(lock);
    } else if (connectState_ == ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED) {
        APP_LOGI("ConnectState_ == ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED");
        connectState_ = ServiceCenterConnectState::SERVICE_CENTER_CONNECTING;
        if (!GetAbilityMgrProxy()) {
            connectState_ = ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED;
            cv_.notify_all();
            connectState_ = ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED;
            return false;
        }
        serviceCenterConnection_ = new (std::nothrow) ServiceCenterConnection(connectState_,
            cv_, freeInstallParamsMap_);
        if (serviceCenterConnection_ == nullptr) {
            APP_LOGE("ServiceCenterConnection_ is nullptr");
            connectState_ = ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED;
            cv_.notify_all();
            connectState_ = ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED;
            return false;
        }
        APP_LOGI("ConnectAbility start");
        int result = abilityMgrProxy_->ConnectAbility(want, serviceCenterConnection_, callerToken);
        if (result == ERR_OK) {
            if (connectState_ != ServiceCenterConnectState::SERVICE_CENTER_CONNECTED) {
                APP_LOGI("ConnectAbility await start SERVICE_CENTER_CONNECTED");
                cv_.wait(lock);
                APP_LOGI("ConnectAbility await end SERVICE_CENTER_CONNECTED");
                serviceCenterRemoteObject_ = serviceCenterConnection_->GetRemoteObject();
            }
        } else {
            APP_LOGE("ConnectAbility fail result = %{public}d", result);
        }
    }

    APP_LOGI("ConnectAbility end");
    if (connectState_ == ServiceCenterConnectState::SERVICE_CENTER_CONNECTED) {
        return true;
    } else {
        APP_LOGE("ConnectAbility fail");
        connectState_ = ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED;
        return false;
    }
}

bool BundleConnectAbilityMgr::GetAbilityMgrProxy()
{
    if (abilityMgrProxy_ == nullptr) {
        abilityMgrProxy_ =
            iface_cast<AAFwk::IAbilityManager>(SystemAbilityHelper::GetSystemAbility(ABILITY_MGR_SERVICE_ID));
    }
    if ((abilityMgrProxy_ == nullptr) || (abilityMgrProxy_->AsObject() == nullptr)) {
        APP_LOGE("Failed to get system ability manager services ability");
        return false;
    }
    return true;
}

void BundleConnectAbilityMgr::SendCallBack(
    int32_t resultCode, const AAFwk::Want &want, int32_t userId, std::string transactId)
{
    APP_LOGI("SendCallBack");
    sptr<IRemoteObject> amsCallBack = GetAbilityManagerServiceCallBack(transactId);
    if (amsCallBack == nullptr) {
        APP_LOGE("Abilitity manager callback is null");
        DisconnectAbility();
        return;
    }

    MessageParcel data;
    if (!data.WriteInterfaceToken(ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN)) {
        APP_LOGE("Write interface token failed");
        return;
    }
    if (!data.WriteInt32(resultCode)) {
        APP_LOGE("Write result code failed");
        return;
    }
    if (!data.WriteParcelable(&want)) {
        APP_LOGE("Write want failed");
        return;
    }
    if (!data.WriteInt32(userId)) {
        APP_LOGE("Write userId failed");
        return;
    }
    MessageParcel reply;
    MessageOption option;
    
    if (amsCallBack->SendRequest(FREE_INSTALL_DONE, data, reply, option) != OHOS::NO_ERROR) {
        APP_LOGE("BundleConnectAbilityMgr::SendCallBack send request failed");
    }

    freeInstallParamsMap_.erase(transactId);
    if (freeInstallParamsMap_.size() == 0) {
        if (connectState_ == ServiceCenterConnectState::SERVICE_CENTER_CONNECTED) {
            APP_LOGI("Disconnect Ability.");
            DisconnectAbility();
        }
    }
}

void BundleConnectAbilityMgr::OnServiceCenterCall(std::string installResultStr)
{
    APP_LOGI("OnServiceCenterCall start, installResultStr = %{public}s", installResultStr.c_str());
    InstallResult installResult;
    if (!ParseInfoFromJsonStr(installResultStr.c_str(), installResult)) {
        APP_LOGE("Parse info from json fail");
        return;
    }
    APP_LOGI("OnServiceCenterCall, retCode = %{public}d", installResult.result.retCode);
    FreeInstallParams freeInstallParams;
    auto node = freeInstallParamsMap_.find(installResult.result.transactId);
    if (node == freeInstallParamsMap_.end()) {
        APP_LOGE("Can not find node in %{public}s function", __func__);
        return;
    }
    freeInstallParams = node->second;
    if (freeInstallParams.handler !=nullptr) {
        freeInstallParams.handler.reset();
    }
    uint32_t resultCode = installResult.result.retCode;
    if (resultCode == ServiceCenterResultCode::FREE_INSTALL_DOWNLOADING) {
        APP_LOGI("ServiceCenter is downloading, downloadSize = %{public}d, totalSize = %{public}d",
            installResult.progress.downloadSize, installResult.progress.totalSize);
        return;
    }
    APP_LOGI("serviceCenterFunction = %{public}d", freeInstallParams.serviceCenterFunction);
    SendCallBack(resultCode, freeInstallParams.want, freeInstallParams.userId,
        installResult.result.transactId);
    APP_LOGI("OnServiceCenterCall end");
}

void BundleConnectAbilityMgr::OutTimeMonitor(std::string transactId)
{
    APP_LOGI("OutTimeMonitor");
    FreeInstallParams freeInstallParams;
    auto node = freeInstallParamsMap_.find(transactId);
    if (node == freeInstallParamsMap_.end()) {
        APP_LOGE("Can not find node in %{public}s function", __func__);
        return;
    }
    freeInstallParams = node->second;
    std::shared_ptr<AppExecFwk::EventHandler> handler = freeInstallParams.handler;
    if (handler == nullptr) {
        APP_LOGE("OutTimeMonitor, handler is nullptr");
        return;
    }
    auto RegisterEventListenerFunc = [this, freeInstallParams, transactId]() {
        this->SendCallBack(FreeInstallErrorCode::FREE_INSTALL_SERVICE_CENTER_TIMEOUT,
            freeInstallParams.want, freeInstallParams.userId, transactId);
        APP_LOGI("RegisterEventListenerFunc");
    };
    handler->PostTask(RegisterEventListenerFunc, OUT_TIME, AppExecFwk::EventQueue::Priority::LOW);
}

void BundleConnectAbilityMgr::SendRequest(
    int32_t flag, const TargetAbilityInfo &targetAbilityInfo, const Want &want, int32_t userId)
{
    APP_LOGI("%{public}s", __func__);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_ASYNC);
    const std::string dataString = GetJsonStrFromInfo(targetAbilityInfo);
    APP_LOGI("TargetAbilityInfo - > ToJsonString : %{public}s", dataString.c_str());

    if (!data.WriteString16(Str8ToStr16(dataString))) {
        APP_LOGE("%{public}s failed to WriteParcelable targetAbilityInfo", __func__);
        SendCallBack(FreeInstallErrorCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId,
            targetAbilityInfo.targetInfo.transactId);
        return;
    }
    sptr<ServiceCenterStatusCallback> serviceCenterCallback = new ServiceCenterStatusCallback(weak_from_this());
    if (serviceCenterCallback == nullptr) {
        APP_LOGE("%{public}s failed to create serviceCenterCallback", __func__);
        SendCallBack(FreeInstallErrorCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId,
            targetAbilityInfo.targetInfo.transactId);
        return;
    }
    if (!data.WriteRemoteObject(serviceCenterCallback)) {
        APP_LOGE("%{public}s failed to WriteRemoteObject callbcak", __func__);
        SendCallBack(FreeInstallErrorCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId,
            targetAbilityInfo.targetInfo.transactId);
        return;
    }

    APP_LOGI("ServiceCenterRemoteObject->SendRequest");
    serviceCenterRemoteObject_ = serviceCenterConnection_->GetRemoteObject();
    if (serviceCenterRemoteObject_ == nullptr) {
        APP_LOGE("%{public}s failed to get remote object", __func__);
        SendCallBack(
            FreeInstallErrorCode::FREE_INSTALL_CONNECT_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
        return;
    }
    int32_t result = serviceCenterRemoteObject_->SendRequest(flag, data, reply, option);
    APP_LOGI("SendRequest result = %{public}d", result);
    if (result != ERR_OK) {
        APP_LOGE("Failed to sendRequest, result = %{public}d", result);
        SendCallBack(
            FreeInstallErrorCode::FREE_INSTALL_CONNECT_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
        return;
    }
    OutTimeMonitor(targetAbilityInfo.targetInfo.transactId);
}

void BundleConnectAbilityMgr::SendRequestForDispatcherVersion(
    int32_t flag, const TargetAbilityInfo &targetAbilityInfo, const Want &want, int32_t userId)
{
    APP_LOGI("Start to %{public}s", __func__);
    MessageParcel data;
    MessageParcel reply;
    MessageOption option(MessageOption::TF_ASYNC);
    const std::string dataString = GetJsonStrFromInfo(targetAbilityInfo);
    APP_LOGI("TargetAbilityInfo - > ToJsonString : %{public}s", dataString.c_str());

    if (!data.WriteString16(Str8ToStr16(dataString))) {
        APP_LOGE("%{public}s failed to WriteParcelable targetAbilityInfo", __func__);
        SendCallBack(FreeInstallErrorCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId,
            targetAbilityInfo.targetInfo.transactId);
        return;
    }

    APP_LOGI("ServiceCenterRemoteObject->SendRequest");
    serviceCenterRemoteObject_ = serviceCenterConnection_->GetRemoteObject();
    if (serviceCenterRemoteObject_ == nullptr) {
        APP_LOGE("%{public}s failed to get remote object", __func__);
        SendCallBack(
            FreeInstallErrorCode::FREE_INSTALL_CONNECT_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
        return;
    }
    int32_t result = serviceCenterRemoteObject_->SendRequest(flag, data, reply, option);
    APP_LOGI("SendRequest result = %{public}d", result);
    if (result != ERR_OK) {
        APP_LOGE("Failed to sendRequest, result = %{public}d", result);
        SendCallBack(
            FreeInstallErrorCode::FREE_INSTALL_CONNECT_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
        return;
    }
    OutTimeMonitor(targetAbilityInfo.targetInfo.transactId);
    std::string resultObj = reply.ReadString();
    DispatcherInfo dispatcherInfo;
    if (!ParseInfoFromJsonStr(resultObj.c_str(), dispatcherInfo)) {
        APP_LOGE("Parse info from json fail");
        return;
    }
}

sptr<IRemoteObject> BundleConnectAbilityMgr::GetAbilityManagerServiceCallBack(std::string transactId)
{
    APP_LOGI("GetAbilityManagerServiceCallBack");
    FreeInstallParams freeInstallParams;
    auto node = freeInstallParamsMap_.find(transactId);
    if (node == freeInstallParamsMap_.end()) {
        APP_LOGE("Can not find node in %{public}s function", __func__);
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
    targetAbilityInfo->version = std::to_string(innerBundleInfo.GetVersionCode());
    targetInfo->callingBundleNames = callingBundleNames;
    targetInfo->callingAppIds = callingAppids;
    return true;
}

void BundleConnectAbilityMgr::CallAbilityManager(
    int32_t resultCode, const Want &want, int32_t userId, const sptr<IRemoteObject> &callBack)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    if (!data.WriteInterfaceToken(ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN)) {
        APP_LOGE("Write interface token failed");
        return;
    }
    if (!data.WriteInt32(resultCode)) {
        APP_LOGE("Write result code failed");
        return;
    }
    if (!data.WriteParcelable(&want)) {
        APP_LOGE("Write want failed");
        return;
    }
    if (!data.WriteInt32(userId)) {
        APP_LOGE("Write userId failed");
        return;
    }

    if (callBack->SendRequest(FREE_INSTALL_DONE, data, reply, option) != OHOS::NO_ERROR) {
        APP_LOGE("BundleConnectAbilityMgr::CallAbilityManager SendRequest failed");
    }
}

bool BundleConnectAbilityMgr::CheckIsModuleNeedUpdate(
    InnerBundleInfo &innerBundleInfo, const Want &want, int32_t userId, const sptr<IRemoteObject> &callBack)
{
    APP_LOGI("GetModuleNeedUpdate = %{public}d", innerBundleInfo.IsModuleNeedUpdate(want.GetStringParam("moduleName")));
    if (innerBundleInfo.IsModuleNeedUpdate(want.GetStringParam("moduleName"))) {
        sptr<TargetAbilityInfo> targetAbilityInfo = new(std::nothrow) TargetAbilityInfo();
        if (targetAbilityInfo == nullptr) {
            APP_LOGE("Create targetAbilityInfo fail");
            return false;
        }
        sptr<TargetInfo> targetInfo = new(std::nothrow) TargetInfo();
        if (targetInfo == nullptr) {
            APP_LOGE("Create targetInfo fail");
            return false;
        }
        bool targetAbilityInfoResult = GetTargetAbilityInfo(want, innerBundleInfo, targetAbilityInfo, targetInfo);
        if (!targetAbilityInfoResult) {
            CallAbilityManager(FreeInstallErrorCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
        } else {
            sptr<FreeInstallParams> freeInstallParams = new(std::nothrow) FreeInstallParams();
            if (freeInstallParams == nullptr) {
                APP_LOGE("Create freeInstallParams fail");
                return false;
            }
            freeInstallParams->callback = callBack;
            freeInstallParams->want = want;
            freeInstallParams->userId = userId;
            freeInstallParams->serviceCenterFunction = ServiceCenterFunction::SERVICE_CENTER_CONNECT_UPGRADE_INSTALL;
            CreateHandlerForFreeInstallParams(*freeInstallParams);
            freeInstallParamsMap_.emplace(targetInfo->transactId, *freeInstallParams);
            APP_LOGI("QueryAbilityInfo UpgradeInstallSafely");
            this->UpgradeInstallSafely(*targetAbilityInfo, want, nullptr, userId);
        }
        return true;
    }
    APP_LOGI("Module is not need update");
    return false;
}

bool BundleConnectAbilityMgr::QueryAbilityInfo(const Want &want, int32_t flags,
    int32_t userId, AbilityInfo &abilityInfo, const sptr<IRemoteObject> &callBack)
{
    APP_LOGI("QueryAbilityInfo");
    std::string bundleName = want.GetElement().GetBundleName();
    std::string abilityName = want.GetElement().GetAbilityName();
    if (bundleName == "" || abilityName == "") {
        CallAbilityManager(FreeInstallErrorCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
        APP_LOGE("bundle name or ability name is null");
        return false;
    }
    std::shared_ptr<BundleMgrService> bms = DelayedSingleton<BundleMgrService>::GetInstance();
    std::shared_ptr<BundleDataMgr> bundleDataMgr_ = bms->GetDataMgr();
    InnerBundleInfo innerBundleInfo;
    bool innerBundleInfoResult = bundleDataMgr_->GetInnerBundleInfoWithFlags(bundleName,
        flags, innerBundleInfo, userId);
    bool abilityInfoResult = bundleDataMgr_->QueryAbilityInfo(want, flags, userId, abilityInfo);
    if (innerBundleInfoResult && abilityInfoResult) {
        bool isModuleNeedUpdate = CheckIsModuleNeedUpdate(innerBundleInfo, want, userId, callBack);
        if (!isModuleNeedUpdate) {
            CallAbilityManager(ServiceCenterResultCode::FREE_INSTALL_OK, want, userId, callBack);
        }
        return true;
    }
    sptr<FreeInstallParams> freeInstallParams = new(std::nothrow) FreeInstallParams();
    sptr<TargetAbilityInfo> targetAbilityInfo = new TargetAbilityInfo();
    sptr<TargetInfo> targetInfo = new TargetInfo();
    if (freeInstallParams == nullptr || targetAbilityInfo == nullptr || targetInfo == nullptr) {
        APP_LOGE("Create params fail");
        CallAbilityManager(FreeInstallErrorCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
        return false;
    }
    freeInstallParams->callback = callBack;
    freeInstallParams->want = want;
    freeInstallParams->userId = userId;
    bool targetAbilityInfoResult = GetTargetAbilityInfo(want, innerBundleInfo, targetAbilityInfo, targetInfo);
    if (!targetAbilityInfoResult) {
        CallAbilityManager(FreeInstallErrorCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
        return true;
    }
    CreateHandlerForFreeInstallParams(*freeInstallParams);
    freeInstallParams->serviceCenterFunction = ServiceCenterFunction::SERVICE_CENTER_CONNECT_SILENT_INSTALL;
    auto ret  = freeInstallParamsMap_.emplace(targetInfo->transactId, *freeInstallParams);
    if (!ret.second) {
        APP_LOGE("BundleConnectAbilityMgr::QueryAbilityInfo map emplace error");
    }
    APP_LOGI("QueryAbilityInfo SilentInstallSafely");
    this->SilentInstallSafely(*targetAbilityInfo, want, nullptr, userId);
    return false;
}

void BundleConnectAbilityMgr::UpgradeAtomicService(const Want &want, int32_t userId)
{
    APP_LOGI("UpgradeAtomicService");
    std::shared_ptr<BundleMgrService> bms = DelayedSingleton<BundleMgrService>::GetInstance();
    std::shared_ptr<BundleDataMgr> bundleDataMgr_ = bms->GetDataMgr();
    ElementName element = want.GetElement();
    std::string bundleName = element.GetBundleName();
    InnerBundleInfo innerBundleInfo;
    sptr<TargetAbilityInfo> targetAbilityInfo = new(std::nothrow) TargetAbilityInfo();
    if (targetAbilityInfo == nullptr) {
        APP_LOGI("Create targetAbilityInfo fail");
        return;
    }
    sptr<TargetInfo> targetInfo = new(std::nothrow) TargetInfo();
    if (targetInfo == nullptr) {
        APP_LOGI("Create targetInfo fail");
        return;
    }
    sptr<FreeInstallParams> freeInstallParams = new(std::nothrow) FreeInstallParams();
    if (freeInstallParams == nullptr) {
        APP_LOGI("Create freeInstallParams fail");
        return;
    }
    bundleDataMgr_->GetInnerBundleInfoWithFlags(bundleName, want.GetFlags(), innerBundleInfo, userId);
    GetTargetAbilityInfo(want, innerBundleInfo, targetAbilityInfo, targetInfo);
    freeInstallParams->want = want;
    freeInstallParams->userId = userId;
    freeInstallParams->serviceCenterFunction = ServiceCenterFunction::SERVICE_CENTER_CONNECT_UPGRADE_CHECK;
    CreateHandlerForFreeInstallParams(*freeInstallParams);
    freeInstallParamsMap_.emplace(targetInfo->transactId, *freeInstallParams);
    targetAbilityInfo->version = std::to_string(innerBundleInfo.GetVersionCode());
    this->UpgradeCheckSafely(*targetAbilityInfo, want, nullptr, userId);
}

void BundleConnectAbilityMgr::CreateHandlerForFreeInstallParams(FreeInstallParams &freeInstallParams)
{
    auto runner = EventRunner::Create(true);
    if (runner == nullptr) {
        APP_LOGE("Create runner failed");
    } else {
        freeInstallParams.handler = std::make_shared<AppExecFwk::EventHandler>(runner);
        if (freeInstallParams.handler == nullptr) {
            APP_LOGE("Create handler failed");
        }
    }
}
}  // namespace AppExecFwk
}  // namespace OHOS