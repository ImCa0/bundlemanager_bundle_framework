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

#include "bundle_command_invoker.h"
#include "bundle_command_clean.h"

#include <unordered_map>

namespace OHOS {
namespace AppExecFwk {
namespace {
static constexpr int32_t MIN_ARGUMENT_NUMBER = 2;
static constexpr int32_t MAIN_COMMAND_NUMBER = 1;
static const std::string COMMAND_CLEAN = "clean";
static const std::string COMMAND_HELP = "help";
}

std::string BundleCommandInvoker::DoCommand()
{
    DistributeCommand();
    if (command_ != nullptr) {
        return command_->Execute();
    }
    return "";
}

void BundleCommandInvoker::DistributeCommand()
{
    std::string cmd;
    if (argc_ < MIN_ARGUMENT_NUMBER) {
        cmd = COMMAND_HELP;
    } else {
        cmd = argv_[MAIN_COMMAND_NUMBER];
    }
    static std::unordered_map<std::string, std::shared_ptr<IBundleCommand>> map = {
        {COMMAND_HELP, std::make_shared<BundleCommandClean>(BundleCommandCleanReceiver(argc_, argv_))},
        {COMMAND_CLEAN, std::make_shared<BundleCommandClean>(BundleCommandCleanReceiver(argc_, argv_))}
    };
    auto iter = map.find(cmd);
    if (iter == map.end()) {
        cmd = COMMAND_HELP;
    }
    command_ = map[cmd];
}
} // AppExecFwk
} // OHOS