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

#include "aot/aot_loop_task.h"

#include <chrono>
#include <string>
#include <thread>

#include "aot/aot_handler.h"
#include "parameters.h"

namespace OHOS {
namespace AppExecFwk {
namespace {
const std::string INTERVAL = "aot.loop.interval";
const int64_t EIGHT_HOUR_MS = (int64_t)8 * 60 * 60 * 1000;
}

void AOTLoopTask::ScheduleLoopTask()
{
    APP_LOGI("ScheduleLoopTask begin");
    running_ = true;
    auto task = []() {
        while (true) {
            std::string str = system::GetParameter(INTERVAL, std::to_string(EIGHT_HOUR_MS));
            int64_t interval = std::stoll(str);
            APP_LOGE("sleep interval : %lld", interval);
            std::this_thread::sleep_for(std::chrono::milliseconds(interval));
            AOTHandler::GetInstance().HandleIdle();
        }
    };
    std::thread t(task);
    t.detach();
}
}  // namespace AppExecFwk
}  // namespace OHOS