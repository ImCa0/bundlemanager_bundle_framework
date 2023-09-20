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

#ifndef FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_CORE_INCLUDE_BUNDLEMGR_BUNDLE_MGR_CLIENT_H
#define FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_CORE_INCLUDE_BUNDLEMGR_BUNDLE_MGR_CLIENT_H

#include "../app_control/app_control_interface.h"
#include "../default_app/default_app_interface.h"
#include "../overlay/overlay_manager_interface.h"
#include "../quick_fix/quick_fix_manager_interface.h"
#include "appexecfwk_errors.h"
#include "bundle_constants.h"
#include "bundle_event_callback_interface.h"
#include "bundle_info.h"
#include "bundle_pack_info.h"
#include "data_group_info.h"
#include "extension_ability_info.h"
#include "hap_module_info.h"
#include "shared/base_shared_bundle_info.h"
#include "want.h"

namespace OHOS {
namespace AppExecFwk {
class BundleMgrClientImpl;
using Want = OHOS::AAFwk::Want;

class BundleMgrClient {
public:
    BundleMgrClient();
    virtual ~BundleMgrClient();

    ErrCode GetNameForUid(const int uid, std::string &name);
    bool GetBundleNameForUid(const int uid, std::string &bundleName);
    bool GetBundleInfo(const std::string &bundleName, const BundleFlag flag, BundleInfo &bundleInfo,
        int32_t userId = Constants::UNSPECIFIED_USERID);
    bool GetBundleInfo(const std::string &bundleName, int32_t flags,
        BundleInfo &bundleInfo, int32_t userId = Constants::UNSPECIFIED_USERID);
    ErrCode GetBundlePackInfo(const std::string &bundleName, const BundlePackFlag flag, BundlePackInfo &bundlePackInfo,
        int32_t userId = Constants::UNSPECIFIED_USERID);

    /**
     * @brief Obtain the profile which are deploied in the Metadata in the bundle.
     * @param bundleName Indicates the bundle name of the bundle.
     * @param hapName Indicates the hap name of the bundle.
     * @param hapModuleInfo Indicates the information of the hap.
     * @return Returns true if this function is successfully called; returns false otherwise.
     */
    bool GetHapModuleInfo(const std::string &bundleName, const std::string &hapName, HapModuleInfo &hapModuleInfo);

    /**
     * @brief Obtain the HAP module info of a specific ability.
     * @param abilityInfo Indicates the ability.
     * @param hapModuleInfo Indicates the obtained HapModuleInfo object.
     * @return Returns true if the HapModuleInfo is successfully obtained; returns false otherwise.
     */
    bool GetHapModuleInfo(const AbilityInfo &abilityInfo, HapModuleInfo &hapModuleInfo);

    /**
     * @brief Obtain the profile which are deploied in the Metadata in the bundle.
     * @param hapModuleInfo Indicates the information of a hap of this bundle.
     * @param MetadataName Indicates the name of the Metadata.
     * @param profileInfos Indicates the obtained profiles in json string.
     * @return Returns true if this function is successfully called; returns false otherwise.
     */
    bool GetResConfigFile(const HapModuleInfo &hapModuleInfo, const std::string &metadataName,
    std::vector<std::string> &profileInfos) const;

    /**
     * @brief Obtain the profile which are deploied in the Metadata in the bundle.
     * @param extensionInfo Indicates the information of the extension info of the bundle.
     * @param MetadataName Indicates the name of the Metadata.
     * @param profileInfos Indicates the obtained profiles in json string.
     * @return Returns true if this function is successfully called; returns false otherwise.
     */
    bool GetResConfigFile(const ExtensionAbilityInfo &extensionInfo, const std::string &metadataName,
        std::vector<std::string> &profileInfos) const;

    /**
     * @brief Obtain the profile which are deploied in the Metadata in the bundle.
     * @param abilityInfo Indicates the information of the ability info of the bundle.
     * @param MetadataName Indicates the name of the Metadata.
     * @param profileInfos Indicates the obtained profiles in json string.
     * @return Returns true if this function is successfully called; returns false otherwise.
     */
    bool GetResConfigFile(const AbilityInfo &abilityInfo, const std::string &metadataName,
        std::vector<std::string> &profileInfos) const;

    bool GetProfileFromExtension(const ExtensionAbilityInfo &extensionInfo, const std::string &metadataName,
        std::vector<std::string> &profileInfos) const;
    bool GetProfileFromAbility(const AbilityInfo &abilityInfo, const std::string &metadataName,
        std::vector<std::string> &profileInfos) const;
    bool GetProfileFromHap(const HapModuleInfo &hapModuleInfo, const std::string &metadataName,
        std::vector<std::string> &profileInfos) const;

    /**
     * @brief Install sandbox application.
     * @param bundleName Indicates the bundle name of the sandbox application to be install.
     * @param dlpType Indicates type of the sandbox application.
     * @param userId Indicates the sandbox application will be installed under which user id.
     * @param appIndex Indicates the appIndex of the sandbox application installed under which user id.
     * @return Returns appIndex of sandbox application if successfully, otherwise returns 0.
     */
    ErrCode InstallSandboxApp(const std::string &bundleName, int32_t dlpType, int32_t userId, int32_t &appIndex);

    /**
     * @brief Uninstall sandbox application.
     * @param bundleName Indicates the bundle name of the sandbox application to be install.
     * @param appIndex Indicates application index of the sandbox application.
     * @param userId Indicates the sandbox application will be uninstall under which user id.
     * @return Returns true if the sandbox application is installed successfully; returns false otherwise.
     */
    ErrCode UninstallSandboxApp(const std::string &bundleName, int32_t appIndex, int32_t userId);

    ErrCode GetSandboxBundleInfo(const std::string &bundleName, int32_t appIndex, int32_t userId, BundleInfo &info);
    ErrCode GetSandboxAbilityInfo(const Want &want, int32_t appIndex, int32_t flags, int32_t userId,
        AbilityInfo &abilityInfo);
    ErrCode GetSandboxExtAbilityInfos(const Want &want, int32_t appIndex, int32_t flags, int32_t userId,
        std::vector<ExtensionAbilityInfo> &extensionInfos);
    ErrCode GetSandboxHapModuleInfo(const AbilityInfo &abilityInfo, int32_t appIndex, int32_t userId,
        HapModuleInfo &hapModuleInfo);

    /**
     * @brief Obtains the label of a specified ability.
     * @param bundleName Indicates the bundle name.
     * @param abilityName Indicates the ability name.
     * @return Returns the label of the ability if exist; returns empty string otherwise.
     */
    std::string GetAbilityLabel(const std::string &bundleName, const std::string &abilityName);

    /**
     * @brief Obtains the type of a specified application based on the given bundle name.
     * @param bundleName Indicates the bundle name.
     * @return Returns "system" if the bundle is a system application; returns "third-party" otherwise.
     */
    std::string GetAppType(const std::string &bundleName);

    /**
     * @brief Obtains the base shared bundle infos.
     * @param bundleName Indicates the bundle name.
     * @param baseSharedBundleInfos Base shared bundle infos.
     * @return Returns ERR_OK if the BundleInfo is successfully obtained; returns error code otherwise.
     */
    ErrCode GetBaseSharedBundleInfos(
        const std::string &bundleName, std::vector<BaseSharedBundleInfo> &baseSharedBundleInfos);

    /**
     * @brief Obtains the BundleInfo for the calling app.
     * @param bundleName Indicates the application bundle name to be queried.
     * @param flags Indicates the information contained in the BundleInfo object to be returned.
     * @param bundleInfo Indicates the obtained BundleInfo object.
     * @param userId Indicates the user ID.
     * @return Returns ERR_OK if the BundleInfo is successfully obtained; returns error code otherwise.
     */
    ErrCode GetBundleInfoForSelf(int32_t flags, BundleInfo &bundleInfo);

    /**
     * @brief Obtains the BundleInfo based on a given bundle name, which the calling app depends on.
     * @param sharedBundleName Indicates the bundle name to be queried.
     * @param sharedBundleInfo Indicates the obtained BundleInfo object.
     * @return Returns ERR_OK if the BundleInfo is successfully obtained; returns error code otherwise.
     */
    ErrCode GetDependentBundleInfo(const std::string &sharedBundleName, BundleInfo &sharedBundleInfo);

    /**
     * @brief Obtains the group dir by the given dataGroupId.
     * @param dataGroupId Data Group Id.
     * @param dir Group dir.
     * @return Returns true if this function is successfully called; returns false otherwise.
     */
    bool GetGroupDir(const std::string &dataGroupId, std::string &dir);

    /**
     * @brief Obtains the OverlayManagerProxy object.
     * @return Returns sptr<IOverlayManager>.
     */
    sptr<IOverlayManager> GetOverlayManagerProxy();

    /**
     * @brief Query the AbilityInfo by the given Want.
     * @param want Indicates the information of the ability.
     * @param abilityInfo Indicates the obtained AbilityInfo object.
     * @return Returns true if the AbilityInfo is successfully obtained; returns false otherwise.
     */
    bool QueryAbilityInfo(const Want &want, AbilityInfo &abilityInfo);

    /**
     * @brief Query the AbilityInfo by the given Want.
     * @param want Indicates the information of the ability.
     * @param flags Indicates the information contained in the AbilityInfo object to be returned.
     * @param userId Indicates the user ID.
     * @param abilityInfo Indicates the obtained AbilityInfo object.
     * @param callBack Indicates the callback to be invoked for return ability manager service the operation result.
     * @return Returns true if the AbilityInfo is successfully obtained; returns false otherwise.
     */
    bool QueryAbilityInfo(
        const Want &want, int32_t flags, int32_t userId, AbilityInfo &abilityInfo, const sptr<IRemoteObject> &callBack);

    /**
     * @brief Query the AbilityInfo by the given Want.
     * @param want Indicates the information of the ability.
     * @param flags Indicates the information contained in the AbilityInfo object to be returned.
     * @param userId Indicates the user ID.
     * @param abilityInfo Indicates the obtained AbilityInfo object.
     * @return Returns true if the AbilityInfo is successfully obtained; returns false otherwise.
     */
    bool QueryAbilityInfo(const Want &want, int32_t flags, int32_t userId, AbilityInfo &abilityInfo);

    /**
     * @brief Upgrade atomic service.
     * @param want Indicates the information of the ability.
     * @param userId Indicates the user ID.
     */
    void UpgradeAtomicService(const Want &want, int32_t userId);

    /**
     * @brief Implicit query infomations.
     * @param want Indicates the information of the ability.
     * @param flags Indicates the information contained in the AbilityInfo object to be returned.
     * @param userId Indicates the user ID.
     * @param withDefault Use default infomations.
     * @param abilityInfos Indicates the obtained AbilityInfo objects.
     * @param extensionInfos Indicates the obtained extensions.
     */
    bool ImplicitQueryInfos(const Want &want, int32_t flags, int32_t userId, bool withDefault,
        std::vector<AbilityInfo> &abilityInfos, std::vector<ExtensionAbilityInfo> &extensionInfos);

    /**
     * @brief Clears application running data of a specified application.
     * @param bundleName Indicates the bundle name of the application whose data is to be cleared.
     * @param userId Indicates the user id.
     * @return Returns true if the data cleared successfully; returns false otherwise.
     */
    bool CleanBundleDataFiles(const std::string &bundleName, const int userId = 0);

    /**
     * @brief Query data group infomations.
     * @param bundleName Indicates the bundle name.
     * @param userId Indicates the user id.
     * @param infos Data group infomations.
     */
    bool QueryDataGroupInfos(const std::string &bundleName, int32_t userId, std::vector<DataGroupInfo> &infos);

    /**
     * @brief Obtains an array of all group IDs associated with the given bundle name and UID.
     * @param bundleName Indicates the bundle name.
     * @param uid Indicates the uid.
     * @param gids Indicates the group IDs associated with the specified bundle.
     * @return Returns true if the gids is successfully obtained; returns false otherwise.
     */
    bool GetBundleGidsByUid(const std::string &bundleName, const int &uid, std::vector<int> &gids);

    /**
     * @brief Register the specific bundle event callback.
     * @param bundleEventCallback Indicates the callback to be invoked for returning the bundle event changed result.
     * @return Returns true if this function is successfully called; returns false otherwise.
     */
    bool RegisterBundleEventCallback(const sptr<IBundleEventCallback> &bundleEventCallback);

    /**
     * @brief Obtains the QuickFixManager object.
     * @return Returns sptr<IQuickFixManager>.
     */
    sptr<IQuickFixManager> GetQuickFixManagerProxy();

    /**
     * @brief The process reload.
     * @param want Indicates the information of the ability.
     * @return  Returns true if this function is successfully called; returns false otherwise.
     */
    bool ProcessPreload(const Want &want);

    /**
     * @brief Query extension info.
     * @param Want Indicates the information of extension info.
     * @param extensionType Indicates the type of the extension.
     * @param flag Indicates the query flag which will fliter any specified stuff in the extension info.
     * @param userId Indicates the userId in the system.
     * @param extensionInfos Indicates the obtained extensions.
     * @return Returns true if this function is successfully called; returns false otherwise.
     */
    bool QueryExtensionAbilityInfos(const Want &want, const ExtensionAbilityType &extensionType, const int32_t &flag,
        const int32_t &userId, std::vector<ExtensionAbilityInfo> &extensionInfos);

    /**
     * @brief Obtains the AppControlMgr object.
     * @return Returns sptr<IAppControlMgr>.
     */
    sptr<IAppControlMgr> GetAppControlProxy();

    /**
     * @brief Obtains the ApplicationInfo based on a given bundle name.
     * @param appName Indicates the application bundle name to be queried.
     * @param flag Indicates the flag used to specify information contained
     *             in the ApplicationInfo object that will be returned.
     * @param userId Indicates the user ID.
     * @param appInfo Indicates the obtained ApplicationInfo object.
     * @return Returns true if the application is successfully obtained; returns false otherwise.
     */
    bool GetApplicationInfo(
        const std::string &appName, const ApplicationFlag flag, const int userId, ApplicationInfo &appInfo);

    /**
     * @brief Obtains the ApplicationInfo based on a given bundle name.
     * @param appName Indicates the application bundle name to be queried.
     * @param flags Indicates the flag used to specify information contained
     *             in the ApplicationInfo object that will be returned.
     * @param userId Indicates the user ID.
     * @param appInfo Indicates the obtained ApplicationInfo object.
     * @return Returns true if the application is successfully obtained; returns false otherwise.
     */
    bool GetApplicationInfo(const std::string &appName, int32_t flags, int32_t userId, ApplicationInfo &appInfo);

    /**
     * @brief Unregister bundle event callback.
     * @param bundleEventCallback Indicates the bundleEventCallback object.
     * @return Returns true if the application is successfully obtained; returns false otherwise.
     */
    bool UnregisterBundleEventCallback(const sptr<IBundleEventCallback> &bundleEventCallback);

    /**
     * @brief Query extension ability info by Uri.
     * @param uri Indicates the uri.
     * @param userId Indicates the userId in the system.
     * @param extensionAbilityInfo Indicates the obtained extensions of ability.
     * @return Returns true if this function is successfully called; returns false otherwise.
     */
    bool QueryExtensionAbilityInfoByUri(
        const std::string &uri, int32_t userId, ExtensionAbilityInfo &extensionAbilityInfo);

    /**
     * @brief Query the AbilityInfo by ability.uri in config.json.
     * @param abilityUri Indicates the uri of the ability.
     * @param userId Indicates the user ID.
     * @param abilityInfo Indicates the obtained AbilityInfo object.
     * @return Returns true if the AbilityInfo is successfully obtained; returns false otherwise.
     */
    bool QueryAbilityInfoByUri(const std::string &abilityUri, int32_t userId, AbilityInfo &abilityInfo);

    /**
     * @brief Implicit query information by priority.
     * @param want Indicates the information of extension info.
     * @param flag Indicates the query flag which will fliter any specified stuff in the extension info.
     * @param userId Indicates the userId in the system.
     * @param abilityInfo Indicates the obtained AbilityInfo object.
     * @param extensionInfos Indicates the obtained extensions.
     * @return Returns true if this function is successfully called; returns false otherwise.
     */
    bool ImplicitQueryInfoByPriority(
        const Want &want, int32_t flags, int32_t userId, AbilityInfo &abilityInfo, ExtensionAbilityInfo &extensionInfo);

    /**
     * @brief Obtains BundleInfo of all bundles available in the system.
     * @param flag Indicates the flag used to specify information contained in the BundleInfo that will be returned.
     * @param bundleInfos Indicates all of the obtained BundleInfo objects.
     * @param userId Indicates the user ID.
     * @return Returns true if the BundleInfos is successfully obtained; returns false otherwise.
     */
    bool GetBundleInfos(
        const BundleFlag flag, std::vector<BundleInfo> &bundleInfos, int32_t userId = Constants::UNSPECIFIED_USERID);

    /**
     * @brief Obtains BundleInfo of all bundles available in the system.
     * @param flags Indicates the flag used to specify information contained in the BundleInfo that will be returned.
     * @param bundleInfos Indicates all of the obtained BundleInfo objects.
     * @param userId Indicates the user ID.
     * @return Returns true if the BundleInfos is successfully obtained; returns false otherwise.
     */
    bool GetBundleInfos(
        int32_t flags, std::vector<BundleInfo> &bundleInfos, int32_t userId = Constants::UNSPECIFIED_USERID);

    /**
     * @brief Query extension info.
     * @param Want Indicates the information of extension info.
     * @param flag Indicates the query flag which will fliter any specified stuff in the extension info.
     * @param userId Indicates the userId in the system.
     * @param extensionInfos Indicates the obtained extensions.
     * @return Returns true if this function is successfully called; returns false otherwise.
     */
    bool QueryExtensionAbilityInfos(const Want &want, const int32_t &flag, const int32_t &userId,
        std::vector<ExtensionAbilityInfo> &extensionInfos);

    /**
     * @brief Obtain the HAP module info of a specific ability.
     * @param abilityInfo Indicates the ability.
     * @param userId Indicates the userId.
     * @param hapModuleInfo Indicates the obtained HapModuleInfo object.
     * @return Returns true if the HapModuleInfo is successfully obtained; returns false otherwise.
     */
    bool GetHapModuleInfo(const AbilityInfo &abilityInfo, int32_t userId, HapModuleInfo &hapModuleInfo);

    /**
     * @brief Obtains the application UID based on the given bundle name and user ID.
     * @param bundleName Indicates the bundle name of the application.
     * @param userId Indicates the user ID.
     * @return Returns the uid if successfully obtained; returns -1 otherwise.
     */
    int GetUidByBundleName(const std::string &bundleName, const int userId);

    /**
     * @brief Obtains the default app proxy.
     * @return Returns sptr<IDefaultApp>.
     */
    sptr<IDefaultApp> GetDefaultAppProxy();

private:
    std::shared_ptr<BundleMgrClientImpl> impl_;
};
}  // namespace AppExecFwk
}  // namespace OHOS

#endif  // FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_CORE_INCLUDE_BUNDLEMGR_BUNDLE_MGR_CLIENT_H
