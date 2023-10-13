/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_QUICK_FIX_HEKPER_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_QUICK_FIX_HEKPER_H

#include "bundle_data_mgr.h"
#include "inner_bundle_info.h"
#include "quick_fix/app_quick_fix.h"

namespace OHOS {
namespace AppExecFwk {
class QuickFixHelper {
public:
    QuickFixHelper(const std::string &bundleName);
    QuickFixHelper(const std::string &bundleName, const std::string &modulePath, const std::string &modulePackage);
    ~QuickFixHelper() = default;

    void DeleteQuickFix(const InnerBundleInfo &info, bool needDeleteQuickFixInfo);

    void DeleteInnerQuickFixInfo();

    void ProcessHqfInfo(const InnerBundleInfo &oldInfo, const InnerBundleInfo &newInfo,
        bool isFeatureNeedUninstall) const;

private:
    ErrCode ProcessDeployedHqfInfo(const std::string &nativeLibraryPath,
        const std::string &cpuAbi, const InnerBundleInfo &newInfo, const AppQuickFix &oldAppQuickFix,
        bool isFeatureNeedUninstall) const;

    ErrCode ProcessDeployingHqfInfo(
        const std::string &nativeLibraryPath, const std::string &cpuAbi, const InnerBundleInfo &newInfo) const;

    ErrCode ProcessDiffFiles(const AppqfInfo &appQfInfo, const std::string &nativeLibraryPath,
        const std::string &cpuAbi) const;

    ErrCode UpdateLibAttrs(const InnerBundleInfo &newInfo, const std::string &cpuAbi,
        const std::string &nativeLibraryPath, AppqfInfo &appQfInfo) const;

    bool ExtractSoFiles(const std::string &soPath, const std::string &cpuAbi) const;

    std::string bundleName_;
    std::string modulePath_;
    std::string modulePackage_;

    std::shared_ptr<BundleDataMgr> dataMgr_ = nullptr;
};
} // AppExecFwk
} // OHOS
#endif // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_QUICK_FIX_HEKPER_H
