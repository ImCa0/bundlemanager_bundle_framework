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

#include "bundle_clone_app_helper.h"

#include "app_log_wrapper.h"

// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
#include "bundle_clone_installer.h"
// #endif

namespace OHOS {
namespace AppExecFwk {
void BundleCloneAppHelper::SaveCloneAppInfo(const InnerBundleInfo &info, const int32_t &appIndex)
{
// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
    APP_LOGD("enter SaveCloneAppInfo");
    if (this->cloneDataMgr_ == nullptr) {
        APP_LOGE("cloneDataMgr_ is nullptr");
        return;
    }
    // cloneDataMgr_->SaveCloneAppInfo(info, appIndex);
// #else
    // APP_LOGD("clone app not supported");
// #endif
}

void BundleCloneAppHelper::DeleteCloneAppInfo(const std::string &bundleName, const int32_t &appIndex)
{
// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
    APP_LOGD("enter DeleteSandboxAppInfo");
    if (cloneDataMgr_ == nullptr) {
        APP_LOGE("cloneDataMgr_ is nullptr");
        return;
    }
    // cloneDataMgr_->DeleteCloneAppInfo(bundleName, appIndex);
// #else
//     APP_LOGD("clone app not supported");
// #endif
}

ErrCode BundleCloneAppHelper::GetCloneAppBundleInfo(
    const std::string &bundleName, const int32_t &appIndex, const int32_t &userId, BundleInfo &info) const
{
// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
    APP_LOGD("enter GetCloneAppBundleInfo");
    if (cloneDataMgr_ == nullptr) {
        APP_LOGE("cloneDataMgr_ is nullptr");
        return ERR_APPEXECFWK_SANDBOX_INSTALL_INTERNAL_ERROR;
    }
    return ERR_OK; // tmp
    // return cloneDataMgr_->GetCloneAppBundleInfo(bundleName, appIndex, userId, info);
// #else
//     APP_LOGD("sandbox app not supported");
//     return ERR_APPEXECFWK_SANDBOX_APP_NOT_SUPPORTED;
// #endif
}

// int32_t BundleCloneAppHelper::GenerateCloneAppIndex(const std::string &bundleName)
// {
// // #ifdef BUNDLE_FRAMEWORK_CLONE_APP
//     APP_LOGD("enter GenerateSandboxAppIndex");
//     if (cloneDataMgr_ == nullptr) {
//         APP_LOGE("sandboxDataMgr_ is nullptr");
//         return Constants::INITIAL_APP_INDEX;
//     }
//     return cloneDataMgr_->GenerateCloneAppIndex(bundleName);
// // #else
// //     APP_LOGD("sandbox app not supported");
// //     return Constants::INITIAL_APP_INDEX;
// // #endif
// }

// bool BundleCloneAppHelper::DeleteCloneAppIndex(const std::string &bundleName, int32_t appIndex)
// {
// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
//     APP_LOGD("enter DeleteSandboxAppIndex");
//     if (sandboxDataMgr_ == nullptr) {
//         APP_LOGE("sandboxDataMgr_ is nullptr");
//         return false;
//     }
//     return sandboxDataMgr_->DeleteCloneAppIndex(bundleName, appIndex);
// #else
//     APP_LOGD("sandbox app not supported");
//     return false;
// #endif
// }

// std::unordered_map<std::string, InnerBundleInfo> BundleCloneAppHelper::GetCloneAppInfoMap() const
// {
// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
//     APP_LOGD("enter GetSandboxAppInfoMap");
//     if (sandboxDataMgr_ == nullptr) {
//         APP_LOGE("sandboxDataMgr_ is nullptr");
//         std::unordered_map<std::string, InnerBundleInfo> innerBundleInfoMap;
//         return innerBundleInfoMap;
//     }
//     return sandboxDataMgr_->GetCloneAppInfoMap();
// #else
//     APP_LOGD("sandbox app not supported");
//     std::unordered_map<std::string, InnerBundleInfo> innerBundleInfoMap;
//     return innerBundleInfoMap;
// #endif
// }

// ErrCode BundleCloneAppHelper::GetCloneAppInfo(
//     const std::string &bundleName, const int32_t &appIndex, int32_t &userId, InnerBundleInfo &info) const
// {
// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
//     APP_LOGD("enter GetSandboxAppInfo");
//     if (sandboxDataMgr_ == nullptr) {
//         APP_LOGE("sandboxDataMgr_ is nullptr");
//         return ERR_APPEXECFWK_SANDBOX_INSTALL_INTERNAL_ERROR;
//     }
//     return sandboxDataMgr_->GetCloneAppInfo(bundleName, appIndex, userId, info);
// #else
//     APP_LOGD("sandbox app not supported");
//     return ERR_APPEXECFWK_SANDBOX_APP_NOT_SUPPORTED;
// #endif
// }

// ErrCode BundleCloneAppHelper::GetCloneHapModuleInfo(
//     const AbilityInfo &abilityInfo, int32_t appIndex, int32_t userId, HapModuleInfo &hapModuleInfo) const
// {
// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
//     APP_LOGD("enter GetSandboxHapModuleInfo");
//     if (sandboxDataMgr_ == nullptr) {
//         APP_LOGE("sandboxDataMgr_ is nullptr");
//         return ERR_APPEXECFWK_SANDBOX_INSTALL_INTERNAL_ERROR;
//     }
//     return sandboxDataMgr_->GetCloneHapModuleInfo(abilityInfo, appIndex, userId, hapModuleInfo);
// #else
//     APP_LOGD("sandbox app not supported");
//     return ERR_APPEXECFWK_SANDBOX_APP_NOT_SUPPORTED;
// #endif
// }

// ErrCode BundleCloneAppHelper::GetInnerBundleInfoByUid(const int32_t &uid, InnerBundleInfo &innerBundleInfo) const
// {
// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
//     APP_LOGD("enter GetInnerBundleInfoByUid");
//     if (sandboxDataMgr_ == nullptr) {
//         APP_LOGE("sandboxDataMgr_ is nullptr");
//         return ERR_APPEXECFWK_SANDBOX_INSTALL_INTERNAL_ERROR;
//     }
//     return sandboxDataMgr_->GetInnerBundleInfoByUid(uid, innerBundleInfo);
// #else
//     APP_LOGD("sandbox app not supported");
//     return ERR_APPEXECFWK_SANDBOX_APP_NOT_SUPPORTED;
// #endif
// }

ErrCode BundleCloneAppHelper::InstallCloneApp(const std::string &bundleName, const int32_t &userId, int32_t &appIndex)
{
// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
    APP_LOGD("enter InstallCloneApp");
    std::shared_ptr<BundleCloneInstaller> installer = std::make_shared<BundleCloneInstaller>();
    return installer->InstallCloneApp(bundleName, userId, appIndex);
// #else
    //APP_LOGD("clone app not supported");
    //return ERR_APPEXECFWK_SANDBOX_APP_NOT_SUPPORTED;
// #endif
}

// ErrCode BundleCloneAppHelper::UninstallCloneApp(
//     const std::string &bundleName, const int32_t &appIndex, const int32_t &userId)
// {
// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
//     APP_LOGD("enter UninstallSandboxApp");
//     std::shared_ptr<BundleSandboxInstaller> installer = std::make_shared<BundleSandboxInstaller>();
//     return installer->UninstallSandboxApp(bundleName, appIndex, userId);
// #else
//     APP_LOGD("sandbox app not supported");
//     return ERR_APPEXECFWK_SANDBOX_APP_NOT_SUPPORTED;
// #endif
// }

// ErrCode BundleCloneAppHelper::UninstallAllCloneApps(const std::string &bundleName, int32_t userId)
// {
// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
//     APP_LOGD("enter UninstallAllSandboxApps");
//     std::shared_ptr<BundleCloneInstaller> installer = std::make_shared<BundleCloneInstaller>();
//     return installer->UninstallAllCloneApps(bundleName, userId);
// #else
//     APP_LOGD("sandbox app not supported");
//     return ERR_APPEXECFWK_SANDBOX_APP_NOT_SUPPORTED;
// #endif
// }

// void BundleCloneAppHelper::RestoreCloneUidAndGid(std::map<int32_t, std::string> &bundleIdMap)
// {
// #ifdef BUNDLE_FRAMEWORK_CLONE_APP
//     APP_LOGD("enter RestoreSandboxUidAndGid");
//     if (sandboxDataMgr_ == nullptr) {
//         APP_LOGE("sandboxDataMgr_ is nullptr");
//         return;
//     }
//     sandboxDataMgr_->RestoreCloneUidAndGid(bundleIdMap);
// #else
//     APP_LOGD("sandbox app not supported");
// #endif
// }
} // AppExecFwk
} // OHOS
