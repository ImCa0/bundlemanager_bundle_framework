/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "install_exception_mgr.h"

#include "app_log_wrapper.h"
#include "appexecfwk_errors.h"

namespace OHOS {
namespace AppExecFwk {

InstallExceptionMgr::InstallExceptionMgr()
{
    installExceptionMgr_ = std::make_shared<InstallExceptionMgrRdb>();
}

InstallExceptionMgr::~InstallExceptionMgr()
{
}

ErrCode InstallExceptionMgr::SaveBundleExceptionInfo(
    const std::string &bundleName, const InstallExceptionInfo &installExceptionInfo)
{
    if (installExceptionMgr_ == nullptr) {
        APP_LOGE("installExceptionMgr_ is null");
        return ERR_APPEXECFWK_NULL_PTR;
    }
    return installExceptionMgr_->SaveBundleExceptionInfo(bundleName, installExceptionInfo);
}

ErrCode InstallExceptionMgr::DeleteBundleExceptionInfo(const std::string &bundleName)
{
    if (installExceptionMgr_ == nullptr) {
        APP_LOGE("installExceptionMgr_ is null");
        return ERR_APPEXECFWK_NULL_PTR;
    }
    return installExceptionMgr_->DeleteBundleExceptionInfo(bundleName);
}

void InstallExceptionMgr::GetAllBundleExceptionInfo(
    std::map<std::string, InstallExceptionInfo> &bundleExceptionInfos)
{
    if (installExceptionMgr_ == nullptr) {
        APP_LOGE("installExceptionMgr_ is null");
        return;
    }
    installExceptionMgr_->GetAllBundleExceptionInfo(bundleExceptionInfos);
}
} // AppExecFwk
} // OHOS
