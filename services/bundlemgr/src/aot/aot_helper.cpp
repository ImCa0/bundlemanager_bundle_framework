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
namespace {
const std::string AOT_BIN_PATH = "/system/bin/ark_aot_compiler";
}
bool AOTHelper::CheckArgs(const AOTArgs &aotArgs) const
{
    return true;
}

void AOTHelper::ExecuteAOT(const AOTArgs &aotArgs) const
{
    std::lock_guard<std::mutex> lock(mutex_);
    pid_t pid = fork();
    int status;

    if (pid == -1) {
        APP_LOGE("fork process failed : %{public}s", strerror(errno));
        return;
    } else if (pid == 0) {
        // child process
        char* argv[] = {AOT_BIN_PATH, "arg1", "arg2", NULL};
        execv(AOT_BIN_PATH, argv);

        APP_LOGE("execv failed : %{public}s", strerror(errno));
        exit(-1);
    } else {
        // parent process
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            int exit_status = WEXITSTATUS(status);
            APP_LOGD("child process exited with status: %d", exit_status);
        } else if (WIFSIGNALED(status)) {
            int signal_number = WTERMSIG(status);
            APP_LOGD("child process terminated by signal: %d", signal_number);
        }
    }
}
}  // namespace AppExecFwk
}  // namespace OHOS
