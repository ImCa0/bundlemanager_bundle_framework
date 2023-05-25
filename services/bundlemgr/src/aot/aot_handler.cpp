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

#include "aot/aot_handler.h"

#include <vector>

#include "appexecfwk_errors.h"
#include "app_log_wrapper.h"
#include "bundle_constants.h"
#include "bundle_mgr_service.h"
#include "bundle_util.h"
#include "installd_client.h"
#include "parameter.h"
#include "parameters.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const std::string ARK_CACHE_PATH = "/data/local/ark-cache/";
const std::string ARK_PROFILE_PATH = "/data/local/ark-profile/";
}

AOTHandler& AOTHandler::GetInstance()
{
    static AOTHandler handler;
    return handler;
}

bool AOTHandler::IsSupportARM64() const
{
    std::string abis = GetAbiList();
    APP_LOGD("abi list : %{public}s", abis.c_str());
    std::vector<std::string> abiList;
    SplitStr(abis, Constants::ABI_SEPARATOR, abiList, false, false);
    if (abiList.empty()) {
        APP_LOGD("Abi is empty");
        return false;
    }
    return std::find(abiList.begin(), abiList.end(), Constants::ARM64_V8A) != abiList.end();
}

std::string AOTHandler::GetArkProfilePath(const std::string &bundleName, const std::string &moduleName) const
{
    APP_LOGD("GetArkProfilePath begin");
    auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (!dataMgr) {
        APP_LOGE("dataMgr is null");
        return;
    }
    std::vector<InnerBundleUserInfo> userInfos;
    if (!dataMgr->GetInnerBundleUserInfos(bundleName, userInfos)) {
        APP_LOGE("GetInnerBundleUserInfos failed");
        return Constants::EMPTY_STRING;
    }
    for (const auto &item : userInfos) {
        std::string path;
        path.append(Constants::ARK_PROFILE_PATH).append(std::to_string(item.bundleUserInfo.userId))
            .append(Constants::PATH_SEPARATOR).append(bundleName)
            .append(Constants::PATH_SEPARATOR).append(moduleName).append(Constants::AP_SUFFIX);
        if (BundleUtil::IsExistFile(path)) { // to do, installd
            return path;
        }
    }
    APP_LOGE("GetArkProfilePath failed");
    return Constants::EMPTY_STRING;
}

std::optional<AOTArgs> AOTHandler::BuildAOTArgs(const InnerBundleInfo &info, const std::string &moduleName,
    const std::string &compileMode) const
{
    AOTArgs aotArgs;
    aotArgs.bundleName = info.GetBundleName();
    aotArgs.moduleName = moduleName;
    if (compileMode == Constants::COMPILE_PARTIAL) {
        aotArgs.arkProfilePath = GetArkProfilePath(aotArgs.bundleName, aotArgs.moduleName);
        if (aotArgs.arkProfilePath.empty()) {
            APP_LOGI("compile mode is partial, but ap not exist, no need to AOT");
            return std::nullopt;
        }
    }
    aotArgs.compileMode = compileMode;
    aotArgs.hapPath = info.GetModuleHapPath(aotArgs.moduleName);
    aotArgs.coreLibPath = Constants::EMPTY_STRING;
    aotArgs.outputPath = Constants::ARK_CACHE_PATH + aotArgs.bundleName + Constants::PATH_SEPARATOR + Constants::ARM64;
    APP_LOGD("args %{public}s", aotArgs.ToString().c_str());
    return aotArgs;
}

void AOTHandler::HandleInstall(const InnerBundleInfo &info, const std::string &compileMode) const
{
    auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (!dataMgr) {
        APP_LOGE("dataMgr is null");
        return;
    }
    std::optional<AOTArgs> aotArgs =
        BuildAOTArgs(info, info.GetCurrentModulePackage(), compileMode);
    if (!aotArgs) {
        APP_LOGI("invalid aotArgs");
        return;
    }
    ErrCode ret = InstalldClient::GetInstance()->ExecuteAOT(*aotArgs);
    APP_LOGD("ExecuteAOT ret : %{public}d", ret);
    AOTCompileStatus status = ret == ERR_OK ? AOTCompileStatus::COMPILE_SUCCESS : AOTCompileStatus::COMPILE_FAILED;
    (void)dataMgr->SetAOTCompileStatus((*aotArgs).bundleName, (*aotArgs).moduleName, status);
}

void AOTHandler::HandleInstall(const std::unordered_map<std::string, InnerBundleInfo> &infos) const
{
    APP_LOGD("handle AOT begin");
    if (infos.empty() || !(infos.cbegin()->second.GetIsNewVersion())) {
        APP_LOGD("not stage model, no need to AOT");
        return;
    }
    if (!IsSupportARM64()) {
        APP_LOGD("current device doesn't support arm64, no need to AOT");
        return;
    }
    std::string compileMode = system::GetParameter(Constants::COMPILE_INSTALL_PARAM_KEY, Constants::COMPILE_NONE);
    APP_LOGD("%{public}s = %{public}s", Constants::COMPILE_INSTALL_PARAM_KEY, compileMode.c_str());
    if (compileMode == Constants::COMPILE_NONE) {
        APP_LOGD("%{public}s = none, no need to AOT", Constants::COMPILE_INSTALL_PARAM_KEY);
        return;
    }
    std::for_each(infos.cbegin(), infos.cend(), [this, compileMode](const auto &item) {
        HandleInstall(item.second, compileMode);
    });
    APP_LOGD("handle AOT end");
}

void AOTHandler::ResetAOTFlags() const
{
    APP_LOGD("ResetAOTFlags begin");
    auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (!dataMgr) {
        APP_LOGE("dataMgr is null");
        return;
    }
    dataMgr->ResetAOTFlags();
    APP_LOGD("ResetAOTFlags end");
}

void AOTHandler::HandleOTA() const
{
    APP_LOGD("HandleOTA begin");
    ErrCode ret = InstalldClient::GetInstance()->RemoveDir(ARK_CACHE_PATH); // to do : mkdir dir ?
    ResetAOTFlags();
    APP_LOGD("HandleOTA end");
}

void AOTHandler::HandleIdleWithSingleHap(const InnerBundleInfo &info, const std::string &moduleName,
    const std::string &compileMode) const
{
    APP_LOGD("HandleIdleWithSingleHap, moduleName : %{public}s", moduleName.c_str());
    if (info.GetAOTCompileStatus(moduleName) == AOTCompileStatus::COMPILE_SUCCESS) {
        APP_LOGD("AOT history success, no need to AOT");
        return;
    }
    std::optional<AOTArgs> aotArgs = BuildAOTArgs(info, moduleName, compileMode);
    if (!aotArgs) {
        APP_LOGI("invalid aotArgs");
        return;
    }
    ErrCode ret = InstalldClient::GetInstance()->ExecuteAOT(*aotArgs);
    APP_LOGD("ExecuteAOT ret : %{public}d", ret);
    AOTCompileStatus status = ret == ERR_OK ? AOTCompileStatus::COMPILE_SUCCESS : AOTCompileStatus::COMPILE_FAILED;

    auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (!dataMgr) {
        APP_LOGE("dataMgr is null");
        return;
    }
    (void)dataMgr->SetAOTCompileStatus((*aotArgs).bundleName, (*aotArgs).moduleName, status);
    APP_LOGD("HandleIdle end");
}

void AOTHandler::HandleIdle() const
{
    APP_LOGD("HandleIdle begin");
    if (!IsSupportARM64()) {
        APP_LOGD("current device doesn't support arm64, no need to AOT");
        return;
    }
    std::string compileMode = system::GetParameter(Constants::COMPILE_IDLE_PARA_KEY, Constants::COMPILE_NONE);
    APP_LOGD("%{public}s = %{public}s", Constants::COMPILE_IDLE_PARA_KEY, compileMode.c_str());
    if (compileMode == Constants::COMPILE_NONE) {
        APP_LOGD("%{public}s = none, no need to AOT", Constants::COMPILE_IDLE_PARA_KEY);
        return;
    }
    auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (!dataMgr) {
        APP_LOGE("dataMgr is null");
        return;
    }
    std::vector<std::string> bundleNames = dataMgr->GetAllBundleName();
    std::for_each(bundleNames.cbegin(), bundleNames.cend(), [this, dataMgr, &compileMode](const auto &bundleName) {
        APP_LOGD("HandleIdle bundleName : %{public}s", bundleName.c_str());
        std::optional<InnerBundleInfo> info = dataMgr->GetInnerBundleInfo(bundleName);
        if (!info) {
            APP_LOGE("bundleInfo is null");
            return;
        }
        if (info->GetIsNewVersion()) {
            APP_LOGD("not stage model, no need to AOT");
            return;
        }
        std::vector<std::string> moduleNames;
        info->GetModuleNames(moduleNames);
        std::for_each(moduleNames.cbegin(), moduleNames.cend(), [this, &info, &compileMode](const auto &moduleName) {
            HandleIdleWithSingleHap(*info, moduleName, compileMode);
        });
    });
    APP_LOGD("HandleIdle end");
}
}  // namespace AppExecFwk
}  // namespace OHOS
