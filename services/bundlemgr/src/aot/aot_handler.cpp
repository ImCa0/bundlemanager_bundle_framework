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
    auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (!dataMgr) {
        APP_LOGE("dataMgr is null");
        return Constants::EMPTY_STRING;
    }

    std::vector<InnerBundleUserInfo> userInfos;
    if (!dataMgr->GetInnerBundleUserInfos(bundleName, userInfos)) {
        APP_LOGE("GetInnerBundleUserInfos failed");
        return Constants::EMPTY_STRING;
    }
    for (const auto &item : userInfos) {
        std::string path;
        path.append(ARK_PROFILE_PATH).append(std::to_string(item.bundleUserInfo.userId))
            .append(Constants::PATH_SEPARATOR).append(bundleName)
            .append(Constants::PATH_SEPARATOR).append(moduleName).append(Constants::AP_SUFFIX);
        if (BundleUtil::IsExistFile(path)) { // to do, installd
            return path;
        }
    }
    APP_LOGE("GetArkProfilePath failed");
    return Constants::EMPTY_STRING;
}

std::optional<AOTArgs> AOTHandler::BuildAOTArgs(
    const InnerBundleInfo &info, const std::string &compileMode) const
{
    AOTArgs aotArgs;
    aotArgs.bundleName = info.GetBundleName();
    aotArgs.moduleName = info.GetCurrentModulePackage();
    if (compileMode == Constants::COMPILE_PARTIAL) {
        aotArgs.arkProfilePath = GetArkProfilePath(aotArgs.bundleName, aotArgs.moduleName);
        if (aotArgs.arkProfilePath.empty()) {
            APP_LOGE("compile mode is partial, but ap not exist, no need to AOT");
            return std::nullopt;
        }
    }
    aotArgs.compileMode = compileMode;
    aotArgs.hapPath = info.GetModuleHapPath(aotArgs.moduleName);
    aotArgs.coreLibPath = Constants::EMPTY_STRING;
    aotArgs.outputPath = ARK_CACHE_PATH + aotArgs.bundleName + Constants::PATH_SEPARATOR + Constants::ARM64;
    APP_LOGD("args %{public}s", aotArgs.ToString().c_str());
    return aotArgs;
}

void AOTHandler::HandleAOT(const InnerBundleInfo &info, const std::string &compileMode) const
{
    std::optional<AOTArgs> aotArgs = BuildAOTArgs(info, compileMode);
    if (!aotArgs) {
        APP_LOGE("invalid aotArgs");
        return;
    }
    ErrCode ret = InstalldClient::GetInstance()->ExecuteAOT(*aotArgs);
    APP_LOGD("ExecuteAOT ret : %{public}d", ret);
    AOTCompileStatus status = ret == ERR_OK ? AOTCompileStatus::COMPILE_SUCCESS : AOTCompileStatus::COMPILE_FAILED;
    // save status to database
    auto dataMgr = DelayedSingleton<BundleMgrService>::GetInstance()->GetDataMgr();
    if (!dataMgr) {
        APP_LOGE("dataMgr is null");
        return;
    }
    (void)dataMgr->SetAOTCompileStatus((*aotArgs).bundleName, (*aotArgs).moduleName, status);
}

void AOTHandler::HandleAOT(const std::unordered_map<std::string, InnerBundleInfo> &infos) const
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
    APP_LOGD("AOT compile mode is %{public}s", compileMode.c_str());
    if (compileMode == Constants::COMPILE_NONE) {
        APP_LOGD("compile mode is none, no need to AOT");
        return;
    }
    std::for_each(infos.cbegin(), infos.cend(), [this, compileMode](const auto &item) {
        HandleAOT(item.second, compileMode);
    });
    APP_LOGD("handle AOT end");
}
}  // namespace AppExecFwk
}  // namespace OHOS
