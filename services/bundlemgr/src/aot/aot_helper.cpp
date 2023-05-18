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

#include "aot_helper.h"

#include <cstdlib>
#include <errno.h>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include "app_log_wrapper.h"

namespace OHOS {
namespace AppExecFwk {
AOTHelper& AOTHelper::GetInstance()
{
    static AOTHelper helper;
    return helper;
}

bool AOTHelper::CheckArgs(const AOTArgs &aotArgs) const
{
    return true;
}

void AOTHelper::ExecuteAOT(const AOTArgs &aotArgs, bool &ret) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    APP_LOGD("begin to ExecuteAOT");
    pid_t pid = fork();
    if (pid == -1) {
        APP_LOGE("fork process failed : %{public}s", strerror(errno));
        ret = false;
        return;
    } else if (pid == 0) {
        ExecuteInChildProcess(aotArgs);
    } else {
        return ExecuteInParentProcess(pid, ret);
    }
}

void AOTHelper::ExecuteInChildProcess(const AOTArgs &aotArgs) const
{
    char path[] = "/system/bin/ark_aot_compiler";
    char compileMode[] = "arg1";
    char* const argv[] = {path, compileMode, NULL};
    execv(path, argv);

    APP_LOGE("execv failed : %{public}s", strerror(errno));
    exit(-1);
}

void AOTHelper::ExecuteInParentProcess(pid_t childPid, bool &ret) const
{
    int status;
    waitpid(childPid, &status, 0);
    // to do : timeout handle
    if (WIFEXITED(status)) {
        int exit_status = WEXITSTATUS(status);
        APP_LOGD("child process exited with status: %d", exit_status);
        if (exit_status = 0) {
            ret = true;
        }
    } else if (WIFSIGNALED(status)) {
        int signal_number = WTERMSIG(status);
        APP_LOGD("child process terminated by signal: %d", signal_number);
    }
}
}  // namespace AppExecFwk
}  // namespace OHOS
