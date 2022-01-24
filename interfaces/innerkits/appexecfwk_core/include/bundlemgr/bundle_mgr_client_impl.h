#ifndef FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_CORE_INCLUDE_BUNDLEMGR_BUNDLE_MGR_CLIENT_IMPL_H
#define FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_CORE_INCLUDE_BUNDLEMGR_BUNDLE_MGR_CLIENT_IMPL_H

#include "appexecfwk_errors.h"
#include "application_info.h"
#include "bundle_info.h"
#include "bundle_mgr_interface.h"
#include "extension_ability_info.h"
#include "hap_module_info.h"
#include "resource_manager.h"

namespace OHOS {
namespace AppExecFwk {
class BundleMgrClientImpl {
public:
    BundleMgrClientImpl();
    virtual ~BundleMgrClientImpl();

    bool GetBundleNameForUid(const int uid, std::string &bundleName);
    bool GetBundleInfo(const std::string &bundleName, const BundleFlag flag, BundleInfo &bundleInfo);
    bool GetHapModuleInfo(const std::string &bundleName, const std::string &hapName, HapModuleInfo &hapModuleInfo);
    bool GetResConfigFile(const HapModuleInfo &hapModuleInfo, const std::string &metadataName,
    std::vector<std::string> &profileInfos) const;
    bool GetResConfigFile(const ExtensionAbilityInfo &extensionInfo, const std::string &metadataName,
        std::vector<std::string> &profileInfos) const;
    bool GetResConfigFile(const AbilityInfo &abilityInfo, const std::string &metadataName,
        std::vector<std::string> &profileInfos) const;

private:
    ErrCode Connect();
    bool GetResProfileByMetadata(const std::vector<Metadata> &metadata, const std::string &metadataName,
        const std ::string &resourcePath, std::vector<std::string> &profileInfos) const;
    std::shared_ptr<Global::Resource::ResourceManager> InitResMgr(const std::string &resourcePath) const;
    bool GetResFromResMgr(const std::string &resName, const std::shared_ptr<Global::Resource::ResourceManager> &resMgr,
        std::vector<std::string> &profileInfos) const;
    bool IsFileExisted(const std::string &filePath, const std::string &suffix) const;
    bool TransformFileToJsonString(const std::string &resPath, std::string &profile) const;

private:
    std::mutex mutex_;
    sptr<IBundleMgr> bundleMgr_;
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_INTERFACES_INNERKITS_APPEXECFWK_CORE_INCLUDE_BUNDLEMGR_BUNDLE_MGR_CLIENT_H