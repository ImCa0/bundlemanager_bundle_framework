#include "app_log_wrapper.h"
#include "base_task_dispatcher.h"
#include "bundle_mgr_service.h"
#include "event_handler.h"
#include "event_runner.h"
#include "free_install_code.h"
#include "json_util.h"
#include "parcel.h"
#include "service_center_code.h"
#include "service_center_death_recipient.h"
#include "service_center_status_callback.h"
#include "string_ex.h"
#include "task_dispatcher.h"

constexpr uint32_t BIT_FIVE = 16;
constexpr uint32_t BIT_SIX = 32;
constexpr uint32_t BIT_SEVEN = 64;
constexpr uint32_t BIT_ERRCODE = -1;
constexpr uint32_t OUT_TIME = 30000;
sptr<ServiceCenterStatusCallback> serviceCenterCallback;

BundleConnectAbilityMgr::BundleConnectAbilityMgr()
{
    connectState = ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED;
}

BundleConnectAbilityMgr::~BundleConnectAbilityMgr()

            FreeInstallCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
        return false;
    }

    APP_LOGI("start to Runnable");
    std::shared_ptr<Runnable> func = std::make_shared<Runnable>([&]() {
        int32_t flag = ServiceCenterFunction::SERVICE_CENTER_CONNECT_SILENT_INSTALL;
        bool result = RunnableFun(flag, targetAbilityInfo, want, userId, callerToken);
        return result;
    });
    APP_LOGI("start to AsyncDispatch");
    auto task = ptrGlobalTaskDispatcher->AsyncDispatch(func);
    if (!task) {
        APP_LOGE("BundleConnectAbilityMgr::UpgradeCheckSafely Asunc task is nullptr");

bool BundleConnectAbilityMgr::RunnableFun(int32_t flag, const TargetAbilityInfo &targetAbilityInfo, const Want &want,
    int32_t userId, const sptr<IRemoteObject> &callerToken)
{
    std::unique_lock<std::mutex> lock(mutex_);
    bool ret = false;
    int errCode = BIT_ERRCODE;
    if (connectState == ServiceCenterConnectState::SERVICE_CENTER_CONNECTED && serviceCenterRemoteObject != nullptr) {
        APP_LOGD("ServiceCenter has already connected");
    } else {
        sptr<ServiceCenterConnection> mServiceCenterConnection = CreateConnection(targetAbilityInfo, want, userId);
        if (!mServiceCenterConnection) {
            APP_LOGE("fail to create ServiceCenterConnection");
            errCode = FreeInstallCode::FREE_INSTALL_CONNECT_ERROR;
        } else {
            bool isConnectSuccess = ConnectAbility(mServiceCenterConnection, callerToken);
            if (!isConnectSuccess) {
                APP_LOGE("fail to connect ServiceCenter");
                errCode = FreeInstallCode::FREE_INSTALL_CONNECT_ERROR;
            } else {
                if (connectState == ServiceCenterConnectState::SERVICE_CENTER_CONNECTED) {
                    APP_LOGD("already connected ServiceCenter");
                }
                if (connectState == ServiceCenterConnectState::SERVICE_CENTER_CONNECTING) {
                    APP_LOGD("ServiceCenterConnectState :  ServiceCenterConnectState::SERVICE_CENTER_CONNECTING");
                    cv_.wait(lock);
                    APP_LOGD("ServiceCenterConnectState :  change from CONNECTING");
                }
            }
        }
    }
    APP_LOGD("On Service , errCode = %{public}d ", errCode);
    if (errCode != BIT_ERRCODE) {
        APP_LOGE("start sending error msg");
        SendCallBack(errCode, want, userId, targetAbilityInfo.targetInfo.transactId);
        ret = false;
    } else {
        APP_LOGD("start sending msg to ServiceCenter");
        SendRequest(flag, targetAbilityInfo, want, userId);
        ret = true;
    }
    return ret;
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
    APP_LOGE("RunnableFun start");
    Want serviceCenterWant;
    serviceCenterWant.SetElementName(serviceCenterBundleName, serviceCenterAbilityName);
    if (abilityMgrProxy->ConnectAbility(serviceCenterWant, connect, callerToken) != 0) {
        APP_LOGE("connect ability failed");
        connectState = ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED;
    APP_LOGE("ConnectAbility start");
    bool isConnectSuccess = ConnectAbility(serviceCenterWant, callerToken);
    if (!isConnectSuccess) {
        APP_LOGE("fail to connect ServiceCenter");
        SendCallBack(FreeInstallCode::FREE_INSTALL_CONNECT_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
        return false;
    } else {
        SendRequest(flag, targetAbilityInfo, want, userId);
        return true;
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
        APP_LOGI("DisconnectAbility");
        abilityMgrProxy->DisconnectAbility(mServiceCenterConnection_);
        abilityMgrProxy_->DisconnectAbility(mServiceCenterConnection_);
    }
}

sptr<ServiceCenterConnection> BundleConnectAbilityMgr::CreateConnection(
    const TargetAbilityInfo &targetAbilityInfo, const Want &want, int32_t userId)
bool BundleConnectAbilityMgr::ConnectAbility(const Want &want, const sptr<IRemoteObject> &callerToken)
{
    sptr<ServiceCenterConnection> mServiceCenterConnection = new ServiceCenterConnection(connectState, cv_);
    if (!mServiceCenterConnection) {
        APP_LOGE("fail to create ServiceCenterConnection");
        return nullptr;
    APP_LOGI("ConnectAbility start target bundle = %{public}s", want.GetBundle().c_str());
    std::unique_lock<std::mutex> lock(mutex_);
    APP_LOGI("ConnectAbility lock");
    if (connectState_ == ServiceCenterConnectState::SERVICE_CENTER_CONNECTING) {
        APP_LOGI("ConnectAbility await start ServiceCenterConnectState::CONNECTING");
        cv_.wait(lock);
        APP_LOGI("ConnectAbility await end ServiceCenterConnectState::CONNECTING");
    } else if (connectState_ == ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED) {
        APP_LOGI("connectState_ == ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED");
        connectState_ = ServiceCenterConnectState::SERVICE_CENTER_CONNECTING;
        if (!GetAbilityMgrProxy()) {
            return false;
        }
        APP_LOGI("Create mServiceCenterConnection");
        mServiceCenterConnection_ = new (std::nothrow) ServiceCenterConnection(connectState_, cv_, freeInstallParamsMap_);
        if (!mServiceCenterConnection_) {
            APP_LOGE("mServiceCenterConnection_is nullptr");
            return false;
        }
        APP_LOGI("Start ConnectAbility");
        int result = abilityMgrProxy_->ConnectAbility(want, mServiceCenterConnection_, callerToken);
        if (result == ERR_OK) {
            if (connectState_ != ServiceCenterConnectState::SERVICE_CENTER_CONNECTED) {
                APP_LOGI("ConnectAbility await start ServiceCenterConnectState::SERVICE_CENTER_CONNECTED");
                cv_.wait(lock);
                serviceCenterRemoteObject_ = mServiceCenterConnection_->GetIRemoteObject();
                if (serviceCenterRemoteObject_ == nullptr) {
                    APP_LOGE("serviceCenterRemoteObject_ is nullptr");
                }
                APP_LOGI("ConnectAbility await end ServiceCenterConnectState::SERVICE_CENTER_CONNECTED");
            }
        } else {
            APP_LOGE("ConnectAbility fail result = %{public}d", result);
        }
    }
    mServiceCenterConnection_ = mServiceCenterConnection;
    return mServiceCenterConnection_;
    APP_LOGI("ConnectAbility end");
    if (connectState_ == ServiceCenterConnectState::SERVICE_CENTER_CONNECTED) {
        return true;
    } else {
        connectState_ = ServiceCenterConnectState::SERVICE_CENTER_DISCONNECTED;
        return false;
    }
}

bool BundleConnectAbilityMgr::SendCallBack(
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
    sptr<IRemoteObject> amsCallBack = GetAbilityManagerServiceCallBack(transactId);
    if (amsCallBack == nullptr) {
        DisconnectAbility();
        return false;
        return;
    }

    MessageParcel data;
    if (!data.WriteInterfaceToken(ATOMIC_SERVICE_STATUS_CALLBACK_TOKEN)) {
        APP_LOGE("Write interface token failed");
        return false;
        return;
    }
    if (!data.WriteInt32(resultCode)) {
        APP_LOGE("Write result code error");
        return false;
        return;
    }
    if (!data.WriteParcelable(&want)) {
        APP_LOGE("want write failed");
        return false;
        return;
    }
    if (!data.WriteInt32(userId)) {
        APP_LOGE("Write userId error");
        return false;
        return;
    }
    MessageParcel reply;
    MessageOption option;
    amsCallBack->SendRequest(IAtomicServiceStatusCallback_ON_FREE_INSTALL_DONE, data, reply, option);
    return true;
}

bool BundleConnectAbilityMgr::ServiceCenterRemoteObjectSendRequest(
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
    
    if (freeInstallParamsMap_.erase(transactId) || freeInstallParamsMap_.size() == 0) {
        if (connectState_ == ServiceCenterConnectState::SERVICE_CENTER_CONNECTED) {
            APP_LOGD("Disconnect Ability.");
            DisconnectAbility();
        }
        return false;
    }
    return false;
}

void BundleConnectAbilityMgr::OnServiceCenterCall(std::string installResultStr)
{
    APP_LOGD("OnServiceCenterCall  start");
    APP_LOGD("OnServiceCenterCall , installResultStr = %{public}s", installResultStr.c_str());
    InstallResult installResult;
    if (!ParseInfoFromJsonStr(installResultStr.c_str(), installResult)) {

        return;
    }
    freeInstallParams = node->second;
    APP_LOGD("OnServiceCenterCall, freeInstallParamsMap_ size  = %{public}d", freeInstallParamsMap_.size());
    APP_LOGD("OnServiceCenterCall, freeInstallParamsMap_ size = %{public}d", freeInstallParamsMap_.size());
    freeInstallParams.handler.reset();
    int32_t resultCode = installResult.result.retCode;
    if (resultCode == ServiceCenterResultCode::FREE_INSTALL_DOWNLOADING) {
        APP_LOGD("ServiceCenter is downloading, downloadSize = %{public}d ,totalSize = %{public}d",

    std::string bundleName = freeInstallParams.want.GetElement().GetBundleName();
    std::string moduleName = freeInstallParams.want.GetStringParam("moduleName");
    std::shared_ptr<BundleMgrService> bms = DelayedSingleton<BundleMgrService>::GetInstance();
    APP_LOGD("OnServiceCenterCall, freeInstallParams ServiceCenterFunction  = %{public}d",
    APP_LOGD("OnServiceCenterCall, freeInstallParams ServiceCenterFunction = %{public}d",
        freeInstallParams.serviceCenterFunction);
    SendCallBack(resultCode, freeInstallParams.want, freeInstallParams.userId,
        installResult.result.transactId);
    APP_LOGD("OnServiceCenterCall, SendCallBack end");
    if (freeInstallParamsMap_.erase(installResult.result.transactId) || freeInstallParamsMap_.size() == 0) {
        APP_LOGD("Disconnect Ability.");
        DisconnectAbility();
    }
    APP_LOGD("OnServiceCenterCall, end");
}

void BundleConnectAbilityMgr::OutTimeMonitor(std::string transactId)
{   
    APP_LOGD("OutTimeMonitor, start");
    FreeInstallParams freeInstallParams;
    auto node = freeInstallParamsMap_.find(transactId);
    if (node == freeInstallParamsMap_.end()) {
        return;
    }
    freeInstallParams = node->second;
    std::shared_ptr<AppExecFwk::EventHandler> handler = freeInstallParams.handler;
    if (handler == nullptr) {
        APP_LOGE("OutTimeMonitor, handler is nullptr");
        return;
    }
    auto RegisterEventListenerFunc = [this,freeInstallParams, transactId]() {
        this->SendCallBack(FreeInstallCode::FREE_INSTALL_SERVICE_CENTER_TIMEOUT,
                    freeInstallParams.want, freeInstallParams.userId, transactId);
        APP_LOGD("RegisterEventListenerFunc end");
     };
    handler->PostTask(RegisterEventListenerFunc, OUT_TIME, AppExecFwk::EventQueue::Priority::LOW);
}

void BundleConnectAbilityMgr::SendRequest(
    int32_t flag, const TargetAbilityInfo &targetAbilityInfo, const Want &want, int32_t userId)
{


    if (!data.WriteString16(Str8ToStr16(dataString))) {
        APP_LOGE("%{public}s failed to WriteParcelable targetAbilityInfo", __func__);
        SendCallBack(FreeInstallCode::FREE_INSTALL_PARCEABLE_ERROR, want, userId,
        SendCallBack(FreeInstallCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId,
            targetAbilityInfo.targetInfo.transactId);
        return;
    }

    if (flag != ServiceCenterFunction::SERVICE_CENTER_CONNECT_DISPATCHER_INFO) {
        if (!data.WriteRemoteObject(serviceCenterCallback)) {
            APP_LOGE("%{public}s failed to WriteRemoteObject callbcak", __func__);
            SendCallBack(FreeInstallCode::FREE_INSTALL_PARCEABLE_ERROR, want, userId,
            SendCallBack(FreeInstallCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId,
                targetAbilityInfo.targetInfo.transactId);
            return;
        }
    }

    APP_LOGI("serviceCenterRemoteObject->SendRequest");

    serviceCenterRemoteObject = mServiceCenterConnection_->GetIRemoteObject();
    int32_t result = serviceCenterRemoteObject->SendRequest(flag, data, reply, option);

    if (serviceCenterRemoteObject == nullptr) {
        APP_LOGE("serviceCenterRemoteObject is null");
    }

    serviceCenterRemoteObject_ = mServiceCenterConnection_->GetIRemoteObject();
    int32_t result = serviceCenterRemoteObject_->SendRequest(flag, data, reply, option);
    APP_LOGI("SendRequest result = %{public}d", result);
    if (result != ERR_OK) {
        APP_LOGE("failed to sendRequest, result = %{public}d", result);

            FreeInstallCode::FREE_INSTALL_CONNECT_ERROR, want, userId, targetAbilityInfo.targetInfo.transactId);
        return;
    }

    OutTimeMonitor(targetAbilityInfo.targetInfo.transactId);
    if (flag == ServiceCenterFunction::SERVICE_CENTER_CONNECT_DISPATCHER_INFO) {
        std::string resultObj = reply.ReadString();
        DispatcherInfo dispatcherInfo;

    return true;
}

bool BundleConnectAbilityMgr::QueryAbilityInfo(const Want &want, int32_t flags,
    int32_t userId, AbilityInfo &abilityInfo, const sptr<IRemoteObject> &callBack)
void BundleConnectAbilityMgr::CallAbilityManager(
    int32_t resultCode, const Want &want, int32_t userId, const sptr<IRemoteObject> &callBack)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
    int32_t resultCode = ServiceCenterResultCode::FREE_INSTALL_OK;
    ElementName element = want.GetElement();
    std::string bundleName = element.GetBundleName();
    std::string abilityName = element.GetAbilityName();
    std::string deviceId = element.GetDeviceID();
    if (bundleName == "" || abilityName == "") {
        resultCode = FreeInstallCode::FREE_INSTALL_PARAMS_ERROR;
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
    bool getInnerBundleInfoWithFlags =
        bundleDataMgr_->GetInnerBundleInfoWithFlags(bundleName, flags, innerBundleInfo, userId);
    bool getTargetAbilityInfo = GetTargetAbilityInfo(want, innerBundleInfo, targetAbilityInfo, targetInfo);
    bool queryAbilityInfo = bundleDataMgr_->QueryAbilityInfo(want, flags, userId, abilityInfo);
    if (!getInnerBundleInfoWithFlags || !getTargetAbilityInfo || !queryAbilityInfo) {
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

bool BundleConnectAbilityMgr::CheckIsModuleNeedUpdate(
    InnerBundleInfo &innerBundleInfo, const Want &want, int32_t userId, const sptr<IRemoteObject> &callBack)
{
    APP_LOGD("GetModuleNeedUpdate = %{public}d ", innerBundleInfo.IsModuleNeedUpdate(want.GetStringParam("moduleName")));
    if (innerBundleInfo.IsModuleNeedUpdate(want.GetStringParam("moduleName"))) {
        sptr<TargetAbilityInfo> targetAbilityInfo = new TargetAbilityInfo();
        sptr<TargetInfo> targetInfo = new TargetInfo();
        bool targetAbilityInfoResult = GetTargetAbilityInfo(want, innerBundleInfo, targetAbilityInfo, targetInfo);
        if (!targetAbilityInfoResult) {
            CallAbilityManager(FreeInstallCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
        } else {
            sptr<FreeInstallParams> freeInstallParams = new FreeInstallParams();
            freeInstallParams->callback = callBack;
            freeInstallParams->want = want;
            freeInstallParams->userId = userId;
            freeInstallParams->serviceCenterFunction = ServiceCenterFunction::SERVICE_CENTER_CONNECT_UPGRADE_INSTALL;
            auto runner = EventRunner::Create(true);
            freeInstallParams->handler = std::make_shared<AppExecFwk::EventHandler>(runner);
            freeInstallParamsMap_.emplace(targetInfo->transactId, *freeInstallParams);
            APP_LOGD("QueryAbilityInfo UpgradeInstallSafely");
            this->UpgradeInstallSafely(*targetAbilityInfo, want, nullptr, userId);
        }
        return true;
    }
    return false;
}

bool BundleConnectAbilityMgr::QueryAbilityInfo(const Want &want, int32_t flags,
    int32_t userId, AbilityInfo &abilityInfo, const sptr<IRemoteObject> &callBack)
{
    APP_LOGD("QueryAbilityInfo is start");
    ElementName element = want.GetElement();
    std::string bundleName = element.GetBundleName();
    std::string abilityName = element.GetAbilityName();
    int32_t resultCode = ServiceCenterResultCode::FREE_INSTALL_OK;
    if (bundleName == "" || abilityName == "") {
        resultCode = FreeInstallCode::FREE_INSTALL_UNDEFINED_ERROR;
        CallAbilityManager(resultCode, want, userId, callBack);
        return false;
    }
    std::shared_ptr<BundleMgrService> bms = DelayedSingleton<BundleMgrService>::GetInstance();
    std::shared_ptr<BundleDataMgr> bundleDataMgr_ = bms->GetDataMgr();
    InnerBundleInfo innerBundleInfo;
    bool innerBundleInfoResult = bundleDataMgr_->GetInnerBundleInfoWithFlags(bundleName,
        flags, innerBundleInfo, userId);
    bool abilityInfoResult = bundleDataMgr_->QueryAbilityInfo(want, flags, userId, abilityInfo);
    if (innerBundleInfoResult && abilityInfoResult) {
        bool isModuleNeedUpdate = CheckIsModuleNeedUpdate(innerBundleInfo,want, userId, callBack);
        if (!isModuleNeedUpdate) {
            CallAbilityManager(resultCode, want, userId, callBack);
        }
        APP_LOGD("QueryAbilityInfo is ok");
        return true;
    }
    sptr<FreeInstallParams> freeInstallParams = new FreeInstallParams();
    freeInstallParams->callback = callBack;
    freeInstallParams->want = want;
    freeInstallParams->userId = userId;
    sptr<TargetAbilityInfo> targetAbilityInfo = new TargetAbilityInfo();
    sptr<TargetInfo> targetInfo = new TargetInfo();
    bool targetAbilityInfoResult = GetTargetAbilityInfo(want, innerBundleInfo, targetAbilityInfo, targetInfo);
    if (!targetAbilityInfoResult) {
        CallAbilityManager(FreeInstallCode::FREE_INSTALL_UNDEFINED_ERROR, want, userId, callBack);
        return true;
    }
    auto runner = EventRunner::Create(true);
    freeInstallParams->handler = std::make_shared<AppExecFwk::EventHandler>(runner);
    freeInstallParams->serviceCenterFunction = ServiceCenterFunction::SERVICE_CENTER_CONNECT_SILENT_INSTALL;
    freeInstallParamsMap_.emplace(targetInfo->transactId, *freeInstallParams);
    APP_LOGD("QueryAbilityInfo SilentInstallSafely");
    this->SilentInstallSafely(*targetAbilityInfo, want, nullptr, userId);
    return false;
}

void BundleConnectAbilityMgr::UpgradeAtomicService(const Want &want, int32_t userId)

    freeInstallParams->want = want;
    freeInstallParams->userId = userId;
    freeInstallParams->serviceCenterFunction = ServiceCenterFunction::SERVICE_CENTER_CONNECT_UPGRADE_CHECK;
    auto runner = EventRunner::Create(true);
    freeInstallParams->handler = std::make_shared<AppExecFwk::EventHandler>(runner);
    freeInstallParamsMap_.emplace(targetInfo->transactId, *freeInstallParams);
    targetAbilityInfo->version = innerBundleInfo.GetVersionCode();
    this->UpgradeCheckSafely(*targetAbilityInfo, want, nullptr, userId);
