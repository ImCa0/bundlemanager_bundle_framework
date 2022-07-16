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

#ifndef FOUNDATION_BUNDLEMANAGER_BUNDLE_FRAMEWORK_BUNDLE_TOOL_FRAMEWORKS_INCLUDE_BUNDLE_COMMAND_CLEAN_RECEIVER_H
#define FOUNDATION_BUNDLEMANAGER_BUNDLE_FRAMEWORK_BUNDLE_TOOL_FRAMEWORKS_INCLUDE_BUNDLE_COMMAND_CLEAN_RECEIVER_H

#include "bundle_command_receiver_interface.h"

namespace OHOS {
namespace AppExecFwk {
class BundleCommandCleanReceiver : public IBundleCommandReceiver {
public:
    BundleCommandCleanReceiver(int argc, char *argv[]) : IBundleCommandReceiver(argc, argv) {}
    virtual std::string DoCommand() override;

    ~BundleCommandCleanReceiver() {}
private:
    std::string RunAsCleanCommand();
    bool CleanBundleCacheFilesOperation(const std::string &bundleName, int32_t userId) const;
    bool CleanBundleDataFilesOperation(const std::string &bundleName, int32_t userId) const;
};
} // AppExecFwk
} // OHOS
#endif // FOUNDATION_BUNDLEMANAGER_BUNDLE_FRAMEWORK_BUNDLE_TOOL_FRAMEWORKS_INCLUDE_BUNDLE_COMMAND_CLEAN_RECEIVER_H
