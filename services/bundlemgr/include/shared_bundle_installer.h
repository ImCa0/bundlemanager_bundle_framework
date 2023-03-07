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

#ifndef FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_SHARED_BUNDLE_INSTALLER_H
#define FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_SHARED_BUNDLE_INSTALLER_H

#include <unordered_map>
#include <string>
#include <memory>

#include "inner_shared_bundle_installer.h"
#include "install_param.h"
#include "inner_bundle_info.h"

#include "nocopyable.h"

namespace OHOS {
namespace AppExecFwk {
class SharedBundleInstaller {
public:
    SharedBundleInstaller(const InstallParam &installParam, const Constants::AppType appType);
    virtual ~SharedBundleInstaller();

    ErrCode ParseFiles();

    bool NeedInstall();

    ErrCode Install();

    bool CheckDependency(const InnerBundleInfo &innerBundleInfo);

private:
    bool FindDependencyInInstalledBundles(const Dependency &dependency);

    InstallParam installParam_;
    std::string sharedBundlePath_;
    std::string bundleName_;
    std::unordered_map<std::string, std::shared_ptr<InnerSharedBundleInstaller>> innerInstallers_;
    const Constants::AppType appType_;

    DISALLOW_COPY_AND_MOVE(SharedBundleInstaller);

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
#endif  // FOUNDATION_APPEXECFWK_SERVICES_BUNDLEMGR_INCLUDE_SHARED_BUNDLE_INSTALLER_H