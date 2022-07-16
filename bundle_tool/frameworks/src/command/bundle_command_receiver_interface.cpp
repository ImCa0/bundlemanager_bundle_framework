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

#include "bundle_command_receiver_interface.h"
#include "bundle_command_common.h"

namespace OHOS {
namespace AppExecFwk {
std::string IBundleCommandReceiver::DoCommand()
{
    return "";
}

bool IBundleCommandReceiver::Init()
{
    if (bundleMgrProxy_ != nullptr) {
        return true;
    }
    bundleMgrProxy_ = BundleCommandCommon::GetBundleMgrProxy();
    if (bundleMgrProxy_ == nullptr) {
        return false;
    }
    return true;
}
} // AppExecFwk
} // OHOS