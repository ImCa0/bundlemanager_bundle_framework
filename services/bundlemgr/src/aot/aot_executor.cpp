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

#include "aot/aot_executor.h"

#include <cstdlib>
#include <cstdint>
#include <cerrno>
#include <cstring>
#include <string>
#include <iostream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sstream>

#include "app_log_wrapper.h"
#include "bundle_constants.h"
#include "bundle_extractor.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const std::string ABC_PATH = "ets/modules.abc";
}

AOTExecutor& AOTExecutor::GetInstance()
{
    static AOTExecutor executor;
    return executor;
}

bool AOTExecutor::CheckArgs(const AOTArgs &aotArgs) const
{
    if (aotArgs.compileMode.empty() || aotArgs.hapPath.empty() || aotArgs.outputPath.empty()) {
        return false;
    }
    if (aotArgs.compileMode == Constants::COMPILE_PARTIAL && aotArgs.arkProfilePath.empty()) {
        return false;
    }
    return true;
}

bool AOTExecutor::IsAbcExist(const std::string &hapPath) const
{
    BundleExtractor extractor(hapPath);
    if (!extractor.Init()) {
        APP_LOGE("init BundleExtractor failed");
        return false;
    }
    if (!extractor.HasEntry(ABC_PATH)) {
        APP_LOGE("%{public}s doesn't exist in hap", ABC_PATH.c_str());
        return false;
    }
    return true;
}

ErrCode AOTExecutor::PrepareArgs(const AOTArgs &aotArgs, AOTArgs &completeArgs) const
{
    if (!CheckArgs(aotArgs)) {
        APP_LOGE("param check failed");
        return ERR_APPEXECFWK_INSTALLD_PARAM_ERROR;
    }
    if (!IsAbcExist(aotArgs.hapPath)) {
        APP_LOGE("IsAbcExist failed");
        return ERR_APPEXECFWK_INSTALLD_AOT_ABC_NOT_EXIST;
    }
    completeArgs = aotArgs;
    APP_LOGD("PrepareArgs success");
    return ERR_OK;
}

void AOTExecutor::ExecuteInChildProcess(const AOTArgs &aotArgs) const
{
    APP_LOGD("begin to execute AOT, args %{public}s", aotArgs.ToString().c_str());
    BundleExtractor extractor(hapPath);
    if (!extractor.Init()) {
        APP_LOGE("init BundleExtractor failed");
        return;
    }
    std::ostringstream content;
    bool ret = extractor.ExtractByName(ABC_PATH, content);
    if (!ret) {
        APP_LOGE("ExtractByName failed");
        return;
    }
    const char* buffer = content.str().c_str();
    size_t size = std::strlen(buffer);

    char path[] = "/system/bin/ark_aot_compiler";

    std::string s1 = "--target-compiler-mode=" + aotArgs.compileMode;
    char arg1[s1.length() + 1];
    strcpy(arg1, s1.c_str());

    char arg2[] = "--builtins-dts=";

    std::string s3 = "--compiler-pgo-profiler-path=" + aotArgs.arkProfilePath;
    char arg3[s3.length() + 1];
    strcpy(arg3, s3.c_str());

    std::string s4 = "--aot-file" + aotArgs.outputPath + "/" + aotArgs.moduleName;
    char arg4[s4.length() + 1];
    strcpy(arg4, s4.c_str());

    std::string s5 = "--abc-buffer-addr=" + std::to_string(reinterpret_cast<uintptr_t>(buffer));
    char arg5[s5.length() + 1];
    strcpy(arg5, s5.c_str());

    std::string s6 = "--aot-buffer-size=" + std::to_string(size);
    char arg6[s6.length() + 1];
    strcpy(arg6, s6.c_str());

    std::string s7 = aotArgs.hapPath + "/" + ABC_PATH;
    char arg7[s7.length() + 1];
    strcpy(arg7, s7.c_str());

    char* const argv[] = {path, arg1, arg2, arg3, arg4, arg5, arg6, arg7, NULL};
    execv(path, argv);
    APP_LOGE("execv failed : %{public}s", strerror(errno));
    exit(-1);
}

void AOTExecutor::ExecuteInParentProcess(pid_t childPid, ErrCode &ret) const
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

void AOTExecutor::ExecuteAOT(const AOTArgs &aotArgs, ErrCode &ret) const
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
