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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_BUNDLE_CLONE_DATA_MGR_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_BUNDLE_CLONE_DATA_MGR_H

#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <shared_mutex>
#include <string>

#include "inner_bundle_info.h"
#include "bundle_clone_manager_rdb.h"

namespace OHOS {
namespace AppExecFwk {
class BundleCloneDataMgr final {
public:
    BundleCloneDataMgr();
    ~BundleCloneDataMgr();

    void SaveCloneAppInfo(const InnerBundleInfo &info, const int32_t &appIndex);
    void DeleteCloneAppInfo(const std::string &bundleName, const int32_t &appIndex);
    ErrCode GetCloneAppBundleInfo(
        const std::string &bundleName, const int32_t &appIndex, const int32_t &userId, BundleInfo &info) const;
    int32_t GenerateCloneAppIndex(const std::string &bundleName);
    bool DeleteCloneAppIndex(const std::string &bundleName, int32_t appIndex);
    std::unordered_map<std::string, InnerBundleInfo> GetCloneAppInfoMap() const;
    ErrCode GetCloneAppInfo(
        const std::string &bundleName, const int32_t &appIndex, int32_t &userId, InnerBundleInfo &info) const;
    ErrCode GetCloneHapModuleInfo(const AbilityInfo &abilityInfo, int32_t appIndex, int32_t userId,
        HapModuleInfo &hapModuleInfo) const;
    ErrCode GetInnerBundleInfoByUid(const int32_t &uid, InnerBundleInfo &innerBundleInfo) const;
    bool SaveClonePersistentInfo(const std::string &bundleName, const InnerBundleInfo &innerBundleInfo);
    bool RemoveClonePersistentInfo(const std::string &bundleName);
    bool RestoreClonePersistentInnerBundleInfo();
    void RestoreCloneUidAndGid(std::map<int32_t, std::string> &bundleIdMap);

private:
    bool RestoreCloneAppIndex(const std::string &bundleName, int32_t appIndex);

    mutable std::shared_mutex sandboxAppMutex_;
    mutable std::shared_mutex sandboxDbMutex_;
    mutable std::mutex sandboxAppIndexMapMutex_;
    // key: bundleName_appindex
    std::unordered_map<std::string, InnerBundleInfo> sandboxAppInfos_;
    std::unordered_map<std::string, std::set<int32_t>> sandboxAppIndexMap_;
    std::shared_ptr<CloneManagerRdb> sandboxManagerDb_ = nullptr;
};
} // AppExecFwk
} // OHOS


#endif // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_BUNDLE_CLONE_DATA_MGR_H