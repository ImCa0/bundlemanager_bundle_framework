/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include "bundle_mgr_interface.h"

namespace OHOS {
namespace AppExecFwk {
    bool IBundleMgr::GetApplicationInfo(
        const std::string &appName, const ApplicationFlag flag, const int userId, ApplicationInfo &appInfo)
    {
        return false;
    }

    bool IBundleMgr::GetApplicationInfo(
        const std::string &appName, int32_t flags, int32_t userId, ApplicationInfo &appInfo)
    {
        return false;
    }

    bool IBundleMgr::GetApplicationInfos(
        const ApplicationFlag flag, const int userId, std::vector<ApplicationInfo> &appInfos)
    {
        return false;
    }

    bool IBundleMgr::GetApplicationInfos(
        int32_t flags, int32_t userId, std::vector<ApplicationInfo> &appInfos)
    {
        return false;
    }

    bool IBundleMgr::GetBundleInfo(const std::string &bundleName, const BundleFlag flag,
        BundleInfo &bundleInfo, int32_t userId)
    {
        return false;
    }

    bool IBundleMgr::GetBundleInfo(const std::string &bundleName, int32_t flags,
        BundleInfo &bundleInfo, int32_t userId)
    {
        return false;
    }

    bool IBundleMgr::GetBundleInfos(const BundleFlag flag,
        std::vector<BundleInfo> &bundleInfos, int32_t userId)
    {
        return false;
    }

    bool IBundleMgr::GetBundleInfos(int32_t flags,
        std::vector<BundleInfo> &bundleInfos, int32_t userId)
    {
        return false;
    }

    int IBundleMgr::GetUidByBundleName(const std::string &bundleName, const int userId)
    {
        return -1;
    }

    std::string IBundleMgr::GetAppIdByBundleName(const std::string &bundleName, const int userId)
    {
        return Constants::EMPTY_STRING;
    }

    bool IBundleMgr::GetBundleNameForUid(const int uid, std::string &bundleName)
    {
        return false;
    }

    bool IBundleMgr::GetBundlesForUid(const int uid, std::vector<std::string> &bundleNames)
    {
        return false;
    }

    bool IBundleMgr::GetNameForUid(const int uid, std::string &name)
    {
        return false;
    }

    bool IBundleMgr::GetBundleGids(const std::string &bundleName, std::vector<int> &gids)
    {
        return false;
    }

    bool IBundleMgr::GetBundleGidsByUid(const std::string &bundleName, const int &uid, std::vector<int> &gids)
    {
        return false;
    }

    std::string IBundleMgr::GetAppType(const std::string &bundleName)
    {
        return Constants::EMPTY_STRING;
    }

    bool IBundleMgr::CheckIsSystemAppByUid(const int uid)
    {
        return false;
    }

    bool IBundleMgr::GetBundleInfosByMetaData(const std::string &metaData, std::vector<BundleInfo> &bundleInfos)
    {
        return false;
    }

    bool IBundleMgr::QueryAbilityInfo(const Want &want, AbilityInfo &abilityInfo)
    {
        return false;
    }

    bool IBundleMgr::QueryAbilityInfo(const Want &want, int32_t flags, int32_t userId, AbilityInfo &abilityInfo)
    {
        return false;
    }

    bool IBundleMgr::QueryAbilityInfos(const Want &want, std::vector<AbilityInfo> &abilityInfos)
    {
        return false;
    }

    bool IBundleMgr::QueryAbilityInfos(
        const Want &want, int32_t flags, int32_t userId, std::vector<AbilityInfo> &abilityInfos)
    {
        return false;
    }

    bool IBundleMgr::QueryAbilityInfosForClone(const Want &want, std::vector<AbilityInfo> &abilityInfos)
    {
        return false;
    }

    bool IBundleMgr::QueryAllAbilityInfos(const Want &want, int32_t userId, std::vector<AbilityInfo> &abilityInfos)
    {
        return false;
    }

    bool IBundleMgr::QueryAbilityInfoByUri(const std::string &abilityUri, AbilityInfo &abilityInfo)
    {
        return false;
    }

    bool IBundleMgr::QueryAbilityInfoByUri(const std::string &abilityUri, int32_t userId, AbilityInfo &abilityInfo)
    {
        return false;
    };

    bool IBundleMgr::QueryAbilityInfosByUri(const std::string &abilityUri, std::vector<AbilityInfo> &abilityInfos)
    {
        return false;
    }

    bool IBundleMgr::QueryKeepAliveBundleInfos(std::vector<BundleInfo> &bundleInfos)
    {
        return false;
    }

    std::string IBundleMgr::GetAbilityLabel(const std::string &bundleName, const std::string &className)
    {
        return Constants::EMPTY_STRING;
    }

    bool IBundleMgr::GetBundleArchiveInfo(
        const std::string &hapFilePath, const BundleFlag flag, BundleInfo &bundleInfo)
    {
        return false;
    }

    bool IBundleMgr::GetBundleArchiveInfo(
        const std::string &hapFilePath, int32_t flags, BundleInfo &bundleInfo)
    {
        return false;
    }

    bool IBundleMgr::GetHapModuleInfo(const AbilityInfo &abilityInfo, HapModuleInfo &hapModuleInfo)
    {
        return false;
    }

    bool IBundleMgr::GetLaunchWantForBundle(const std::string &bundleName, Want &want)
    {
        return false;
    }

    int IBundleMgr::CheckPublicKeys(const std::string &firstBundleName, const std::string &secondBundleName)
    {
        return -1;
    }

    int IBundleMgr::CheckPermission(const std::string &bundleName, const std::string &permission)
    {
        return -1;
    }

    int IBundleMgr::CheckPermissionByUid(
        const std::string &bundleName, const std::string &permission, const int userId)
    {
        return -1;
    }

    bool IBundleMgr::GetPermissionDef(const std::string &permissionName, PermissionDef &permissionDef)
    {
        return false;
    }

    bool IBundleMgr::GetAllPermissionGroupDefs(std::vector<PermissionDef> &permissionDefs)
    {
        return false;
    }

    bool IBundleMgr::GetAppsGrantedPermissions(
        const std::vector<std::string> &permissions, std::vector<std::string> &appNames)
    {
        return false;
    }

    bool IBundleMgr::HasSystemCapability(const std::string &capName)
    {
        return false;
    }

    bool IBundleMgr::GetSystemAvailableCapabilities(std::vector<std::string> &systemCaps)
    {
        return false;
    }

    bool IBundleMgr::IsSafeMode()
    {
        return false;
    }

    bool IBundleMgr::CleanBundleCacheFiles(
        const std::string &bundleName, const sptr<ICleanCacheCallback> &cleanCacheCallback,
        int32_t userId)
    {
        return false;
    }

    bool IBundleMgr::CleanBundleDataFiles(const std::string &bundleName, const int userId)
    {
        return false;
    }

    bool IBundleMgr::RegisterBundleStatusCallback(const sptr<IBundleStatusCallback> &bundleStatusCallback)
    {
        return false;
    }

    bool IBundleMgr::ClearBundleStatusCallback(const sptr<IBundleStatusCallback> &bundleStatusCallback)
    {
        return false;
    }

    bool IBundleMgr::UnregisterBundleStatusCallback()
    {
        return false;
    }

    bool IBundleMgr::DumpInfos(
        const DumpFlag flag, const std::string &bundleName, int32_t userId, std::string &result)
    {
        return false;
    }

    bool IBundleMgr::IsApplicationEnabled(const std::string &bundleName)
    {
        return false;
    }

    bool IBundleMgr::SetApplicationEnabled(const std::string &bundleName, bool isEnable,
        int32_t userId)
    {
        return false;
    }

    bool IBundleMgr::IsAbilityEnabled(const AbilityInfo &abilityInfo)
    {
        return false;
    }

    bool IBundleMgr::SetAbilityEnabled(const AbilityInfo &abilityInfo, bool isEnabled,
        int32_t userId)
    {
        return false;
    }

    std::string IBundleMgr::GetAbilityIcon(const std::string &bundleName, const std::string &className)
    {
        return Constants::EMPTY_STRING;
    }

    bool IBundleMgr::CanRequestPermission(
        const std::string &bundleName, const std::string &permissionName, const int userId)
    {
        return false;
    }

    bool IBundleMgr::RequestPermissionFromUser(
        const std::string &bundleName, const std::string &permission, const int userId)
    {
        return false;
    }

    bool IBundleMgr::RegisterAllPermissionsChanged(const sptr<OnPermissionChangedCallback> &callback)
    {
        return false;
    }

    bool IBundleMgr::RegisterPermissionsChanged(
        const std::vector<int> &uids, const sptr<OnPermissionChangedCallback> &callback)
    {
        return false;
    }

    bool IBundleMgr::UnregisterPermissionsChanged(const sptr<OnPermissionChangedCallback> &callback)
    {
        return false;
    }

    bool IBundleMgr::GetAllFormsInfo(std::vector<FormInfo> &formInfos)
    {
        return false;
    }

    bool IBundleMgr::GetFormsInfoByApp(const std::string &bundleName, std::vector<FormInfo> &formInfos)
    {
        return false;
    }

    bool IBundleMgr::GetFormsInfoByModule(
        const std::string &bundleName, const std::string &moduleName, std::vector<FormInfo> &formInfos)
    {
        return false;
    }

    bool IBundleMgr::GetShortcutInfos(const std::string &bundleName, std::vector<ShortcutInfo> &shortcutInfos)
    {
        return false;
    }

    bool IBundleMgr::GetAllCommonEventInfo(const std::string &eventKey, std::vector<CommonEventInfo> &commonEventInfos)
    {
        return false;
    }

    bool IBundleMgr::GetModuleUsageRecords(const int32_t number, std::vector<ModuleUsageRecord> &moduleUsageRecords)
    {
        return false;
    }

    sptr<IBundleInstaller> IBundleMgr::GetBundleInstaller()
    {
        return nullptr;
    }

    bool IBundleMgr::NotifyAbilityLifeStatus(
        const std::string &bundleName, const std::string &abilityName, const int64_t launchTime, const int uid)
    {
        return false;
    }

    bool IBundleMgr::RemoveClonedBundle(const std::string &bundleName, const int32_t uid)
    {
        return false;
    }

    bool IBundleMgr::BundleClone(const std::string &bundleName)
    {
        return false;
    }

    bool IBundleMgr::CheckBundleNameInAllowList(const std::string &bundleName)
    {
        return false;
    }

    sptr<IBundleUserMgr> IBundleMgr::GetBundleUserMgr()
    {
        return nullptr;
    }

    bool IBundleMgr::GetDistributedBundleInfo(
        const std::string &networkId, int32_t userId, const std::string &bundleName,
        DistributedBundleInfo &distributedBundleInfo)
    {
        return false;
    }

    std::string IBundleMgr::GetAppPrivilegeLevel(
        const std::string &bundleName, int32_t userId)
    {
        return Constants::EMPTY_STRING;
    }

    bool IBundleMgr::QueryExtensionAbilityInfos(const Want &want, const int32_t &flag, const int32_t &userId,
        std::vector<ExtensionAbilityInfo> &extensionInfos)
    {
        return false;
    }

    bool IBundleMgr::QueryExtensionAbilityInfos(const Want &want, const ExtensionAbilityType &extensionType,
        const int32_t &flag, const int32_t &userId, std::vector<ExtensionAbilityInfo> &extensionInfos)
    {
        return false;
    }

    bool IBundleMgr::QueryExtensionAbilityInfos(const ExtensionAbilityType &extensionType, const int32_t &userId,
        std::vector<ExtensionAbilityInfo> &extensionInfos)
    {
        return false;
    }

    bool IBundleMgr::VerifyCallingPermission(const std::string &permission)
    {
        return false;
    }

    std::vector<std::string> IBundleMgr::GetAccessibleAppCodePaths(int32_t userId)
    {
        std::vector<std::string> vec;
        return vec;
    }

    bool IBundleMgr::QueryExtensionAbilityInfoByUri(const std::string &uri, int32_t userId,
        ExtensionAbilityInfo &extensionAbilityInfo)
    {
        return false;
    }
}  // namespace AppExecFwk
}  // namespace OHOS