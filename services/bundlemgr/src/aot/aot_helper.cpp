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

#include "aot/aot_helper.h"

#include <cstdlib>
#include <cerrno>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

#include "app_log_wrapper.h"
#include "bundle_constants.h"
#include "bundle_extractor.h"
#include "bundle_mgr_service.h"
#include "bundle_util.h"
#include "installd_client.h"
#include "parameter.h"
#include "parameters.h"
#include "string_ex.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const std::string ABC_PATH = "ets/modules.abc";
const std::string ARK_CACHE_PATH = "/data/local/ark-cache/";
const std::string ARK_PROFILE_PATH = "/data/local/ark-profile/";
}
AOTHelper& AOTHelper::GetInstance()
{
    static AOTHelper helper;
    return helper;
}

bool AOTHelper::IsSupportARM64()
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

std::string AOTHelper::GetArkProfilePath(const std::string &bundleName, const std::string &moduleName) const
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
        path.append(ARK_PROFILE_PATH).append(std::to_string(item.second.bundleUserInfo.userId))
            .append(Constants::PATH_SEPARATOR).append(bundleName)
            .append(Constants::PATH_SEPARATOR).append(moduleName).append(Constants::AP_SUFFIX);
        if (BundleUtil::IsExistFile(path)) { // to do, installd
            return path;
        }
    }
    APP_LOGE("GetArkProfilePath failed");
    return Constants::EMPTY_STRING;
}

std::optional<AOTArgs> AOTHelper::BuildAOTArgs(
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

void AOTHelper::HandleAOT(const InnerBundleInfo &info, const std::string &compileMode) const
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

void AOTHelper::HandleAOT(const std::unordered_map<std::string, InnerBundleInfo> &infos) const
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

bool AOTHelper::CheckArgs(const AOTArgs &aotArgs) const
{
    if (aotArgs.compileMode.empty() || aotArgs.hapPath.empty() || aotArgs.outputPath.empty()) {
        return false;
    }
    if (aotArgs.compileMode == Constants::COMPILE_PARTIAL && aotArgs.arkProfilePath.empty()) {
        return false;
    }
    return true;
}

bool AOTHelper::GetAbcFileInfo(const std::string &hapPath, uint32_t &offset, uint32_t &length) const
{
    BundleExtractor extractor(hapPath);
    if (!extractor.Init()) {
        APP_LOGE("init BundleExtractor failed");
        return false;
    }
    if (!extractor.GetFileInfo(ABC_PATH, offset, length)) {
        APP_LOGE("GetFileInfo failed");
        return false;
    }
    APP_LOGD("GetFileInfo success, offset : %{public}ud, length : %{public}ud", offset, length);
    return true;
}

ErrCode AOTHelper::PrepareArgs(const AOTArgs &aotArgs, AOTArgs &completeArgs) const
{
    if (!CheckArgs(aotArgs)) {
        APP_LOGE("param check failed");
        return ERR_APPEXECFWK_INSTALLD_PARAM_ERROR;
    }
    uint32_t offset = 0;
    uint32_t length = 0;
    if (!GetAbcFileInfo(aotArgs.hapPath, offset, length)) {
        APP_LOGE("GetAbcFileInfo failed");
        return ERR_APPEXECFWK_INSTALLD_AOT_ABC_NOT_EXIST;
    }
    completeArgs = aotArgs;
    completeArgs.offset = std::to_string(offset);
    completeArgs.length = std::to_string(length);
    APP_LOGD("PrepareArgs success");
    return ERR_OK;
}

void AOTHelper::ExecuteInChildProcess(const AOTArgs &aotArgs) const
{
    APP_LOGD("begin to execute AOT, args %{public}s", aotArgs.ToString().c_str());
    char path[] = "/system/bin/ark_aot_compiler";
    char* const argv[] = {path, const_cast<char*>(aotArgs.compileMode.c_str()), NULL};
    execv(path, argv);
    APP_LOGE("execv failed : %{public}s", strerror(errno));
    exit(-1);
}

void AOTHelper::ExecuteInParentProcess(pid_t childPid, ErrCode &ret) const
{
    int status;
    waitpid(childPid, &status, 0);
    // to do : timeout handle
    if (WIFEXITED(status)) {
        int exit_status = WEXITSTATUS(status);
        APP_LOGD("child process exited with status: %d", exit_status);
        ret = exit_status == 0 ? ERR_OK : ERR_APPEXECFWK_INSTALLD_AOT_EXECUTE_FAILED;
    } else if (WIFSIGNALED(status)) {
        int signal_number = WTERMSIG(status);
        APP_LOGW("child process terminated by signal: %d", signal_number);
        ret = ERR_APPEXECFWK_INSTALLD_AOT_EXECUTE_FAILED;
    }
}

void AOTHelper::ExecuteAOT(const AOTArgs &aotArgs, ErrCode &ret) const
{
    AOTArgs completeArgs;
    ret = PrepareArgs(aotArgs, completeArgs);
    if (ret != ERR_OK) {
        return;
    }
    std::lock_guard<std::mutex> lock(mutex_);
    APP_LOGD("begin to fork");
    pid_t pid = fork();
    if (pid == -1) {
        APP_LOGE("fork process failed : %{public}s", strerror(errno));
        ret = ERR_APPEXECFWK_INSTALLD_AOT_EXECUTE_FAILED;
    } else if (pid == 0) {
        ExecuteInChildProcess(completeArgs);
    } else {
        ExecuteInParentProcess(pid, ret);
    }
}
}  // namespace AppExecFwk
}  // namespace OHOS
