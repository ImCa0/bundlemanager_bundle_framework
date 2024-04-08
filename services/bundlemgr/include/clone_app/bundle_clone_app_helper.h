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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_BUNDLE_CLONE_APP_HELPER_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_BUNDLE_CLONE_APP_HELPER_H

#include <map>
#include <string>

#include "appexecfwk_errors.h"
#include "bundle_data_storage_interface.h"
#include "bundle_constants.h"
#include "inner_bundle_info.h"
#include "singleton.h"

//#ifdef BUNDLE_FRAMEWORK_CLONE_APP
#include "bundle_clone_data_mgr.h"
//#endif

namespace OHOS {
namespace AppExecFwk {
class BundleCloneAppHelper : public DelayedSingleton<BundleCloneAppHelper> {
public:
    // BundleSandboxDataMgr interface
    void SaveCloneAppInfo(const InnerBundleInfo &info, const int32_t &appIndex);
    void DeleteCloneAppInfo(const std::string &bundleName, const int32_t &appIndex);
    ErrCode GetCloneAppBundleInfo(
        const std::string &bundleName, const int32_t &appIndex, const int32_t &userId, BundleInfo &info) const;
    // int32_t GenerateCloneAppIndex(const std::string &bundleName);
    // bool DeleteCloneAppIndex(const std::string &bundleName, int32_t appIndex);
    // std::unordered_map<std::string, InnerBundleInfo> GetCloneAppInfoMap() const;
    // ErrCode GetCloneAppInfo(
    //     const std::string &bundleName, const int32_t &appIndex, int32_t &userId, InnerBundleInfo &info) const;
    // ErrCode GetCloneHapModuleInfo(const AbilityInfo &abilityInfo, int32_t appIndex, int32_t userId,
    //     HapModuleInfo &hapModuleInfo) const;
    // ErrCode GetInnerBundleInfoByUid(const int32_t &uid, InnerBundleInfo &innerBundleInfo) const;

    // // BundleSandboxInstaller interface
    ErrCode InstallCloneApp(const std::string &bundleName, const int32_t &userId, int32_t &appIndex);

    // ErrCode UninstallCloneApp(const std::string &bundleName, const int32_t &appIndex, const int32_t &userId);

    // ErrCode UninstallAllCloneApps(const std::string &bundleName, int32_t userId = Constants::INVALID_USERID);

    // void RestoreCloneUidAndGid(std::map<int32_t, std::string> &bundleIdMap);

// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
    std::shared_ptr<BundleCloneDataMgr> GetCloneDataMgr() const 
    {
        return cloneDataMgr_;
    }
// #endif

// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
private:
    std::shared_ptr<BundleCloneDataMgr> cloneDataMgr_ = std::make_shared<BundleCloneDataMgr>();
// #endif
};
} // AppExecFwk
} // OHOS

#endif // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_BUNDLE_CLONE_APP_HELPER_H