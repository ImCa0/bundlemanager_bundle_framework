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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_INNER_SHARED_BUNDLE_INSTALLER_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_INNER_SHARED_BUNDLE_INSTALLER_H

#include <vector>
#include <string>
#include <unordered_map>

#include "nocopyable.h"
#include "inner_bundle_info.h"
#include "install_param.h"
#include "bundle_install_checker.h"

namespace OHOS {
namespace AppExecFwk {
class InnerSharedBundleInstaller {
public:
    InnerSharedBundleInstaller(const std::string &path);
    virtual ~InnerSharedBundleInstaller();

    ErrCode ParseFiles(const InstallCheckParam &checkParam);

    std::string GetBundleName() const;

    ErrCode Install(const InstallParam &installParam);

    void RollBack();

    bool CheckDependency(const Dependency &dependency) const;

private:
    ErrCode CheckAppLabelInfo();
    ErrCode CheckCompatiblePolicyWithInstalledVersion();
    ErrCode ExtractSharedBundles(const std::string &bundlePath, InnerBundleInfo &newInfo);
    ErrCode MkdirIfNotExist(const std::string &dir);
    void MergeBundleInfos(InnerBundleInfo &newBundleInfo);
    ErrCode SavePreInstallInfo(const InstallParam &installParam, InnerBundleInfo &newBundleInfo);
    ErrCode SaveBundleInfoToStorage(InnerBundleInfo &newBundleInfo);

    std::string sharedBundlePath_;
    std::string bundleName_;
    std::unordered_map<std::string, InnerBundleInfo> parsedBundles_;
    std::vector<std::string> createdDirs_;
    bool isBundleExist_ = false;
    InnerBundleInfo oldBundleInfo_;
    std::unique_ptr<BundleInstallChecker> bundleInstallChecker_ = nullptr;

    DISALLOW_COPY_AND_MOVE(InnerSharedBundleInstaller);

#define CHECK_RESULT(errcode, errmsg)                                              \
    do {                                                                           \
        if (errcode != ERR_OK) {                                                   \
            APP_LOGE(errmsg, errcode);                                             \
            return errcode;                                                        \
        }                                                                          \
    } while (0)
};
}  // namespace AppExecFwk
}  // namespace OHOS
#endif  // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_INNER_SHARED_BUNDLE_INSTALLER_H