#ifndef FOUNDATION_BUNDLEMANAGER_BUNDLE_FRAMEWORK_SERVICE_HMOS_BUNDLE_MGR_EXT_H
#define FOUNDATION_BUNDLEMANAGER_BUNDLE_FRAMEWORK_SERVICE_HMOS_BUNDLE_MGR_EXT_H

#include "bundle_mgr_ext.h"
#include "bundle_mgr_ext_register.h"

namespace OHOS {
namespace AppExecFwk {
class HMOSBundleMgrExt : public BundleMgrExt {
public:
    HMOSBundleMgrExt() = default;
    ~HMOSBundleMgrExt() =  default;

    virtual bool CheckApiInfo(const BundleInfo& bundleInfo) override;
};
} // AppExecFwk
} // OHOS
#endif // FOUNDATION_BUNDLEMANAGER_BUNDLE_FRAMEWORK_SERVICE_HMOS_BUNDLE_MGR_EXT_H