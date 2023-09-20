/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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
#include "bundle_mgr_client.h"

#include "ability_info.h"
#include "app_log_wrapper.h"
#include "bundle_mgr_client_impl.h"
#include "extension_ability_info.h"
#include "hap_module_info.h"

namespace OHOS {
namespace AppExecFwk {
BundleMgrClient::BundleMgrClient()
{
    APP_LOGI("create BundleMgrClient");
    impl_ = std::make_shared<BundleMgrClientImpl>();
}

BundleMgrClient::~BundleMgrClient()
{
    APP_LOGI("destory BundleMgrClient");
}

ErrCode BundleMgrClient::GetNameForUid(const int uid, std::string &name)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SERVICE_INTERNAL_ERROR;
    }
    return impl_->GetNameForUid(uid, name);
}

bool BundleMgrClient::GetBundleNameForUid(const int uid, std::string &bundleName)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetBundleNameForUid(uid, bundleName);
}

bool BundleMgrClient::GetBundleInfo(const std::string &bundleName, const BundleFlag flag, BundleInfo &bundleInfo,
    int32_t userId)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetBundleInfo(bundleName, flag, bundleInfo, userId);
}

bool BundleMgrClient::GetBundleInfo(const std::string &bundleName, int32_t flags, BundleInfo &bundleInfo,
    int32_t userId)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetBundleInfo(bundleName, flags, bundleInfo, userId);
}

ErrCode BundleMgrClient::GetBundlePackInfo(
    const std::string &bundleName, const BundlePackFlag flag, BundlePackInfo &bundlePackInfo, int32_t userId)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SERVICE_INTERNAL_ERROR;
    }
    return impl_->GetBundlePackInfo(bundleName, flag, bundlePackInfo, userId);
}

bool BundleMgrClient::GetHapModuleInfo(const std::string &bundleName, const std::string &hapName,
    HapModuleInfo &hapModuleInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetHapModuleInfo(bundleName, hapName, hapModuleInfo);
}

bool BundleMgrClient::GetHapModuleInfo(const AbilityInfo &abilityInfo, HapModuleInfo &hapModuleInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetHapModuleInfo(abilityInfo, hapModuleInfo);
}

bool BundleMgrClient::GetResConfigFile(const HapModuleInfo &hapModuleInfo, const std::string &metadataName,
    std::vector<std::string> &profileInfos) const
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetResConfigFile(hapModuleInfo, metadataName, profileInfos);
}

bool BundleMgrClient::GetResConfigFile(const ExtensionAbilityInfo &extensionInfo, const std::string &metadataName,
    std::vector<std::string> &profileInfos) const
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetResConfigFile(extensionInfo, metadataName, profileInfos);
}

bool BundleMgrClient::GetResConfigFile(const AbilityInfo &abilityInfo, const std::string &metadataName,
    std::vector<std::string> &profileInfos) const
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetResConfigFile(abilityInfo, metadataName, profileInfos);
}

bool BundleMgrClient::GetProfileFromExtension(const ExtensionAbilityInfo &extensionInfo,
    const std::string &metadataName, std::vector<std::string> &profileInfos) const
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetProfileFromExtension(extensionInfo, metadataName, profileInfos);
}

bool BundleMgrClient::GetProfileFromAbility(const AbilityInfo &abilityInfo, const std::string &metadataName,
    std::vector<std::string> &profileInfos) const
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetProfileFromAbility(abilityInfo, metadataName, profileInfos);
}

bool BundleMgrClient::GetProfileFromHap(const HapModuleInfo &hapModuleInfo, const std::string &metadataName,
    std::vector<std::string> &profileInfos) const
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetProfileFromHap(hapModuleInfo, metadataName, profileInfos);
}

ErrCode BundleMgrClient::InstallSandboxApp(const std::string &bundleName, int32_t dlpType, int32_t userId,
    int32_t &appIndex)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SANDBOX_INSTALL_INTERNAL_ERROR;
    }
    return impl_->InstallSandboxApp(bundleName, dlpType, userId, appIndex);
}

ErrCode BundleMgrClient::UninstallSandboxApp(const std::string &bundleName, int32_t appIndex, int32_t userId)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SANDBOX_INSTALL_INTERNAL_ERROR;
    }
    return impl_->UninstallSandboxApp(bundleName, appIndex, userId);
}

ErrCode BundleMgrClient::GetSandboxBundleInfo(
    const std::string &bundleName, int32_t appIndex, int32_t userId, BundleInfo &info)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SANDBOX_QUERY_INTERNAL_ERROR;
    }
    return impl_->GetSandboxBundleInfo(bundleName, appIndex, userId, info);
}

ErrCode BundleMgrClient::GetSandboxAbilityInfo(const Want &want, int32_t appIndex, int32_t flags, int32_t userId,
    AbilityInfo &abilityInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SANDBOX_QUERY_INTERNAL_ERROR;
    }
    return impl_->GetSandboxAbilityInfo(want, appIndex, flags, userId, abilityInfo);
}

ErrCode BundleMgrClient::GetSandboxExtAbilityInfos(const Want &want, int32_t appIndex, int32_t flags, int32_t userId,
    std::vector<ExtensionAbilityInfo> &extensionInfos)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SANDBOX_QUERY_INTERNAL_ERROR;
    }
    return impl_->GetSandboxExtAbilityInfos(want, appIndex, flags, userId, extensionInfos);
}

ErrCode BundleMgrClient::GetSandboxHapModuleInfo(const AbilityInfo &abilityInfo, int32_t appIndex, int32_t userId,
    HapModuleInfo &hapModuleInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SANDBOX_QUERY_INTERNAL_ERROR;
    }
    return impl_->GetSandboxHapModuleInfo(abilityInfo, appIndex, userId, hapModuleInfo);
}

std::string BundleMgrClient::GetAbilityLabel(const std::string &bundleName, const std::string &abilityName)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return "";
    }
    return impl_->GetAbilityLabel(bundleName, abilityName);
}

std::string BundleMgrClient::GetAppType(const std::string &bundleName)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return "";
    }
    return impl_->GetAppType(bundleName);
}

ErrCode BundleMgrClient::GetBaseSharedBundleInfos(
    const std::string &bundleName, std::vector<BaseSharedBundleInfo> &baseSharedBundleInfos)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SERVICE_INTERNAL_ERROR;
    }
    return impl_->GetBaseSharedBundleInfos(bundleName, baseSharedBundleInfos);
}

ErrCode BundleMgrClient::GetBundleInfoForSelf(int32_t flags, BundleInfo &bundleInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SERVICE_INTERNAL_ERROR;
    }
    return impl_->GetBundleInfoForSelf(flags, bundleInfo);
}

ErrCode BundleMgrClient::GetDependentBundleInfo(const std::string &sharedBundleName, BundleInfo &sharedBundleInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SERVICE_INTERNAL_ERROR;
    }
    return impl_->GetDependentBundleInfo(sharedBundleName, sharedBundleInfo);
}

bool BundleMgrClient::GetGroupDir(const std::string &dataGroupId, std::string &dir)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetGroupDir(dataGroupId, dir);
}

sptr<IOverlayManager> BundleMgrClient::GetOverlayManagerProxy()
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return nullptr;
    }
    return impl_->GetOverlayManagerProxy();
}

bool BundleMgrClient::QueryAbilityInfo(const Want &want, AbilityInfo &abilityInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->QueryAbilityInfo(want, abilityInfo);
}

bool BundleMgrClient::QueryAbilityInfo(
    const Want &want, int32_t flags, int32_t userId, AbilityInfo &abilityInfo, const sptr<IRemoteObject> &callBack)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->QueryAbilityInfo(want, flags, userId, abilityInfo, callBack);
}

bool BundleMgrClient::QueryAbilityInfo(const Want &want, int32_t flags, int32_t userId, AbilityInfo &abilityInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->QueryAbilityInfo(want, flags, userId, abilityInfo);
}

bool BundleMgrClient::GetBundleInfos(const BundleFlag flag, std::vector<BundleInfo> &bundleInfos, int32_t userId)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetBundleInfos(flag, bundleInfos, userId);
}

void BundleMgrClient::UpgradeAtomicService(const Want &want, int32_t userId)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return;
    }
    impl_->UpgradeAtomicService(want, userId);
}

bool BundleMgrClient::ImplicitQueryInfos(const Want &want, int32_t flags, int32_t userId, bool withDefault,
    std::vector<AbilityInfo> &abilityInfos, std::vector<ExtensionAbilityInfo> &extensionInfos)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->ImplicitQueryInfos(want, flags, userId, withDefault, abilityInfos, extensionInfos);
}

bool BundleMgrClient::CleanBundleDataFiles(const std::string &bundleName, const int userId)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->CleanBundleDataFiles(bundleName, userId);
}

bool BundleMgrClient::QueryDataGroupInfos(
    const std::string &bundleName, int32_t userId, std::vector<DataGroupInfo> &infos)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->QueryDataGroupInfos(bundleName, userId, infos);
}

bool BundleMgrClient::GetBundleGidsByUid(const std::string &bundleName, const int &uid, std::vector<int> &gids)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetBundleGidsByUid(bundleName, uid, gids);
}

bool BundleMgrClient::RegisterBundleEventCallback(const sptr<IBundleEventCallback> &bundleEventCallback)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->RegisterBundleEventCallback(bundleEventCallback);
}

sptr<IQuickFixManager> BundleMgrClient::GetQuickFixManagerProxy()
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return nullptr;
    }
    return impl_->GetQuickFixManagerProxy();
}

bool BundleMgrClient::ProcessPreload(const Want &want)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->ProcessPreload(want);
}

bool BundleMgrClient::QueryExtensionAbilityInfos(const Want &want, const ExtensionAbilityType &extensionType,
    const int32_t &flag, const int32_t &userId, std::vector<ExtensionAbilityInfo> &extensionInfos)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->QueryExtensionAbilityInfos(want, extensionType, flag, userId, extensionInfos);
}

sptr<IAppControlMgr> BundleMgrClient::GetAppControlProxy()
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return nullptr;
    }
    return impl_->GetAppControlProxy();
}

bool BundleMgrClient::QueryExtensionAbilityInfos(const Want &want, const int32_t &flag, const int32_t &userId,
    std::vector<ExtensionAbilityInfo> &extensionInfos)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->QueryExtensionAbilityInfos(want, flag, userId, extensionInfos);
}

bool BundleMgrClient::GetApplicationInfo(
    const std::string &appName, const ApplicationFlag flag, const int userId, ApplicationInfo &appInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetApplicationInfo(appName, flag, userId, appInfo);
}

bool BundleMgrClient::UnregisterBundleEventCallback(const sptr<IBundleEventCallback> &bundleEventCallback)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->UnregisterBundleEventCallback(bundleEventCallback);
}

bool BundleMgrClient::QueryExtensionAbilityInfoByUri(
    const std::string &uri, int32_t userId, ExtensionAbilityInfo &extensionAbilityInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->QueryExtensionAbilityInfoByUri(uri, userId, extensionAbilityInfo);
}

bool BundleMgrClient::QueryAbilityInfoByUri(const std::string &abilityUri, int32_t userId, AbilityInfo &abilityInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->QueryAbilityInfoByUri(abilityUri, userId, abilityInfo);
}

bool BundleMgrClient::ImplicitQueryInfoByPriority(
    const Want &want, int32_t flags, int32_t userId, AbilityInfo &abilityInfo, ExtensionAbilityInfo &extensionInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->ImplicitQueryInfoByPriority(want, flags, userId, abilityInfo, extensionInfo);
}

bool BundleMgrClient::GetBundleInfos(int32_t flags, std::vector<BundleInfo> &bundleInfos, int32_t userId)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SANDBOX_QUERY_INTERNAL_ERROR;
    }
    return impl_->GetBundleInfos(flags, bundleInfos, userId);
}

bool BundleMgrClient::GetHapModuleInfo(const AbilityInfo &abilityInfo, int32_t userId, HapModuleInfo &hapModuleInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetHapModuleInfo(abilityInfo, userId, hapModuleInfo);
}

int BundleMgrClient::GetUidByBundleName(const std::string &bundleName, const int userId)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return ERR_APPEXECFWK_SANDBOX_QUERY_INTERNAL_ERROR;
    }
    return impl_->GetUidByBundleName(bundleName, userId);
}

bool BundleMgrClient::GetApplicationInfo(
    const std::string &appName, int32_t flags, int32_t userId, ApplicationInfo &appInfo)
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return false;
    }
    return impl_->GetApplicationInfo(appName, flags, userId, appInfo);
}

sptr<IDefaultApp> BundleMgrClient::GetDefaultAppProxy()
{
    if (impl_ == nullptr) {
        APP_LOGE("Bundle mgr client impl is nullptr");
        return nullptr;
    }
    return impl_->GetDefaultAppProxy();
}
}  // namespace AppExecFwk
}  // namespace OHOS
